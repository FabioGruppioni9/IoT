#include "commTask.h"

NetworkCommunicationTask::NetworkCommunicationTask(QueueHandle_t dataQueue, volatile SystemHealthState* healthState) 
    : waterLevelDataQueue(dataQueue), healthStateRef(healthState) { 
    Serial.println("--- Network Communication Task Initialized ---");
    Serial.print("Connecting to WiFi: ");
    Serial.println(wifiNetworkSSID);
    
    WiFi.mode(WIFI_STA);
    WiFi.begin(wifiNetworkSSID, wifiNetworkPassword);
    
    mqttClient.setClient(wifiClient);
    mqttClient.setServer(mqttBrokerAddress, 1883);
}

void NetworkCommunicationTask::ensureNetworkConnectivity() {
    if (WiFi.status() != WL_CONNECTED) {
        static unsigned long lastStatusPrint = 0;
        if (millis() - lastStatusPrint > 1000) {
            lastStatusPrint = millis();
            Serial.print("WiFi Status: ");
            Serial.println(WiFi.status()); 
            Serial.println("WiFi: Waiting for connection...");
        }
        *healthStateRef = FAULT; 
        
    } else {
        if (!mqttClient.connected()) {
            Serial.println("WiFi: OK -> Attempting MQTT connection...");
            
            *healthStateRef = FAULT;
            String clientIdentifier = "TMS-" + String(random(0xffff), HEX);
            
            if (mqttClient.connect(clientIdentifier.c_str())) {
                Serial.println("MQTT: CONNECTED SUCCESSFULLY!");
                *healthStateRef = OPERATIONAL;
            } else {
                Serial.print("MQTT Error, rc=");
                Serial.println(mqttClient.state()); 
            }
        } else {
            *healthStateRef = OPERATIONAL;
        }
    }
}

void NetworkCommunicationTask::tick() {
    ensureNetworkConnectivity();
    if (*healthStateRef == OPERATIONAL) {
        mqttClient.loop(); 
        float waterLevel = 0.0;
        if (xQueueReceive(waterLevelDataQueue, &waterLevel, 0) == pdTRUE) {
            char messageBuffer[50];
            snprintf(messageBuffer, 50, "%.2f", waterLevel);
            Serial.print(">> Publishing MQTT: ");
            Serial.println(messageBuffer);
            mqttClient.publish(mqttPublishTopic, messageBuffer);
        }
    }
    delay(10);
}

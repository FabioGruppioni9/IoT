#ifndef __COMM_TASK__
#define __COMM_TASK__

#include <WiFi.h>
#include <PubSubClient.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "../kernel/task.h"
#include "../constants.h"

/**
 * Handles network communication and MQTT publishing for TMS subsystem.
 * Manages WiFi connectivity, MQTT broker connection, and water level data transmission.
 */
class NetworkCommunicationTask : public Task {
  private:
    QueueHandle_t waterLevelDataQueue;  
    volatile SystemHealthState* healthStateRef; 
    
    WiFiClient wifiClient;
    PubSubClient mqttClient;
    
    const char* wifiNetworkSSID = "TP-Link_D7E0";
    const char* wifiNetworkPassword = "98274314";
    const char* mqttBrokerAddress = "broker.mqtt-dashboard.com"; 
    const char* mqttPublishTopic = "tms/waterlevel";

    void ensureNetworkConnectivity();

  public:
    NetworkCommunicationTask(QueueHandle_t dataQueue, volatile SystemHealthState* healthState);
    void tick();
};

#endif

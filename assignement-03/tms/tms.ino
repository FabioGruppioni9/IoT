#include "src/constants.h"
#include "src/kernel/scheduler.h"

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#include "src/devices/led.h"
#include "src/devices/sonar.h"

#include "src/tasks/commTask.h"
#include "src/tasks/sonarTask.h"
#include "src/tasks/ledTask.h"

QueueHandle_t distanceQueue;
volatile SystemHealthState systemState = FAULT;

Scheduler* schedApp;  
Scheduler* schedComm; 

Led *lGreen, *lRed;
Sonar *sonar;

DistanceSensingTask* tSonar;
NetworkCommunicationTask* tComm;
SystemStatusLedTask* tLed;

void CommLoop(void * parameter) {
  schedComm = new Scheduler();
  schedComm->init(100); 
  
  tComm = new NetworkCommunicationTask(distanceQueue, &systemState);
  tComm->init(SENSOR_SAMPLING_FREQUENCY);
  
  schedComm->addTask(tComm);
  
  for(;;) {
    schedComm->schedule();
    vTaskDelay(10 / portTICK_PERIOD_MS); 
  }
}

void setup() {
  Serial.begin(115200);
  distanceQueue = xQueueCreate(1, sizeof(float));

  lGreen = new Led(STATUS_LED_GREEN_PIN);
  lRed = new Led(STATUS_LED_RED_PIN);
  sonar = new Sonar(DISTANCE_SENSOR_TRIG_PIN, DISTANCE_SENSOR_ECHO_PIN);

  schedApp = new Scheduler();
  schedApp->init(100);

  tSonar = new DistanceSensingTask(sonar, distanceQueue);
  tSonar->init(SENSOR_SAMPLING_FREQUENCY); 

  tLed = new SystemStatusLedTask(lGreen, lRed, &systemState);
  tLed->init(100);

  schedApp->addTask(tSonar);
  schedApp->addTask(tLed);

  xTaskCreatePinnedToCore(
    CommLoop,   // Task function
    "NetworkComm", // Task name
    10000,      // Stack size
    NULL,       // Task parameters
    1,          // Priority
    NULL,       // Task handle
    0           // Core ID 0
  );
}

void loop() {
  schedApp->schedule();
}

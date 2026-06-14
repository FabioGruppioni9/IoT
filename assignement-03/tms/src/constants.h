#ifndef __CONSTANTS__
#define __CONSTANTS__

// Pin Configuration - Hardware I/O Pins
#define STATUS_LED_RED_PIN 25         // Red LED: indicates system errors
#define STATUS_LED_GREEN_PIN 26       // Green LED: indicates normal operation
#define DISTANCE_SENSOR_ECHO_PIN 14   // Sonar echo input
#define DISTANCE_SENSOR_TRIG_PIN 27   // Sonar trigger output

// Sampling Configuration
#define SENSOR_SAMPLING_FREQUENCY 500 // Sampling frequency in milliseconds

// System Health State Enumeration
enum SystemHealthState {
    OPERATIONAL,     // System operating normally (network and MQTT ok)
    FAULT            // System fault (network issues detected)
};


#endif

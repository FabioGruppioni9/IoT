#ifndef __CONSTANTS__
#define __CONSTANTS__

// Hardware Pin Configuration
#define BUTTON_INPUT_PIN 2          // Tactile button for mode switching
#define POTENTIOMETER_INPUT_PIN A0  // Analog potentiometer for manual control
#define SERVO_MOTOR_PIN 8           // PWM pin for servo motor control

// System Operating Mode Enumeration
enum OperatingMode {
    AUTOMATIC,     // CUS controls valve based on water level
    MANUAL,        // Local operator controls valve via potentiometer
    UNCONNECTED    // Connection to CUS lost - valve closed
};

// Type alias for cleaner code
typedef OperatingMode WCSState;

#endif

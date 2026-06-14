package esiot.smarttank.config;

/**
 * Centralizes system configuration and constants for the Smart Tank Monitoring System.
 * Provides easy access to MQTT, HTTP, and Serial communication parameters.
 */
public final class SystemConfiguration {
    
    // MQTT Configuration
    public static final String MQTT_BROKER_URL = "tcp://broker.mqtt-dashboard.com:1883";
    public static final String MQTT_TOPIC_WATER_LEVEL = "tms/waterlevel";
    
    // Water Level Thresholds (in cm)
    public static final double LEVEL_THRESHOLD_1 = 60.0;  // L1
    public static final double LEVEL_THRESHOLD_2 = 85.0;  // L2
    
    // Time-based Configuration (milliseconds)
    public static final long TIME_LEVEL_PERSISTENCE_MS = 3000;   // T1 - time to stay above L1
    public static final long TIME_CONNECTION_TIMEOUT_MS = 5000;   // T2 - connection timeout
    
    // HTTP Server Configuration
    public static final int HTTP_SERVER_PORT = 5001;
    public static final String HTTP_ROOT_PATH = "/";
    public static final String HTTP_API_DATA = "/api/data";
    public static final String HTTP_API_MODE = "/api/mode";
    public static final String HTTP_API_VALVE = "/api/valve";
    
    // Serial Port Configuration
    public static final String SERIAL_PORT_NAME = "/dev/cu.usbmodem1301";
    public static final int SERIAL_BAUD_RATE = 9600;
    
    // Control Loop Configuration
    public static final int CONTROL_LOOP_PERIOD_MS = 100;
    
    // Valve Control Values
    public static final int VALVE_FULLY_CLOSED = 0;
    public static final int VALVE_HALF_OPEN = 50;
    public static final int VALVE_FULLY_OPEN = 100;
    
    // System States
    public static final String STATE_AUTOMATIC = "AUTOMATIC";
    public static final String STATE_MANUAL = "MANUAL";
    public static final String STATE_UNCONNECTED = "UNCONNECTED";
    public static final String STATE_NOT_AVAILABLE = "NOT AVAILABLE";
    
    private SystemConfiguration() {
        // Private constructor to prevent instantiation
    }
}

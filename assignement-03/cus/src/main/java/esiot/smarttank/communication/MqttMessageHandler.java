package esiot.smarttank.communication;

/**
 * Defines contract for MQTT message handling in the system.
 */
public interface MqttMessageHandler {
    
    /**
     * Initializes the MQTT connection and subscribes to necessary topics.
     * 
     * @return true if initialization successful, false otherwise
     */
    boolean initialize();
    
    /**
     * Disconnects from the MQTT broker.
     */
    void disconnect();
    
    /**
     * Checks if the MQTT connection is active.
     * 
     * @return true if connected, false otherwise
     */
    boolean isConnected();
}

package esiot.smarttank;

import org.eclipse.paho.client.mqttv3.IMqttDeliveryToken;
import org.eclipse.paho.client.mqttv3.MqttCallback;
import org.eclipse.paho.client.mqttv3.MqttClient;
import org.eclipse.paho.client.mqttv3.MqttException;
import org.eclipse.paho.client.mqttv3.MqttMessage;

import esiot.smarttank.communication.MqttMessageHandler;
import esiot.smarttank.config.SystemConfiguration;
import esiot.smarttank.state.SystemState;

/**
 * Handles MQTT communication with the TMS (Tank Monitoring Subsystem).
 * Receives water level measurements and status updates via MQTT protocol.
 */
public final class MqttCommImpl implements MqttMessageHandler {

    private MqttClient mqttClient;
    private final SystemState systemState;
    private boolean connected;

    public MqttCommImpl(final SystemState state) {
        this.systemState = state;
        this.mqttClient = null;
        this.connected = false;
    }

    @Override
    public boolean initialize() {
        try {
            final String clientId = "CUS_" + System.currentTimeMillis();
            mqttClient = new MqttClient(
                SystemConfiguration.MQTT_BROKER_URL, 
                clientId
            );
            
            mqttClient.setCallback(createMqttCallback());
            mqttClient.connect();
            mqttClient.subscribe(SystemConfiguration.MQTT_TOPIC_WATER_LEVEL);
            
            connected = true;
            System.out.println("MQTT: Connected and subscribed to " + 
                             SystemConfiguration.MQTT_TOPIC_WATER_LEVEL);
            return true;
            
        } catch (final MqttException e) {
            System.err.println("MQTT: Connection failed - " + e.getMessage());
            e.printStackTrace();
            return false;
        }
    }

    /**
     * Creates the MQTT callback handler for processing incoming messages.
     * 
     * @return MqttCallback implementation
     */
    private MqttCallback createMqttCallback() {
        return new MqttCallback() {
            @Override
            public void connectionLost(final Throwable cause) {
                System.err.println("MQTT: Connection lost - " + cause.getMessage());
                connected = false;
            }

            @Override
            public void messageArrived(final String topic, final MqttMessage message) 
                    throws Exception {
                final String payload = new String(message.getPayload()).trim();
                if (!payload.isEmpty() && SystemConfiguration.MQTT_TOPIC_WATER_LEVEL.equals(topic)) {
                    processWaterLevelMessage(payload);
                }
            }

            @Override
            public void deliveryComplete(final IMqttDeliveryToken token) {
                // Not used in this implementation
            }
        };
    }

    /**
     * Processes incoming water level message from TMS.
     * 
     * @param payload the water level value as string
     */
    private void processWaterLevelMessage(final String payload) {
        try {
            final double waterLevel = Double.parseDouble(payload);
            systemState.setWaterLevel(waterLevel);
            System.out.println("MQTT: Received water level - " + waterLevel);
        } catch (final NumberFormatException e) {
            System.err.println("MQTT: Invalid water level format - " + payload);
        }
    }

    @Override
    public boolean isConnected() {
        return connected && mqttClient != null && mqttClient.isConnected();
    }

    @Override
    public void disconnect() {
        try {
            if (mqttClient != null && mqttClient.isConnected()) {
                mqttClient.disconnect();
                mqttClient.close();
                connected = false;
                System.out.println("MQTT: Disconnected.");
            }
        } catch (final MqttException e) {
            System.err.println("MQTT: Error during disconnect - " + e.getMessage());
        }
    }
}

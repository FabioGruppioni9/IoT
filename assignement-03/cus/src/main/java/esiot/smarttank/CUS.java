package esiot.smarttank;

import java.util.Timer;
import java.util.TimerTask;

import esiot.smarttank.config.SystemConfiguration;
import esiot.smarttank.state.SystemState;
import esiot.smarttank.control.ValveControlStrategy;

/**
 * Control Unit Subsystem (CUS) - Main backend server for Smart Tank Monitoring System.
 * 
 * Responsibilities:
 * - Coordinates communication between TMS (Tank Monitoring) and WCS (Water Channel) subsystems
 * - Implements valve control logic based on water level thresholds
 * - Manages HTTP API for the Dashboard (DBS)
 * - Monitors system connection status and handles timeouts
 * 
 * Communication:
 * - MQTT: Receives water level data from TMS
 * - Serial: Sends valve commands and receives status from WCS
 * - HTTP: Serves REST API for DBS dashboard
 */
public final class CUS {

    private static SystemState systemState;
    private static SerialCommImpl serialCommunication;
    private static MqttCommImpl mqttCommunication;
    private static HttpServerImpl httpServer;
    private static ValveControlStrategy valveController;
    private static Timer controlLoopTimer;
    private static boolean unconnectedModeNotified;

    public static void main(final String[] args) {
        System.out.println("=== Smart Tank Monitoring System (CUS) ===");
        
        // Initialize system state
        systemState = new SystemState();
        unconnectedModeNotified = false;
        
        // Initialize communication components
        initializeSerialCommunication();
        initializeMqttCommunication();
        initializeHttpServer();
        
        // Initialize valve control logic
        valveController = new ValveControlStrategy(systemState);
        
        // Start the main control loop
        startControlLoop();
        
        System.out.println("=== System Ready ===");
    }

    /**
     * Initializes serial communication with WCS subsystem.
     */
    private static void initializeSerialCommunication() {
        serialCommunication = new SerialCommImpl(systemState);
        if (serialCommunication.initialize(SystemConfiguration.SERIAL_PORT_NAME)) {
            System.out.println("CUS: Serial communication initialized");
        } else {
            System.err.println("CUS: Serial initialization failed - system may not function properly");
        }
    }

    /**
     * Initializes MQTT communication with TMS subsystem.
     */
    private static void initializeMqttCommunication() {
        mqttCommunication = new MqttCommImpl(systemState);
        if (mqttCommunication.initialize()) {
            System.out.println("CUS: MQTT communication initialized");
        } else {
            System.err.println("CUS: MQTT initialization failed - system may not function properly");
        }
    }

    /**
     * Initializes HTTP server for DBS dashboard.
     */
    private static void initializeHttpServer() {
        httpServer = new HttpServerImpl(systemState, serialCommunication);
        try {
            httpServer.startServer(SystemConfiguration.HTTP_SERVER_PORT);
            System.out.println("CUS: HTTP server initialized");
        } catch (final Exception e) {
            System.err.println("CUS: HTTP server startup failed - " + e.getMessage());
            e.printStackTrace();
        }
    }

    /**
     * Starts the main control loop that processes system logic at regular intervals.
     * The control loop:
     * 1. Checks connection status
     * 2. Calculates valve opening based on water level and mode
     * 3. Sends valve commands to WCS
     */
    private static void startControlLoop() {
        controlLoopTimer = new Timer("ControlLoopTimer", true);
        controlLoopTimer.scheduleAtFixedRate(new TimerTask() {
            @Override
            public void run() {
                executeControlLogic();
            }
        }, 0, SystemConfiguration.CONTROL_LOOP_PERIOD_MS);
    }

    /**
     * Executes the main control logic of the system.
     * 
     * Logic flow:
     * 1. Check if connection timeout has been exceeded
     * 2. If timeout, enter UNCONNECTED state and close valve
     * 3. If in AUTOMATIC mode, calculate valve opening based on water level thresholds:
     *    - Level > L2: Open valve 100% (critical)
     *    - L1 < Level <= L2 (for > T1): Open valve 50% (medium)
     *    - Level <= L1: Close valve (0%)
     * 4. Send calculated valve opening to WCS
     */
    private static void executeControlLogic() {
        try {
            // Handle connection timeout
            if (systemState.isTimeoutExceeded()) {
                if (!SystemConfiguration.STATE_UNCONNECTED.equals(systemState.getOperatingMode())) {
                    systemState.setOperatingMode(SystemConfiguration.STATE_UNCONNECTED);
                    System.out.println("ALARM: Connection timeout - entering UNCONNECTED state");
                }
                if (!unconnectedModeNotified) {
                    serialCommunication.sendModeCommand(SystemConfiguration.STATE_UNCONNECTED);
                    unconnectedModeNotified = true;
                }
            } else if (unconnectedModeNotified) {
                serialCommunication.sendModeCommand(systemState.getOperatingMode());
                unconnectedModeNotified = false;
            }

            // Calculate and send valve opening
            final int calculatedValve = valveController.calculateValveOpening();
            if (calculatedValve != systemState.getValveOpening()) {
                systemState.setValveOpening(calculatedValve);
                serialCommunication.sendValveCommand(calculatedValve);
            }

        } catch (final Exception e) {
            System.err.println("CUS: Error in control logic - " + e.getMessage());
            e.printStackTrace();
        }
    }

    /**
     * Gracefully shuts down the system.
     */
    public static void shutdown() {
        System.out.println("CUS: Shutting down...");
        
        if (controlLoopTimer != null) {
            controlLoopTimer.cancel();
        }
        
        if (serialCommunication != null) {
            serialCommunication.close();
        }
        
        if (mqttCommunication != null) {
            mqttCommunication.disconnect();
        }
        
        System.out.println("CUS: Shutdown complete");
    }
}

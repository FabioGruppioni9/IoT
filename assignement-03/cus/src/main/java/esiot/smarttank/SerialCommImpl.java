package esiot.smarttank;

import com.fazecast.jSerialComm.SerialPort;
import com.fazecast.jSerialComm.SerialPortDataListener;
import com.fazecast.jSerialComm.SerialPortEvent;

import esiot.smarttank.communication.HardwareCommandSender;
import esiot.smarttank.config.SystemConfiguration;
import esiot.smarttank.state.SystemState;

/**
 * Manages serial communication with the WCS (Water Channel Subsystem).
 * Handles bidirectional communication for valve commands and status updates.
 */
public final class SerialCommImpl implements HardwareCommandSender {

    private SerialPort port;
    private final SystemState systemState;

    public SerialCommImpl(final SystemState state) {
        this.systemState = state;
        this.port = null;
    }

    /**
     * Initializes serial port communication with WCS.
     * 
     * @param portName the name of the serial port (e.g., "COM3")
     * @return true if port opened successfully, false otherwise
     */
    public boolean initialize(final String portName) {
        try {
            port = SerialPort.getCommPort(portName);
            port.setBaudRate(SystemConfiguration.SERIAL_BAUD_RATE);
            port.setComPortTimeouts(SerialPort.TIMEOUT_READ_SEMI_BLOCKING, 0, 0);
            
            if (port.openPort()) {
                System.out.println("SERIAL: Port " + portName + " opened successfully.");
                attachDataListener();
                return true;
            } else {
                System.err.println("SERIAL: Failed to open port " + portName);
                return false;
            }
        } catch (final Exception e) {
            System.err.println("SERIAL: Initialization error - " + e.getMessage());
            e.printStackTrace();
            return false;
        }
    }

    /**
     * Attaches data listener to serial port for incoming messages from WCS.
     */
    private void attachDataListener() {
        port.addDataListener(new SerialPortDataListener() {
            private final StringBuilder messageBuffer = new StringBuilder();

            @Override
            public int getListeningEvents() {
                return SerialPort.LISTENING_EVENT_DATA_AVAILABLE;
            }

            @Override
            public void serialEvent(final SerialPortEvent event) {
                if (event.getEventType() != SerialPort.LISTENING_EVENT_DATA_AVAILABLE) {
                    return;
                }

                final byte[] newData = new byte[port.bytesAvailable()];
                final int numRead = port.readBytes(newData, newData.length);

                if (numRead > 0) {
                    messageBuffer.append(new String(newData));
                    processIncomingMessages(messageBuffer);
                }
            }
        });
    }

    /**
     * Processes incoming messages from WCS and updates system state accordingly.
     * 
     * Message format:
     * - MOD:MANUAL - Mode change to MANUAL
     * - MOD:AUTO - Mode change to AUTOMATIC
     * - MOD:UNCONNECTED - WCS connection lost
     * - LEVEL:value - Water level reading (for dashboard)
     * - VALVE:value - Current valve opening percentage
     * 
     * @param buffer the message buffer to process
     */
    private void processIncomingMessages(final StringBuilder buffer) {
        int newlineIndex = buffer.indexOf("\n");
        while (newlineIndex != -1) {
            final String msg = buffer.substring(0, newlineIndex).trim();
            buffer.delete(0, newlineIndex + 1);

            if (msg.equals("MOD:MANUAL")) {
                systemState.setOperatingMode(SystemConfiguration.STATE_MANUAL);
            } else if (msg.equals("MOD:AUTO")) {
                systemState.setOperatingMode(SystemConfiguration.STATE_AUTOMATIC);
            } else if (msg.equals("MOD:UNCONNECTED")) {
                systemState.setOperatingMode(SystemConfiguration.STATE_UNCONNECTED);
            } else if (msg.startsWith("LEVEL:")) {
                parseWaterLevel(msg);
            } else if (msg.startsWith("VALVE:")) {
                parseValveOpening(msg);
            }
            
            newlineIndex = buffer.indexOf("\n");
        }
    }

    /**
     * Parses water level message and updates system state.
     * 
     * @param message the level message (format: LEVEL:value)
     */
    private void parseWaterLevel(final String message) {
        try {
            final double level = Double.parseDouble(message.substring(6));
            systemState.setWaterLevel(level);
        } catch (final NumberFormatException e) {
            System.err.println("SERIAL: Invalid water level format - " + message);
        }
    }

    /**
     * Parses valve opening message and updates system state.
     * 
     * @param message the valve message (format: VALVE:value)
     */
    private void parseValveOpening(final String message) {
        try {
            final int percentage = Integer.parseInt(message.substring(6));
            systemState.setValveOpening(percentage);
        } catch (final NumberFormatException e) {
            System.err.println("SERIAL: Invalid valve percentage format - " + message);
        }
    }

    @Override
    public void sendValveCommand(final int percentage) {
        if (isPortOpen()) {
            final String command = "VALVE:" + percentage + "\n";
            port.writeBytes(command.getBytes(), command.length());
        }
    }

    @Override
    public void sendModeCommand(final String mode) {
        if (isPortOpen()) {
            final String command = mapModeToCommand(mode);
            port.writeBytes(command.getBytes(), command.length());
            System.out.println("SERIAL: Sent mode command - " + command.trim());
        }
    }

    /**
     * Maps system mode to serial command format.
     * 
     * @param mode the system mode (AUTOMATIC, MANUAL, UNCONNECTED)
     * @return the corresponding serial command
     */
    private String mapModeToCommand(final String mode) {
        if (SystemConfiguration.STATE_MANUAL.equals(mode)) {
            return "CMD:MANUAL\n";
        } else if (SystemConfiguration.STATE_AUTOMATIC.equals(mode)) {
            return "CMD:AUTO\n";
        } else {
            return "CMD:UNCONNECTED\n";
        }
    }

    /**
     * Checks if the serial port is open and ready for communication.
     * 
     * @return true if port is open, false otherwise
     */
    private boolean isPortOpen() {
        return port != null && port.isOpen();
    }

    /**
     * Closes the serial port and releases resources.
     */
    public void close() {
        if (isPortOpen()) {
            port.closePort();
            System.out.println("SERIAL: Port closed.");
        }
    }
}

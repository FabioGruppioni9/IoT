package it.unibo;

import jssc.SerialPort;
import jssc.SerialPortEvent;
import jssc.SerialPortEventListener;
import jssc.SerialPortException;

/**
 * Wraps jSSC serial communication.
 * Uses an event-driven approach: when a full line arrives,
 * it fires the MessageCallback instead of using a polling loop.
 */
public class SerialChannel implements SerialPortEventListener {

    /**
     * Callback invoked (on the jSSC event thread) when a complete line
     * has been received from the serial port.
     */
    public interface MessageCallback {
        void onMessage(String line);
    }

    private static final int BAUD = 9600;

    private final SerialPort     port;
    private final MessageCallback callback;
    private final StringBuilder  buffer = new StringBuilder();

    /**
     * Opens the serial port and starts listening.
     * @param portName  e.g. "COM3" or "/dev/ttyUSB0"
     * @param cb        called for each complete line received
     * @throws SerialPortException if the port cannot be opened
     */
    public SerialChannel(final String portName, final MessageCallback cb)
            throws SerialPortException {
        this.callback = cb;
        port = new SerialPort(portName);
        port.openPort();
        port.setParams(BAUD,
                SerialPort.DATABITS_8,
                SerialPort.STOPBITS_1,
                SerialPort.PARITY_NONE);
        port.setFlowControlMode(SerialPort.FLOWCONTROL_NONE);
        port.addEventListener(this);
    }

    /** Sends a line to the Arduino (appends newline). */
    public void send(final String msg) {
        try {
            port.writeString(msg + "\n");
        } catch (final SerialPortException e) {
            e.printStackTrace();
        }
    }

    /** Closes the serial port cleanly. */
    public void close() {
        try {
            port.removeEventListener();
            port.closePort();
        } catch (final SerialPortException e) {
            e.printStackTrace();
        }
    }

    @Override
    public void serialEvent(final SerialPortEvent event) {
        if (!event.isRXCHAR()) return;
        try {
            final String chunk = port.readString(event.getEventValue());
            if (chunk == null) return;

            buffer.append(chunk.replace("\r", ""));

            int idx;
            while ((idx = buffer.indexOf("\n")) >= 0) {
                final String line = buffer.substring(0, idx).trim();
                buffer.delete(0, idx + 1);
                if (!line.isEmpty()) callback.onMessage(line);
            }
        } catch (final SerialPortException e) {
            e.printStackTrace();
        }
    }
}
package it.unibo;

import java.util.ArrayList;
import java.util.List;
import javax.swing.SwingUtilities;

/**
 * Controller for the Drone Remote Unit.
 *
 * Acts as the Observable in the Observer pattern:
 *   - maintains a list of DRUObserver instances
 *   - notifies them whenever a message from Arduino is processed
 *   - exposes action methods (connect, disconnect, sendTakeoff, sendLand)
 *     that the View calls in response to user input
 *
 * Serial messages are received event-driven via SerialChannel
 * and processed on the Swing EDT via SwingUtilities.invokeLater.
 */
public class DRUController {

    private final List<DRUObserver> observers = new ArrayList<>();
    private SerialChannel channel;

    // ----------------------------------------------------------------
    //  Observer registration
    // ----------------------------------------------------------------

    public void addObserver(final DRUObserver obs) {
        observers.add(obs);
    }

    // ----------------------------------------------------------------
    //  Actions triggered by the View
    // ----------------------------------------------------------------

    public void connect(final String portName) {
        try {
            channel = new SerialChannel(portName, this::onSerialMessage);
            notifyConnectionChanged(true);
        } catch (final Exception e) {
            notifyError("Cannot connect to " + portName + ": " + e.getMessage());
        }
    }

    public void disconnect() {
        if (channel != null) {
            channel.close();
            channel = null;
        }
        notifyConnectionChanged(false);
    }

    public void sendTakeoff() {
        if (channel != null) channel.send("CMD:TAKEOFF");
    }

    public void sendLand() {
        if (channel != null) channel.send("CMD:LAND");
    }

    // ----------------------------------------------------------------
    //  Serial message processing (runs on EDT via invokeLater)
    // ----------------------------------------------------------------

    private void onSerialMessage(final String line) {
        SwingUtilities.invokeLater(() -> parseAndNotify(line));
    }

    private void parseAndNotify(final String msg) {
        if (msg.startsWith("STATE:")) {
            final String state = msg.substring(6);
            notifyStateChanged(state);
            notifyAlarmChanged(state.equals("ALARM"));

        } else if (msg.startsWith("DIST:")) {
            notifyDistanceUpdated(msg.substring(5));

        } else if (msg.startsWith("TEMP:")) {
            notifyTemperatureUpdated(msg.substring(5));

        } else if (msg.startsWith("MOV:")) {
            notifyMotionUpdated(msg.substring(4));

        } else if (msg.equals("PREALARM:ON")) {
            notifyStateChanged("PRE-ALARM");

        } else if (msg.equals("PREALARM:OFF")) {
            notifyStateChanged("NORMAL");

        } else if (msg.equals("ALARM:DRONE_OUTSIDE")) {
            notifyAlarmChanged(true);
            notifyError("ALARM: drone is outside the hangar!");
        }
    }

    // ----------------------------------------------------------------
    //  Notify helpers
    // ----------------------------------------------------------------

    private void notifyStateChanged(final String s) {
        observers.forEach(o -> o.onStateChanged(s));
    }

    private void notifyDistanceUpdated(final String d) {
        observers.forEach(o -> o.onDistanceUpdated(d));
    }

    private void notifyTemperatureUpdated(final String t) {
        observers.forEach(o -> o.onTemperatureUpdated(t));
    }

    private void notifyMotionUpdated(final String m) {
        observers.forEach(o -> o.onMotionUpdated(m));
    }

    private void notifyAlarmChanged(final boolean a) {
        observers.forEach(o -> o.onAlarmChanged(a));
    }

    private void notifyConnectionChanged(final boolean c) {
        observers.forEach(o -> o.onConnectionChanged(c));
    }

    private void notifyError(final String msg) {
        observers.forEach(o -> o.onError(msg));
    }
}

package it.unibo;

/**
 * Observer interface for the Drone Remote Unit.
 * DRUView implements this to receive updates from DRUController.
 */
public interface DRUObserver {

    /** Called when the hangar FSM state changes. */
    void onStateChanged(String state);

    /** Called when a new distance reading arrives (during landing). */
    void onDistanceUpdated(String dist);

    /** Called when a new temperature reading arrives. */
    void onTemperatureUpdated(String temp);

    /** Called when the PIR motion status changes. */
    void onMotionUpdated(String motion);

    /** Called when the alarm status changes. */
    void onAlarmChanged(boolean active);

    /** Called when the serial connection is established or closed. */
    void onConnectionChanged(boolean connected);

    /** Called when a non-fatal error occurs (e.g. port not found). */
    void onError(String message);
}

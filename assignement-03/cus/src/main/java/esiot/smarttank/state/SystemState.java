package esiot.smarttank.state;

import esiot.smarttank.config.SystemConfiguration;

/**
 * Manages the internal state of the Tank Monitoring System.
 * Encapsulates all state variables and provides thread-safe access.
 */
public class SystemState {
    
    private String operatingMode;
    private double waterLevel;
    private int valveOpening;
    private long lastMessageTime;
    private long timeAboveThreshold;
    
    public SystemState() {
        this.operatingMode = SystemConfiguration.STATE_AUTOMATIC;
        this.waterLevel = 0.0;
        this.valveOpening = SystemConfiguration.VALVE_FULLY_CLOSED;
        this.lastMessageTime = System.currentTimeMillis();
        this.timeAboveThreshold = 0;
    }
    
    // Getters
    public synchronized String getOperatingMode() {
        return operatingMode;
    }
    
    public synchronized double getWaterLevel() {
        return waterLevel;
    }
    
    public synchronized int getValveOpening() {
        return valveOpening;
    }
    
    public synchronized long getLastMessageTime() {
        return lastMessageTime;
    }
    
    public synchronized long getTimeAboveThreshold() {
        return timeAboveThreshold;
    }
    
    // Setters
    public synchronized void setOperatingMode(final String mode) {
        if (isValidMode(mode)) {
            this.operatingMode = mode;
        }
    }
    
    public synchronized void setWaterLevel(final double level) {
        this.waterLevel = level;
        this.lastMessageTime = System.currentTimeMillis();
        if (SystemConfiguration.STATE_UNCONNECTED.equals(this.operatingMode)) {
            this.operatingMode = SystemConfiguration.STATE_AUTOMATIC;
        }
    }
    
    public synchronized void setValveOpening(final int percentage) {
        if (percentage >= SystemConfiguration.VALVE_FULLY_CLOSED && 
            percentage <= SystemConfiguration.VALVE_FULLY_OPEN) {
            this.valveOpening = percentage;
        }
    }
    
    public synchronized void setTimeAboveThreshold(final long time) {
        this.timeAboveThreshold = time;
    }
    
    public synchronized void resetTimeAboveThreshold() {
        this.timeAboveThreshold = 0;
    }
    
    public synchronized boolean isConnectionActive() {
        final long elapsed = System.currentTimeMillis() - lastMessageTime;
        return elapsed <= SystemConfiguration.TIME_CONNECTION_TIMEOUT_MS;
    }
    
    public synchronized boolean isTimeoutExceeded() {
        final long elapsed = System.currentTimeMillis() - lastMessageTime;
        return elapsed > SystemConfiguration.TIME_CONNECTION_TIMEOUT_MS;
    }
    
    private boolean isValidMode(final String mode) {
        return mode.equals(SystemConfiguration.STATE_AUTOMATIC) ||
               mode.equals(SystemConfiguration.STATE_MANUAL) ||
               mode.equals(SystemConfiguration.STATE_UNCONNECTED);
    }
}

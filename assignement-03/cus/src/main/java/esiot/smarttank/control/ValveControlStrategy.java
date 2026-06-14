package esiot.smarttank.control;

import esiot.smarttank.config.SystemConfiguration;
import esiot.smarttank.state.SystemState;

/**
 * Encapsulates the valve control logic for the Tank Monitoring System.
 * Implements the control strategy for automatic water level management.
 */
public class ValveControlStrategy {
    
    private final SystemState state;
    
    public ValveControlStrategy(final SystemState systemState) {
        this.state = systemState;
    }
    
    /**
     * Calculates the valve opening percentage based on water level and mode.
     * In AUTOMATIC mode, applies the control logic based on thresholds.
     * In MANUAL or UNCONNECTED mode, maintains current valve state or closes it.
     * 
     * @return the calculated valve opening percentage (0-100)
     */
    public int calculateValveOpening() {
        if (state.isTimeoutExceeded()) {
            state.setOperatingMode(SystemConfiguration.STATE_UNCONNECTED);
            return SystemConfiguration.VALVE_FULLY_CLOSED;
        }
        
        if (SystemConfiguration.STATE_AUTOMATIC.equals(state.getOperatingMode())) {
            return calculateAutomaticValveOpening();
        } else if (SystemConfiguration.STATE_UNCONNECTED.equals(state.getOperatingMode())) {
            return SystemConfiguration.VALVE_FULLY_CLOSED;
        }
        
        // MANUAL mode: maintain current valve opening
        return state.getValveOpening();
    }
    
    /**
     * Calculates valve opening in AUTOMATIC mode based on water level thresholds.
     * 
     * Logic:
     * - If level > L2: valve fully open (100%)
     * - If L1 < level <= L2 and duration > T1: valve half open (50%)
     * - Otherwise: valve closed (0%)
     * 
     * @return the valve opening percentage
     */
    private int calculateAutomaticValveOpening() {
        final double waterLevel = state.getWaterLevel();
        final long now = System.currentTimeMillis();
        
        if (waterLevel > SystemConfiguration.LEVEL_THRESHOLD_2) {
            // Critical level: open valve fully
            state.resetTimeAboveThreshold();
            return SystemConfiguration.VALVE_FULLY_OPEN;
        } 
        else if (waterLevel > SystemConfiguration.LEVEL_THRESHOLD_1) {
            // Intermediate level: start monitoring time
            if (state.getTimeAboveThreshold() == 0) {
                state.setTimeAboveThreshold(now);
            }
            
            final long elapsedTime = now - state.getTimeAboveThreshold();
            if (elapsedTime > SystemConfiguration.TIME_LEVEL_PERSISTENCE_MS) {
                // Time threshold exceeded: open valve halfway
                return SystemConfiguration.VALVE_HALF_OPEN;
            }
            return SystemConfiguration.VALVE_FULLY_CLOSED;
        } 
        else {
            // Below threshold: close valve and reset timer
            state.resetTimeAboveThreshold();
            return SystemConfiguration.VALVE_FULLY_CLOSED;
        }
    }
}

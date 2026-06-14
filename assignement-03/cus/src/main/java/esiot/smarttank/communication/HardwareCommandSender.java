package esiot.smarttank.communication;

/**
 * Defines contract for outbound command transmission to hardware subsystems.
 */
public interface HardwareCommandSender {
    
    /**
     * Sends valve opening command to the WCS subsystem.
     * 
     * @param percentage the valve opening percentage (0-100)
     */
    void sendValveCommand(final int percentage);
    
    /**
     * Sends mode change command to the WCS subsystem.
     * 
     * @param mode the new mode: AUTOMATIC, MANUAL, or UNCONNECTED
     */
    void sendModeCommand(final String mode);
}

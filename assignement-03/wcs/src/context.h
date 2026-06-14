#ifndef __CONTEXT__
#define __CONTEXT__

#include "constants.h"

/**
 * Encapsulates the state context of the WCS subsystem.
 * Manages all internal variables related to valve control and system mode.
 */
class SystemContext {
  private:
    int manualValveLevel;           // Valve opening when in MANUAL mode (0-100%)
    bool buttonActionTriggered;     // Flag indicating button press detected
    int remoteAutomaticValveLevel;  // Valve opening commanded by CUS in AUTOMATIC mode
    bool connectionToRemoteSystemLost;  // Flag indicating connection loss to CUS
    OperatingMode currentOperatingMode; // Current system mode
    int activeValveLevel;           // Current actual valve opening (0-100%)
    
  public:
    SystemContext();
    
    // Manual mode interface
    void setManualValveLevel(int level);
    int getManualValveLevel();
    
    // Button interface
    void setButtonActionTriggered(bool triggered);
    bool isButtonPressed();
    bool consumeButtonAction(); 
    
    // Remote automatic control interface
    void setRemoteAutomaticValveLevel(int level);
    int getRemoteAutomaticValveLevel();
    
    // Connection status interface
    void setConnectionLostStatus(bool lost);
    bool isConnectionLost();
    
    // Operating mode interface
    void setCurrentOperatingMode(OperatingMode mode);
    OperatingMode getCurrentOperatingMode();
    
    // Valve control interface
    void setActiveValveLevel(int level);
    int getActiveValveLevel();
};

// Backward compatibility alias
typedef SystemContext Context;

#endif

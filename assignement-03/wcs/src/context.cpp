#include "context.h"

SystemContext::SystemContext() {
  manualValveLevel = 0;
  buttonActionTriggered = false;
  remoteAutomaticValveLevel = 0;
  connectionToRemoteSystemLost = false;
  currentOperatingMode = AUTOMATIC;
  activeValveLevel = 0;
}

void SystemContext::setManualValveLevel(int level) { 
  if (level >= 0 && level <= 100) {
    manualValveLevel = level;
  }
}

int SystemContext::getManualValveLevel() { 
  return manualValveLevel;
}

void SystemContext::setButtonActionTriggered(bool triggered) {
  buttonActionTriggered = triggered;
}

bool SystemContext::isButtonPressed() {
  return buttonActionTriggered;
}

bool SystemContext::consumeButtonAction() {
  if (buttonActionTriggered) {
    buttonActionTriggered = false;
    return true;
  }
  return false;
}

void SystemContext::setRemoteAutomaticValveLevel(int level) { 
  if (level >= 0 && level <= 100) {
    remoteAutomaticValveLevel = level;
  }
}

int SystemContext::getRemoteAutomaticValveLevel() {
  return remoteAutomaticValveLevel;
}

void SystemContext::setConnectionLostStatus(bool lost) {
  connectionToRemoteSystemLost = lost;
}

bool SystemContext::isConnectionLost() {
  return connectionToRemoteSystemLost;
}

void SystemContext::setCurrentOperatingMode(OperatingMode mode) {
  currentOperatingMode = mode;
}

OperatingMode SystemContext::getCurrentOperatingMode() {
  return currentOperatingMode;
}

void SystemContext::setActiveValveLevel(int level) {
  if (level >= 0 && level <= 100) {
    activeValveLevel = level;
  }
}

int SystemContext::getActiveValveLevel() {
  return activeValveLevel;
}

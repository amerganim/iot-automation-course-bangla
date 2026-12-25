// Fixed settings of this program.
#pragma once

const char *const FIRMWARE_VERSION = "1.0.0";     // change it for every update

const int LED_PIN = 15;                           // status light
const int SETUP_BUTTON_PIN = 6;                   // hold it when the board starts

// Use a different password for every device. Print it on the label.
const char *const SETUP_PASSWORD = "change-me-123";

const unsigned long HEALTH_TIME = 60000;
const unsigned long SETUP_PAGE_TIME = 300000;
const unsigned long WATCHDOG_TIME = 60000;

// Fixed settings of this program. Change them before you build a product.
#pragma once

const char *const FIRMWARE_VERSION = "1.0.0";     // change it for every update

const int LED_PIN = 15;                           // status light
const int SETUP_BUTTON_PIN = 6;                   // hold it when the board starts

// The Wi-Fi of the setup page. Use a different password for every device.
// Print the password on the label of the box.
const char *const SETUP_PASSWORD = "change-me-123";

const unsigned long HEALTH_TIME = 60000;          // send the health report every minute
const unsigned long SETUP_PAGE_TIME = 300000;     // close the setup page after 5 minutes
const unsigned long WATCHDOG_TIME = 60000;        // restart if the program hangs

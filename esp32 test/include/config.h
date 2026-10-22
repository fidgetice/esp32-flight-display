// Header file to define configurable options

#ifndef CONFIG_H
#define CONFIG_H

// Panel dimensions
#define PANEL_WIDTH  64 // panel width
#define PANEL_HEIGHT 32 // panel height
#define PANELS_NUM   2  // Number of chained panels
const int distance = 15; // distance for search
const int brightness = 25; // brightness
const int refresh_rate = 3000; // rate at which the pannel requests new planes


bool only_commercial = true; // set for only commercial and corpo aircraft?
const bool serial_enable = true; // output serial?



#endif
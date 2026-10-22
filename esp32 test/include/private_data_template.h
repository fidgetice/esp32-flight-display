#ifndef PRIVATE_DATA_H
#define PRIVATE_DATA_H

// requires subscription to the adsb exchange api at https://rapidapi.com/adsbx/api/adsbexchange-com1

const char* ssid = "your ssid here";
const char* password = "your wifi password here";
const char* rapidAPI_key = "your api key here"; 
const double my_lat = 0; // your latitude here
const double my_lon = 0; // your longitude here
// you can find the lat and lon cordinates for where you want to run this here https://www.latlong.net/

const char* certificate = \
"-----BEGIN CERTIFICATE-----\n" \
// your cerfiticate here
"-----END CERTIFICATE-----\n";

#endif
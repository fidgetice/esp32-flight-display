// The master headder file. also indludes all sub header files

#ifndef MASTER_H
#define MASTER_H

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <iostream>
#include <ArduinoJson.h>
#include <TinyGPS++.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <Adafruit_GFX.h>

// user data header files
#include <private_data.h>
#include <config.h>

//global vars
MatrixPanel_I2S_DMA *dma_display = nullptr;

String serverName = "https://adsbexchange-com1.p.rapidapi.com/v2/lat/";
String server = "https://adsbexchange-com1.p.rapidapi.com/v2/lat/";
String rpi = "http://192.168.0.96/dump1090/data/aircraft.json";
String hexdb = "https://hexdb.io/api/v1/";

int src = -1;
int http_response;
int decen_error = 0;

WiFiClientSecure rapidapi;
WiFiClientSecure hexdb_client;

HTTPClient rapidapi_https;
HTTPClient rpilocal_http;
HTTPClient hexdb_https;


#endif
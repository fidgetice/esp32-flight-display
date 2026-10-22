/*
This is my flight tracker program.
It's designed to track the nearast aircraft to you within a search distance and display its information on a 64x32 led matrix display.
I used this one https://www.amazon.com/dp/B0BRBGHFKQ?ref=ppx_yo2ov_dt_b_fed_asin_title&th=1 paired with a doit esp32 devkit1
Credit to mrcodetastic for the hub75 display library.

Stuff to do:
switch over to aero api bc its cheaper
switch to openskyfetcher bc its cheaper
get images to draw and make it draw the airline's icon in 32x32 and if no icon found draw aircraft company logo instead
might need to create a little bit of hosting with cloudflare to fetch the images and tables to associate those images with

fix weird route text bug
*/

#include <master.h> // before configuring make sure to make a private_data.h file using the included private_data_template.h file

//define functions
JsonDocument get_aircrafts(int d){
  decen_error = 0;

  int max  = 5;
  int counter = 0;
  int httpResponseCode;

  // Your Domain name with URL path or IP address with path
  serverName = server + String(my_lat, 3) + "/lon/" + String(my_lon, 3) + "/dist/" + String(distance) + "/";
  Serial.println(serverName);
  rapidapi_https.begin(rapidapi, serverName);
    
  // Specify content-type header
  rapidapi_https.addHeader("rapidapi-key", rapidAPI_key);
  rapidapi_https.addHeader("x-rapidapi-host", "adsbexchange-com1.p.rapidapi.com");
  // Data to send with HTTP POST
  String httpRequestData = "";
  // Send HTTP POST request


  while((httpResponseCode != 200)&(counter < max))
  {
    httpResponseCode = rapidapi_https.GET();
    Serial.print("HTTPs Response code: ");
    Serial.println(httpResponseCode);
    counter++;
  }
  String response = rapidapi_https.getString();
  //Serial.println(response);

  JsonDocument response_json;
      
  DeserializationError error = deserializeJson(response_json, response.c_str());
  http_response = httpResponseCode;
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    http_response = -1;
    JsonDocument blank;
    rapidapi_https.end();
    decen_error = 1;
    return blank;
  }
  // Free resources
  rapidapi_https.end();

  return response_json["ac"];
}

JsonDocument get_aircrafts_local()
{
  decen_error = 0;

  int max  = 5;
  int counter = 0;
  int httpResponseCode;

  //HTTPClient rpilocal_http;
  Serial.println(rpi);
  rpilocal_http.begin(rpi.c_str());

  while((httpResponseCode != 200)&(counter < max))
  {
    httpResponseCode = rpilocal_http.GET();
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    counter++;
  }
  String response = rpilocal_http.getString();
  
  JsonDocument response_json;
  
  DeserializationError error = deserializeJson(response_json, response.c_str());
  Serial.println(error.f_str());
  http_response = httpResponseCode;
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    http_response = -1;
    JsonDocument blank;
    rpilocal_http.end();
    decen_error = 2;
    return blank;
  }
  
  rpilocal_http.end();

  return response_json["aircraft"];
}

JsonDocument get_closest_aircraft_local(JsonArray in){
  JsonDocument closest;
  double close_dist = -1; // init to detect error
  for (JsonDocument obj : in){
    double d = TinyGPSPlus::distanceBetween(my_lat,my_lon,obj["lat"],obj["lon"]); // get distance between
    // If not only commercial get any closest.
    if ((!only_commercial) && (obj["altitude"] != "ground")) 
    {
      if (close_dist < 0)
      {
        closest = obj;
        close_dist = d;
      }
      else if (d < close_dist)
      {
        closest = obj;
        close_dist = d;
      }
    }
    // If only commercial. Only add if the closest is of the acceptable types.
    else if((obj["altitude"] != "ground") && (only_commercial && ((obj["category"] == "A3")||(obj["category"] == "A4")||(obj["category"] == "A5")||(obj["category"] == "A6")))){
      if (close_dist < 0)
      {
        closest = obj;
        close_dist = d;
      }
      else if (d < close_dist)
      {
        closest = obj;
        close_dist = d;
      }
    }
  }
  if (close_dist == -1)
  {
    closest["error"] = -1;
  }
  return closest;
}

JsonDocument get_closest_aircraft(JsonArray in){
  JsonDocument closest;
  double close_dist = -1; // init to detect error
  for (JsonDocument obj : in){
    double d = TinyGPSPlus::distanceBetween(my_lat,my_lon,obj["lat"],obj["lon"]); // get distance between
    // If not only commercial get any closest.
    if ((!only_commercial) && (obj["alt_baro"] != "ground")) // add seen filter
    {
      if (close_dist < 0)
      {
        closest = obj;
        close_dist = d;
      }
      else if (d < close_dist)
      {
        closest = obj;
        close_dist = d;
      }
    }
    // If only commercial. Only add if the closest is of the acceptable types.
    else if((obj["alt_baro"] != "ground") && (only_commercial && ((obj["category"] == "A3")||(obj["category"] == "A4")||(obj["category"] == "A5")||(obj["category"] == "A6")))){ // add seen filter
      if (close_dist < 0)
      {
        closest = obj;
        close_dist = d;
      }
      else if (d < close_dist)
      {
        closest = obj;
        close_dist = d;
      }
    }
  }
  if (close_dist == -1)
  {
    closest["error"] = -1;
  }
  return closest;
}

JsonDocument get_closest_adsbex()
{
  http_response = -1;
  int trys = 0;
  int max_trys = 1;
  JsonDocument aircrafts;
  JsonDocument aircraft2;
  JsonArray closest;
  String closest_str;

  while((aircraft2["error"] == -1)&(trys<max_trys))
  {
    aircrafts = get_aircrafts(distance); // get all aircrafts within distance 
    serializeJson(aircrafts, closest_str); // turn into json doc
    closest = aircrafts.as<JsonArray>(); // turn into json array of aircafts
    aircraft2 = (JsonDocument)get_closest_aircraft(closest); // get the actual closest plane
    trys ++;
  }
  if(decen_error != 2) src = 1;
  //src = 1;
  return(aircraft2);

}

JsonDocument get_closest_local()
{
  http_response = -1;
  int trys = 0;
  int max_trys = 1;
  JsonDocument aircrafts;
  JsonDocument aircraft3;
  JsonArray closest;
  String closest_str;

  while((http_response !=200)&(trys<max_trys))
  {

    aircrafts = get_aircrafts_local(); // get all aircrafts on rpi 
    serializeJson(aircrafts, closest_str); // turn into json doc
    closest = aircrafts.as<JsonArray>(); // turn into json array of aircafts
    aircraft3 = (JsonDocument)get_closest_aircraft_local(closest); // get the actual closest plane using the rpi format
    trys ++;
  }
  if(decen_error != 1) src = 0;
  //src = 0;
  return(aircraft3);
}

JsonDocument get_aircraft_info(String hx)
{
  int httpResponseCode = -1;
  int counter = 0;
  int max = 5;

  serverName = hexdb+"aircraft/"+hx;
  Serial.println(serverName);
  hexdb_https.begin(hexdb_client, serverName);

  while((httpResponseCode != 200)&(httpResponseCode != 404)&(counter < max))
  { 
    httpResponseCode = hexdb_https.GET();
    Serial.print("HTTPs Response code: ");
    Serial.println(httpResponseCode);
    counter++;
  }
  String response = hexdb_https.getString();
  //Serial.println(response);

  JsonDocument response_json;
      
  DeserializationError error = deserializeJson(response_json, response.c_str());
  //http_response = httpResponseCode;
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    //http_response = -1;
    JsonDocument blank;
    return blank;
  }
  // Free resources
  hexdb_https.end();

  return response_json;
}

JsonDocument get_rte(String callsign)
{
  int httpResponseCode = -1;
  int counter = 0;
  int max = 5;

  serverName = hexdb+"route/icao/"+callsign;
  Serial.println(serverName);
  hexdb_https.begin(hexdb_client, serverName);
  

  while((httpResponseCode != 200)&(httpResponseCode != 404)&(counter < max))
  {  
    httpResponseCode = hexdb_https.GET();
    Serial.print("HTTPs Response code: ");
    Serial.println(httpResponseCode);
    counter++;
  }
  String response = hexdb_https.getString();
  Serial.println(response);

  JsonDocument response_json;
      
  DeserializationError error = deserializeJson(response_json, response.c_str());
  //http_response = httpResponseCode;
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    //http_response = -1;
    JsonDocument blank;
    return blank;
  }
  // Free resources
  hexdb_https.end();

  return response_json;
}

//start setup
void setup() {
  HUB75_I2S_CFG mxconfig(
    PANEL_WIDTH,   // Width
    PANEL_HEIGHT,  // Height
    PANELS_NUM     // Panels chained
  );
  // If using FM6126A driver chip (common on newer panels):
  // mxconfig.driver = HUB75_I2S_CFG::FM6126A;
  // INIT display
  dma_display = new MatrixPanel_I2S_DMA(mxconfig);
  dma_display->begin();
  dma_display->setBrightness8(brightness); // 0-255, start low to avoid excessive power draw
  dma_display->setTextSize(1);
  dma_display->cp437(true);
  dma_display->setTextWrap(true);
  dma_display->setCursor(0,0);

  // print starting
  dma_display->println("starting.....");
  delay(5000);

  // clear display
  dma_display->clearScreen();
  dma_display->setCursor(0,0);

  // emable serial if enabled
  if (serial_enable) Serial.begin(115200);

  // start wifi
  WiFi.begin(ssid, password);
  dma_display->println("connecting");
  Serial.println("connecting");

  // connect wifi
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    dma_display->print(".");
  }
  dma_display->clearScreen();
  dma_display->setCursor(0,0);
  dma_display->println("connected");
  Serial.println("Connected to Wi-Fi!");
  Serial.println(WiFi.localIP());
  dma_display->println(WiFi.localIP());

  rapidapi.setCACert(certificate);
  hexdb_client.setCACert(hexdb_cert); // need new certificate - done

  delay(3000);
  
  // wifi connected ready to start requesting clear screen and print
  dma_display->clearScreen();
  dma_display->setCursor(0,0);
  dma_display->println("searching");
  dma_display->setTextWrap(false);
}


void loop() {
  
  if(WiFi.status()== WL_CONNECTED)
  {
    // init vars
    JsonDocument aircraft;
    JsonDocument flt;
    JsonDocument rte;
    String reg;
    String type;
    String flight;
    String route;
    int altitude;
    float gs = 0.0;
    double trk;
    int vr;
    int err;

    /*
    aircrafts = get_aircrafts(distance); // get all aircrafts within distance 
    serializeJson(aircrafts, closest_str); // turn into json doc
    closest = aircrafts.as<JsonArray>(); // turn into json array of aircafts
    aircraft = (JsonDocument)get_closest_aircraft(closest); // get the actual closest plane
    err = aircraft["error"];
    */
    aircraft = get_closest_local();
    if((aircraft["error"] == -1)&(http_response != 200)) aircraft = get_closest_adsbex();



    try
    {//try this if aircraft are found
      if (http_response != 200)
      {
        Serial.println("Bad HTTPS Request :(");
      }
      else if (err != -1)
      {
        String test_str;
        serializeJson(aircraft, test_str);
        Serial.println(test_str);
        //Serial.println("else code:"+http_response); // print responce code
        //Serial.println("aircraft found"); 

        //corelate the variables from the response

        if(src == 0)
        {
          flt = get_aircraft_info((const char*)aircraft["hex"]);
          
          type = (const char*)flt["ICAOTypeCode"];
          flight = (const char*)aircraft["flight"];
          
          rte = get_rte(flight);
          route = (const char*)rte["route"];

          //reg = (const char*)aircraft["flight"];
          gs = aircraft["speed"];
          trk = aircraft["track"];
          vr = aircraft["vert_rate"];
          altitude = aircraft["altitude"];
          delay(1000);
          Serial.print("The closest aircraft is:\nFlight: "+flight+ " "+route+"\nRegistration: "+reg+"\nType:"+type+"\nAltitude: "+altitude+"ft\nGS: "+gs+"mph\nTRK: "+trk+"deg\n VR: "+vr+"ft/s\n");
          //dma_display->clearScreen();

          dma_display->clearScreen();
          dma_display->setCursor(0,0);
          //dma_display->println(flight+"\nType: "+type+"\n"+altitude+"ft\n"+gs+"mph");
          dma_display->printf("%s %.*s\nType:%s SRC:PiLocal\nALT:%dft %dft/m\nSpeed:%.1fmph", flight, 9, route, type, altitude, vr, gs);
        }
        else if(src == 1)
        {
          flt = get_aircraft_info((const char*)aircraft["hex"]);
          rte = get_rte(flight);
          route = (const char*)rte["route"];
          reg = (const char*)aircraft["r"];
          type = (const char*)aircraft["t"];
          flight = (const char*)aircraft["flight"];
          gs = aircraft["gs"];
          trk = aircraft["trk"];
          vr = aircraft["baro_rate"];
          altitude = aircraft["alt_baro"];
          delay(1000);
          Serial.print("The closest aircraft is:\nFlight: "+flight+ " "+route+"\nRegistration: "+reg+"\nType:"+type+"\nAltitude: "+altitude+"ft\nGS: "+gs+"mph\nTRK: "+trk+"deg\n VR: "+vr+"ft/s\n");
          //dma_display->clearScreen();

          dma_display->clearScreen();
          dma_display->setCursor(0,0);
          //dma_display->println(flight+"\nType: "+type+"\n"+altitude+"ft\n"+gs+"mph");
          dma_display->printf("%s %.*s\nType:%s SRC:ADSB ex\nALT:%dft %dft/m\nSpeed:%.1fmph", flight, 9, route, type, altitude, vr, gs);
        }
        else
        {
          Serial.println("idk something fucked up");
        }

      }
      else
      {
        Serial.println("no flight found");
        dma_display->clearScreen();
        dma_display->setCursor(0,0);
        dma_display->println("No acft in\nrange");
        delay(refresh_rate);
      }
    }
    catch(...){
      if ((aircraft[0] == -1)||(aircraft["flight"] != ""))
      {// no aircraft found
        Serial.println("No aircraft found. Try increasing search radius.");
        dma_display->clearScreen();
        dma_display->setCursor(0,0);
        dma_display->println("No acft in\nrange");
      }
      else
      {// something broke bro
        Serial.println("Unknown Error 1");
        dma_display->clearScreen();
        dma_display->setCursor(0,0);
        dma_display->println("Unknown Error 1");
      }

    }
  }
  else { //reconnect wifi if disconnected
    Serial.println("Wi-Fi Disconnected! Attempting to reconnect.");
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED)
    {
      delay(500);
      Serial.print(".");
    }
    Serial.println("Reconnected to Wi-Fi!");
    Serial.println(WiFi.localIP());
  }
  src = -1;
  delay(refresh_rate);
}
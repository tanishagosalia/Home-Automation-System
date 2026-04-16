#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

DHT dht(13, DHT11);

WebServer server(80); // port number

const char* ssid = "Tanisha's S21 FE";
const char* password = "16102004";

// Static IP configuration
IPAddress staticIP(192, 168, 76, 5); // ESP32 static IP
IPAddress gateway(192,168,76,228);    // IP Address of your network gateway (router)
IPAddress subnet(255, 255, 255, 0);   // Subnet mask
IPAddress primaryDNS(192,168,76,228); // Primary DNS (optional)
IPAddress secondaryDNS(0, 0, 0, 0);   // Secondary DNS (optional)

/********* STRINGS ***************/
//HOME SCREEN
String GledOn, GledOff; 
String garageOn, garageOff;
String gateOn, gateOff;

//HALL
String HwhiteOn, HwhiteOff;
String HwindOn, HwindOff;
String HfanOn, HfanOff; 

//ROOM 1
String R1whiteOn, R1whiteOff;
String R1windOn, R1windOff;
String R1fanOn, R1fanOff;

//ROOM 2

//KITCHEN
String KledOn, KledOff;

/*************** FUNCTIONS **************/

/***** HOME SCREEN FUNCTIONS *****/
//Garden lights on
void GLEDturnOn()
{
  digitalWrite(23, HIGH);
  server.send (200, "text/html", GledOn);
}
//Garden lights off
void GLEDturnOff()
{
  digitalWrite(23, LOW);
  server.send(200, "text/html", GledOff);
}

//Garage door open
void GARAGEturnOn()
{
  digitalWrite(26, HIGH);
  delay(4000);
  digitalWrite(26, LOW);
  server.send (200, "text/html", garageOn);
}
//Garage door close
void GARAGEturnOff()
{
  digitalWrite(27, HIGH);
  delay(4000);
  digitalWrite(27, LOW);
  server.send (200, "text/html", garageOff);
}

//Gate open
void GATEturnOn()
{
  digitalWrite(14, HIGH);
  delay(3000);
  digitalWrite(14, LOW);
  server.send (200, "text/html", gateOn);
}
//Gate close
void GATEturnOff()
{
  digitalWrite(12, HIGH);
  delay(3000);
  digitalWrite(12, LOW);
  server.send (200, "text/html", gateOff);
}

//Temperature & Humidity (dht11)
void DHThandleReadings() 
{
  float DHTtempValue = dht.readTemperature();
  float DHThumiValue = dht.readHumidity();

  // Check if the readings failed
  if (isnan(DHTtempValue) || isnan(DHThumiValue)) {
    server.send(500, "text/plain", "Failed to read from DHT sensor!");
  } else {
    String response = String(DHTtempValue) + String(DHThumiValue);
    server.send(200, "text/plain", response);
  }
}

// /***** HALL FUNCTIONS *****/
//RGB 
//SET PINS  
const int redPin = 32;
const int greenPin = 33;
const int bluePin = 25;

//pwm channels 
const int redChannel = 0;
const int greenChannel = 1;
const int blueChannel = 2;

//Define pwm frquency and resolution
const int freq = 5000;
const int resolution = 8; 

//red light
void RGBREDturnOn()
{
  ledcWrite(redChannel, 255);
  ledcWrite(greenChannel, 0);
  ledcWrite(blueChannel, 0);
}
//violet light
void RGBVIOturnOn()
{
  ledcWrite(redChannel, 102);
  ledcWrite(greenChannel, 0);
  ledcWrite(blueChannel, 204);
}
//blue light 
void RGBBLUEturnOn()
{
  ledcWrite(redChannel, 0);
  ledcWrite(greenChannel, 128);
  ledcWrite(blueChannel, 255);
}

//RGB light off
void RGBturnOff() 
{
  ledcWrite(redChannel, 0);  // Set red channel to 0
  ledcWrite(greenChannel, 0);  // Set green channel to 0
  ledcWrite(blueChannel, 0);  // Set blue channel to 0
}

//Hall white light on
void HWHITEturnOn()
{
  digitalWrite(3, HIGH);
  server.send (200, "text/html", HwhiteOn);
}
//Hall white light off
void HWHITEturnOff()
{
  digitalWrite(3, LOW);
  server.send(200, "text/html", HwhiteOff);
}

//Hall window open
void HWINDturnOn()
{
  digitalWrite(19, HIGH);
  delay(3000);
  digitalWrite(19, LOW);
  server.send(200, "text/html", HwindOn);
}
//Hall window close
void HWINDturnOff()
{
  digitalWrite(18, HIGH);
  delay(3000);
  digitalWrite(18, LOW);
  server.send(200, "text/html", HwindOff);
}

//Hall fan on
void HFANturnOn()
{
  digitalWrite(15, HIGH);
  server.send(200, "text/html", HfanOn);
}
//Hall fan off
void HFANturnOff()
{
  digitalWrite(15, LOW);
  server.send(200, "text/html", HfanOff);
}

/****** ROOM 1 FUNCTIONS ********/
//room1 white light on
void R1WHITEturnOn()
{
  digitalWrite(1, HIGH);
  server.send (200, "text/html", R1whiteOn);
}
//room1 white light off
void R1WHITEturnOff()
{
  digitalWrite(1, LOW);
  server.send(200, "text/html", R1whiteOff);
}

//Room 1 Window open
void R1WINDturnOn()
{
  digitalWrite(17, HIGH);
  delay(2000);
  digitalWrite(17, LOW);
  server.send(200, "text/html", R1windOn);
}
// //Room 1 Window close
void R1WINDturnOff ()
{
  digitalWrite(16, HIGH);
  delay(2000);
  digitalWrite(16, LOW);
  server.send(200, "text/html", R1windOff);
}

// //Room 1 fan on
void R1FANturnOn()
{
  digitalWrite(22, HIGH);
  server.send(200, "text/html", R1fanOn);
}
//Room 1 fan off
void R1FANturnOff()
{
  digitalWrite(22, LOW);
  server.send(200, "text/html", R1fanOff);
}

/****** ROOM 2 FUNCTIONS ********/

/****** KITCHEN ********/
//Kitchen white light on
void KLEDturnOn()
{
  digitalWrite(21, HIGH);
  server.send (200, "text/html", KledOn);
}
//Kitchen white light off
void KLEDturnOff()
{
  digitalWrite(21, LOW);
  server.send(200, "text/html", KledOff);
}



void setup() 
{
  dht.begin();
  delay(2000);

  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  // Configuring static IP
  if(!WiFi.config(staticIP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("Failed to configure Static IP");
  } else {
    Serial.println("Static IP configured!");
  }
  
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());  // Print the ESP32 IP address to Serial Monitor

/************************ SERVER ***********************/
/** HOME SCREEN **/
  //Garden lights 
  server.on("/garden/lightOn", GLEDturnOn);
  server.on("/garden/lightOff", GLEDturnOff);
  //Garage door
  server.on("/garage/doorOpen", GARAGEturnOff);
  server.on("/garage/doorClose", GARAGEturnOn);
  //Gate
  // server.on("/garden/gateOpen", GATEturnOn);
  // server.on("/garden/gateClose", GATEturnOff);

  //dht11
  server.on("/DHTValues", DHThandleReadings);

/** HALL **/
  //Hall RGB lights
  ledcSetup(redChannel, freq, resolution);
  ledcSetup(greenChannel, freq, resolution);
  ledcSetup(blueChannel, freq, resolution);

  //Attach pins to corresponding pwm channels RGB 1
  ledcAttachPin(redPin, redChannel);
  ledcAttachPin(greenPin, greenChannel);
  ledcAttachPin(bluePin, blueChannel);

  server.on("/livingRoom/redLightOn", RGBREDturnOn);
  server.on("/livingRoom/greenLightOn", RGBVIOturnOn);
  server.on("/livingRoom/blueLightOn", RGBBLUEturnOn);
  server.on("/livingRoom/rgbOff", RGBturnOff);

  //Hall white light
  server.on("/livingRoom/whiteLightOn", HWHITEturnOn);
  server.on("/livingRoom/whiteLightOff", HWHITEturnOff);

  //Hall window
  server.on("/livingRoom/windowOpen", HWINDturnOff);
  server.on("/livingRoom/windowClosed", HWINDturnOn);
  //Hall fan
  server.on("/livingRoom/fanOn", HFANturnOn);
  server.on("/livingRoom/fanOff", HFANturnOff);

/** ROOM 1 **/
  //Hall white light
  server.on("/bedroom/whiteLightOn", R1WHITEturnOn);
  server.on("/bedroom/whiteLightOff", R1WHITEturnOff);
  //Room 1 Window 
  server.on("/bedroom/windowOpen", R1WINDturnOff);
  server.on("/bedroom/windowClose", R1WINDturnOn);
  //Room 1 fan
  server.on("/bedroom/fanOn", R1FANturnOn);
  server.on("/bedroom/fanOff", R1FANturnOff);

/** ROOM 2 **/

/** KITCHEN **/
  server.on("/kitchen/whiteLightOn", KLEDturnOn);
  server.on("/kitchen/whiteLightOff", KLEDturnOff);
  

  server.begin();

/********************* Pin modes *****************/
//home screen
  pinMode(23, OUTPUT); //Garden lights
  pinMode(26, OUTPUT); //Garage door open
  pinMode(27, OUTPUT); //Garage door close
  pinMode(14, OUTPUT); //Gate open
  pinMode(12, OUTPUT); //Gate close

//hall
  pinMode(3, OUTPUT); //Hall white light
  pinMode(19, OUTPUT); //Hall window open
  pinMode(18, OUTPUT); //Hall window close
  pinMode(15, OUTPUT); //Hall fan on/off

//room 1
  pinMode(1, OUTPUT); //Room 1 white light
  pinMode(17, OUTPUT); //Room 1 window open
  pinMode(16, OUTPUT); //Room 1 window close
  pinMode(22, OUTPUT); //Room 1 fan on/off

//room 2

//kitchen
  pinMode(21, OUTPUT); //Kitchen light on/off


/*************** Set all pins low **************/
//home screen
  digitalWrite(23, LOW); //37
  digitalWrite(26, LOW); //10
  digitalWrite(27, LOW); //11
  digitalWrite(14, LOW); //12
  digitalWrite(12, LOW); //13

//hall
  digitalWrite(3, LOW); //34
  digitalWrite(19, LOW); //31
  digitalWrite(18, LOW); //30
  digitalWrite(15, LOW); //23

//room 1
  digitalWrite(1, LOW); //35
  digitalWrite(17, LOW); //28
  digitalWrite(16, LOW); //27
  digitalWrite(22, LOW); //36

//room 2

//kitchen
  digitalWrite(21, LOW); //33

}

void loop() 
{
  server.handleClient();
  delay(1);
}



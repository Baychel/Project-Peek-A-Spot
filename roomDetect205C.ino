#include <Adafruit_MLX90640.h>
#include <Wire.h>
#ifndef ETH_PHY_TYPE
#define ETH_PHY_TYPE  ETH_PHY_LAN8720
#define ETH_PHY_ADDR  0
#define ETH_PHY_MDC   23
#define ETH_PHY_MDIO  18
#define ETH_PHY_POWER 12
#define ETH_CLK_MODE  ETH_CLOCK_GPIO0_OUT
#endif
#include <ETH.h>
#include <HTTPClient.h>
//ROOM 205C CODE! (only difference is the json print changes the room name for distinction)
const char* serverName = "http://10.45.64.5:5000"; //my pi's ip and temporary server for debugging

Adafruit_MLX90640 mlx;
float frame[32*24]; //full frame of temperature

void setup() {
  Serial.begin(115200);
  delay(1000);
  ETH.begin();

  Serial.println("MLX90640 Occupancy Test");
  Wire.begin(13,5); //GPIO 13 = SDA, GPIO 5 = SCL
  if(!mlx.begin(MLX90640_I2CADDR_DEFAULT, &Wire)) {
    Serial.println("MLX gone..?");
    return;
  }
  Serial.println("Found MLX");
  mlx.setMode(MLX90640_CHESS);
  mlx.setResolution(MLX90640_ADC_18BIT);
  mlx.setRefreshRate(MLX90640_2_HZ);
}

void loop(){
  if (mlx.getFrame(frame) !=0){
    Serial.println("failed to read frame");
    delay(1000);
    return;
  }
//making variables to be updated in the actual loop here:
  float maxTemp = -1000;
  float minTemp =1000;
  float avgTemp =0;
  int validPixels =0; //added to fix the nan result of sensor noise for 205C
  int hotPixels =0; //to note, the frame size can only capture 768 pixels!! (32x24 array)
//setting max, min, average, and pixel count prior to full test loop
  for (int i =0; i<32 * 24; i++){
    float t =frame[i];
    if (isnan(t)) {
      continue;
    }
    if(t >maxTemp) maxTemp=t;
    if(t <minTemp) minTemp=t;

    avgTemp += t; //adding each pixel's temp to running total = 'avgTemp"
    validPixels++;
    }
    
    if (validPixels ==0) {
      Serial.println("No valid pixels found");
      delay(1000);
      return;
    }
    avgTemp =avgTemp/validPixels; //average = total sum of pixels/ num of values
    float exAvg = avgTemp + 3.0; //exceed average
    for(int i = 0; i<32*24; i++){
      float t=frame[i]; //adaptive hot pixel counting prep
      if (isnan(t)) {
        continue;
      }
    if(t>exAvg) {
      hotPixels++;  //counting amount of hot pixels within frame using exceed average
    }
  }

//true or false boolean loop for occupancy
  bool occupied =(maxTemp>exAvg && hotPixels>20);
  if (ETH.linkUp()){
    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-type", "application/json");

    String json = "{";
    json += "\"room\":\"LSC 205C\",";
    json += "\"occupied\":" + String(occupied ? "true" : "false") + ",";
    json += "\"maxTemp\":" + String(maxTemp) + ",";
    json += "\"hotPixels\":" + String(hotPixels);
    json += "}";

    int httpResponseCode = http.POST(json);
    Serial.print("HTTP Response: ");
    Serial.println(httpResponseCode);
    http.end();
  }
//displaying everything for testing purposes
  Serial.println("===================================");
  Serial.print("Valid pixels: ");
  Serial.println(validPixels);
 
  //Serial.println("===================================");
  Serial.print("Min temp: ");
  Serial.print(minTemp);
  Serial.println(" C");

  Serial.print("Avg temp: ");
  Serial.print(avgTemp);
  Serial.println(" C");

  Serial.print("Adaptive Average: ");
  Serial.print(exAvg);
  Serial.println(" C");

  Serial.print("Max temp: ");
  Serial.print(maxTemp);
  Serial.println(" C");

  Serial.print("Hot pixels above adaptive avg: ");
  Serial.println(hotPixels);

  Serial.print("Room status: ");
  if (occupied) { //displaying boolean result (true/fale, occupied/available)
    Serial.println("OCCUPIED");
  } else {
    Serial.println("AVAILABLE");
  }

  delay(2000);
}
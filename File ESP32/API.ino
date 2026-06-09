#include <SoftwareSerial.h>

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <string.h>
#include <ArduinoJson.h>
#include <time.h>


const char* ssid ="Vu Nam";
const char* password = "vunu1234" ;
 
//http config
String weatherUrl="";
String WeatherHanoi="https://api.openweathermap.org/data/2.5/forecast/daily?q=Hanoi&appid=4a47687c9d058baa410df5babfed9718";
String WeatherLondon="https://api.openweathermap.org/data/2.5/forecast/daily?q=London&appid=4a47687c9d058baa410df5babfed9718";
String WeatherMel="https://api.openweathermap.org/data/2.5/forecast/daily?q=Melbourne&appid=4a47687c9d058baa410df5babfed9718";
String WeatherHCM="https://api.openweathermap.org/data/2.5/forecast/daily?q=Ho%20Chi%20Minh&appid=4a47687c9d058baa410df5babfed9718";

SoftwareSerial mySerial(16, 17);
 
 typedef struct 
 {
  float temp;
  float humi;
  int dd;
  int mm;
  int yy;
 }Data;

typedef struct
{
Data data[7];
int fldone;
}sent_Data;
sent_Data sent;
typedef struct 
{
  int ID_city;
}Data_city;

Data_city req1;



void ConverTimeDate(time_t timestamp,int &dd,int &mm,int &yy)
{
  struct tm *timeinfo = localtime(&timestamp);
  dd = timeinfo->tm_mday;
  mm = timeinfo->tm_mon + 1;
  yy = timeinfo->tm_year +1900;
}

 void getWeatherData(Data_city &ref) {
    HTTPClient http;
    Serial.printf("IDCity: %d\n",ref.ID_city);
    switch(ref.ID_city)
    {
      case 0:
      weatherUrl = WeatherHanoi ;
      break;
      case 1:
      weatherUrl = WeatherLondon;
      break;
      case 2:
      weatherUrl = WeatherHCM;
      break;
      case 3:
      weatherUrl = WeatherMel;
      break;
    }
    http.begin(weatherUrl.c_str());  
    int httpCode = http.GET();  

    if (httpCode == 200) {
        String payload = http.getString();  
        Serial.println(payload);

        
        StaticJsonDocument<1024> doc;
        DeserializationError error = deserializeJson(doc, payload);

        if (error) {
            Serial.println(F("Failed to parse JSON"));
            return;
        }

        // Lấy số ngày trong dự báo
        int days = doc["cnt"].as<int>();

        // Mảng để lưu trữ dữ liệu thời tiết
       

        // Lặp qua từng ngày
        for (int i = 0; i < days; i++) {
           sent.data[i].temp = doc["list"][i]["temp"]["day"].as<float>() -273 ;  
            sent.data[i].humi = doc["list"][i]["humidity"].as<float>();  
            sent.data[i].dd = doc["list"][i]["dt"].as<int>();  

            // Chuyển đổi timestamp sang ngày tháng năm
            time_t timestamp = sent.data[i].dd;
            ConverTimeDate(timestamp,sent.data[i].dd,sent.data[i].mm,sent.data[i].yy);
           sent.fldone=1;
            Serial.printf("Day: %02d/%02d/%04d, Temp: %.2f°C, Humidity: %.2f%%\n",
                          sent.data[i].dd, sent.data[i].mm, sent.data[i].yy,
                          sent.data[i].temp, sent.data[i].humi);
        }
    } else {
        Serial.println("Error on HTTP request");
    }
    
    http.end();  
}

void setup() {
  Serial.begin(115200);
  mySerial.begin(9600,SWSERIAL_8N1);
  //setup wifi
  WiFi.begin(ssid,password);
  Serial.println("conecting");
  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if(mySerial.available())
 {  
  mySerial.read((uint8_t*)&req1,sizeof(Data_city));
   unsigned long startTime = millis();
    Serial.printf("IDCity: %d\n",req1.ID_city);
  getWeatherData(req1);
  unsigned long endTime = millis(); // Lấy thời gian kết thúc (ms)
   unsigned long elapsedTime = endTime - startTime;
   Serial.print("Thời gian thực hiện (ms): ");
  Serial.println(elapsedTime);
  
    mySerial.write((uint8_t*)&sent,sizeof(sent_Data));  
 }
}
 

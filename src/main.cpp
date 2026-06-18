#include <Arduino.h>

const int soil_sensor_pin = 34;//pin connected to soil sensor
const int relay_pin=23; //pin connected to relay module
float previous_millis=0;
float interval=3000; //interval to read soil moisture 

const float ALPHA=0.1; //filtering factor for low pass filter

float low_threshold=30;
float high_threshold=70;

const float wet=3200;
const float dry=1200;

float filtered_value = 0.0;

enum STATES{
  WET,
  PUMP_STARTS,
  PUMP_RUNNING
};
STATES state=WET;

void setup() {
  Serial.begin(115200);
  Serial.println("---AUTOMATED IRRIGATION SYSTEM---");

  digitalWrite(relay_pin,LOW); //relay is off
  pinMode(relay_pin,OUTPUT);

  filtered_value = analogRead(soil_sensor_pin);
  

}

void loop() {

  float current_time=millis();
  if(current_time-previous_millis>=interval){
    previous_millis=current_time;
    float raw=analogRead(soil_sensor_pin);
    filtered_value=(ALPHA * raw) + ((1.0 - ALPHA) * filtered_value);

    float constrained=constrain(filtered_value,dry,wet);
    float moisture=map(constrained,dry,wet,0,100);

    switch(state){
      case WET:
        digitalWrite(relay_pin,HIGH);
        if (moisture<low_threshold){
          Serial.println("Soil is dry, starting pump...");
          state=PUMP_STARTS;
        }
        break;

      case PUMP_STARTS:
       digitalWrite(relay_pin,LOW);
       Serial.println("Pump is starting...");
       state=PUMP_RUNNING;
       break;

      case PUMP_RUNNING:
       digitalWrite(relay_pin,LOW);

       if(moisture>high_threshold){
        Serial.println("Soil is wet, stopping pump...");
        digitalWrite(relay_pin,HIGH);
        state =WET;
       }
       break;

  }
  
  Serial.println("==============================");
  Serial.print("Raw ADC Value:    "); Serial.println((int)raw);
  Serial.print("Filtered Value:   "); Serial.println(filtered_value, 1); // Prints with 1 decimal place
  Serial.print("Moisture Level:   "); Serial.print((int)moisture); Serial.println("%");
}
}
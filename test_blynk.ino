// Code created by MOHD SOHAIL ///
///Electronics is Fun ////////
// Fixed..!! Nodemcu problem ////

// change this thing according to your template, otherwise your device will not come Online //
////////////////////////////////////////////////////////////////////////////////////////////////////////
#define BLYNK_TEMPLATE_ID "TMPL3iNzL_g82"
#define BLYNK_TEMPLATE_NAME "Blynk Online"
#define BLYNK_AUTH_TOKEN "R0zgFN3Qy3pOaSgIH4ZwCU3ElkA_VXAo"

// ////////////////////////////////////////////////////////////////////////////////////////////////////////

// // Put your WIFI Name in SSID and Password in pass //
// // Make sure to Put correct name and credentials //
// // Mobile, Laptop, and ESP8266 Wifi module, all must be connected to same wifi network //

// ////////////////////////////////////////////////////////////////////////////////////////////////////////

// char ssid[] = "OPPO A58";         // put your wifi name here same exactly
// char pass[] = "I don't know";        // put your wifi password here

// // ////////////////////////////////////////////////////////////////////////////////////////////////////////
// #define BLYNK_PRINT Serial   // library link in description
// #include <ESP8266WiFi.h>     // library link in description
// #include <WiFiClient.h>
// #include <BlynkSimpleEsp8266.h>

// BlynkTimer timer;


// void setup()
// {
//   Serial.begin(115200);
//   delay(10);

//   Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
// }

// void loop()
// {
//   Blynk.run();
//   timer.run();
//  }




#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp8266.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

Adafruit_MPU6050 mpu;
BlynkTimer timer;

char auth[] = "R0zgFN3Qy3pOaSgIH4ZwCU3ElkA_VXAo";  // Make sure this is correct
char ssid[] = "OPPO A58";
char pass[] = "I don't know";

void sendSensor() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  Serial.print("AccelX:");
  Serial.print(a.acceleration.x);
  Serial.print(", AccelY:");
  Serial.print(a.acceleration.y);
  Serial.print(", AccelZ:");
  Serial.print(a.acceleration.z);
  Serial.print(", GyroX:");
  Serial.print(g.gyro.x);
  Serial.print(", GyroY:");
  Serial.print(g.gyro.y);
  Serial.print(", GyroZ:");
  Serial.println(g.gyro.z);

  // Send sensor data to Blynk
  Blynk.virtualWrite(V0, a.acceleration.x);
  Blynk.virtualWrite(V1, a.acceleration.y);
  Blynk.virtualWrite(V2, a.acceleration.z);
  Blynk.virtualWrite(V3, g.gyro.x);
  Blynk.virtualWrite(V4, g.gyro.y);
  Blynk.virtualWrite(V5, g.gyro.z);
}

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("Initializing MPU6050...");
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050 chip. Continuing...");
  } else {
    Serial.println("MPU6050 Found!");

    // Setup motion detection
    mpu.setHighPassFilter(MPU6050_HIGHPASS_0_63_HZ);
    mpu.setMotionDetectionThreshold(1);
    mpu.setMotionDetectionDuration(20);
    mpu.setInterruptPinLatch(true);
    mpu.setInterruptPinPolarity(true);
    mpu.setMotionInterrupt(true);
  }

  Serial.println("Connecting to Blynk...");
  Blynk.begin(auth, ssid, pass);  

  timer.setInterval(100L, sendSensor);
}

void loop() {
  Blynk.run();
  timer.run();
}



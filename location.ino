#include <TinyGPS++.h>

// Phone number to receive SMS
const String PHONE = "+919875438279";

// SIM800L pins
#define rxPin 4
#define txPin 2
HardwareSerial sim800(1);

// GPS pins
#define RXD2 16
#define TXD2 17
HardwareSerial neogps(2);

TinyGPSPlus gps;

// SMS variables
String smsStatus, senderNumber, receivedDate, msg;

void setup() {
  Serial.begin(115200);
  Serial.println("ESP32 Starting...");

  // Initialize SIM800L
  sim800.begin(9600, SERIAL_8N1, rxPin, txPin);
  Serial.println("SIM800L Initialized");

  // Initialize GPS
  neogps.begin(9600, SERIAL_8N1, RXD2, TXD2);
  Serial.println("GPS Initialized");

  // Configure SIM800L for SMS
  sim800.println("AT+CMGF=1");
  delay(1000);
  sim800.println("AT+CMGD=1,4");
  delay(1000);

  smsStatus = "";
  senderNumber = "";
  receivedDate = "";
  msg = "";
}

void loop() {

  // Read GPS continuously
  printGPSLive();

  // Check SIM800 SMS incoming
  while (sim800.available()) {
    parseData(sim800.readString());
  }

  // Pass-through mode for debugging
  while (Serial.available()) {
    sim800.println(Serial.readString());
  }
}

// -------------------------------------------------------
// CONTINUOUS GPS PRINT FUNCTION
// -------------------------------------------------------
void printGPSLive() {
  while (neogps.available()) {
    gps.encode(neogps.read());
  }

  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 1000) {   // Print every 1 second
    lastPrint = millis();

    Serial.println("------ LIVE GPS DATA ------");
    Serial.print("Valid Fix: ");
    Serial.println(gps.location.isValid());

    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("Speed (km/h): ");
    Serial.println(gps.speed.kmph());

    Serial.println("----------------------------");
  }
}

// -------------------------------------------------------
// PARSE SMS
// -------------------------------------------------------
void parseData(String buff) {
  Serial.println(buff);

  unsigned int index;

  index = buff.indexOf("\r");
  buff.remove(0, index + 2);
  buff.trim();

  if (buff != "OK") {

    index = buff.indexOf(":");
    String cmd = buff.substring(0, index);
    cmd.trim();

    buff.remove(0, index + 2);

    if (cmd == "+CMTI") {
      index = buff.indexOf(",");
      String temp = buff.substring(index + 1);
      temp = "AT+CMGR=" + temp + "\r";
      sim800.println(temp);
    }
    else if (cmd == "+CMGR") {
      extractSms(buff);

      if (senderNumber == PHONE) {
        if (msg == "get location") sendLocation();
        else if (msg == "get speed") sendSpeed();
      }

      sim800.println("AT+CMGD=1,4");
      delay(1000);
    }
  }
}

// -------------------------------------------------------
// EXTRACT SMS CONTENT
// -------------------------------------------------------
void extractSms(String buff) {
  unsigned int index;

  index = buff.indexOf(",");
  smsStatus = buff.substring(1, index - 1);
  buff.remove(0, index + 2);

  senderNumber = buff.substring(0, 13);
  buff.remove(0, 19);

  receivedDate = buff.substring(0, 20);
  buff.remove(0, buff.indexOf("\r"));
  buff.trim();

  index = buff.indexOf("\n\r");
  buff = buff.substring(0, index);
  buff.trim();
  msg = buff;
  msg.toLowerCase();
}

// -------------------------------------------------------
// SEND LOCATION SMS
// -------------------------------------------------------
void sendLocation() {

  bool gotFix = gps.location.isValid();

  Serial.println("------ GPS DATA FOR SMS ------");
  Serial.print("Valid Fix: ");
  Serial.println(gotFix);
  Serial.print("Latitude: ");
  Serial.println(gps.location.lat(), 6);
  Serial.print("Longitude: ");
  Serial.println(gps.location.lng(), 6);
  Serial.println("--------------------------------");

  if (!gotFix) {
    Serial.println("GPS FIX NOT AVAILABLE. TRY OUTDOORS.");
    return;
  }

  sim800.println("AT+CMGF=1");
  delay(1000);
  sim800.print("AT+CMGS=\"" + PHONE + "\"\r");
  delay(1000);
  sim800.print("http://maps.google.com/maps?q=loc:");
  sim800.print(gps.location.lat(), 6);
  sim800.print(",");
  sim800.print(gps.location.lng(), 6);
  delay(200);
  sim800.write(0x1A);
  delay(1000);

  Serial.println("GPS Location SMS SENT!");
}

// -------------------------------------------------------
// SEND SPEED SMS
// -------------------------------------------------------
void sendSpeed() {

  bool gotFix = gps.location.isValid();

  Serial.println("------ GPS SPEED FOR SMS ------");
  Serial.print("Valid Fix: ");
  Serial.println(gotFix);
  Serial.print("Speed (km/h): ");
  Serial.println(gps.speed.kmph());
  Serial.println("--------------------------------");

  if (!gotFix) {
    Serial.println("GPS FIX NOT AVAILABLE. CAN'T SEND SPEED.");
    return;
  }

  sim800.println("AT+CMGF=1");
  delay(1000);
  sim800.print("AT+CMGS=\"" + PHONE + "\"\r");
  delay(1000);
  sim800.print("Speed km/h: ");
  sim800.print(gps.speed.kmph());
  delay(200);
  sim800.write(0x1A);
  delay(1000);

  Serial.println("GPS Speed SMS SENT!");
}


// #include <TinyGPS++.h>

// // Phone numbers to receive SMS
// const String PHONE1 = "+919875438279";
// const String PHONE2 = "+918013739098";

// // SIM800L pins
// #define rxPin 4
// #define txPin 2
// HardwareSerial sim800(1);

// // GPS pins
// #define RXD2 16
// #define TXD2 17
// HardwareSerial neogps(2);

// TinyGPSPlus gps;

// // SMS variables
// String smsStatus, senderNumber, receivedDate, msg;

// void setup() {
//   Serial.begin(115200);
//   Serial.println("ESP32 Starting...");

//   // Initialize SIM800L
//   sim800.begin(9600, SERIAL_8N1, rxPin, txPin);
//   Serial.println("SIM800L Initialized");

//   // Initialize GPS
//   neogps.begin(9600, SERIAL_8N1, RXD2, TXD2);
//   Serial.println("GPS Initialized");

//   // Configure SIM800L for SMS
//   sim800.println("AT+CMGF=1");
//   delay(1000);
//   sim800.println("AT+CMGD=1,4");
//   delay(1000);

//   smsStatus = "";
//   senderNumber = "";
//   receivedDate = "";
//   msg = "";
// }

// void loop() {

//   // Read GPS continuously
//   printGPSLive();

//   // Check SIM800 SMS incoming
//   while (sim800.available()) {
//     parseData(sim800.readString());
//   }

//   // Pass-through for debugging
//   while (Serial.available()) {
//     sim800.println(Serial.readString());
//   }
// }

// // -------------------------------------------------------
// // CONTINUOUS GPS PRINT FUNCTION
// // -------------------------------------------------------
// void printGPSLive() {
//   while (neogps.available()) {
//     gps.encode(neogps.read());
//   }

//   static unsigned long lastPrint = 0;
//   if (millis() - lastPrint >= 1000) {
//     lastPrint = millis();

//     Serial.println("------ LIVE GPS DATA ------");
//     Serial.print("Valid Fix: ");
//     Serial.println(gps.location.isValid());

//     Serial.print("Latitude: ");
//     Serial.println(gps.location.lat(), 6);

//     Serial.print("Longitude: ");
//     Serial.println(gps.location.lng(), 6);

//     Serial.print("Speed (km/h): ");
//     Serial.println(gps.speed.kmph());

//     Serial.println("----------------------------");
//   }
// }

// // -------------------------------------------------------
// // PARSE SMS
// // -------------------------------------------------------
// void parseData(String buff) {
//   Serial.println(buff);

//   unsigned int index;

//   index = buff.indexOf("\r");
//   buff.remove(0, index + 2);
//   buff.trim();

//   if (buff != "OK") {

//     index = buff.indexOf(":");
//     String cmd = buff.substring(0, index);
//     cmd.trim();

//     buff.remove(0, index + 2);

//     if (cmd == "+CMTI") {
//       index = buff.indexOf(",");
//       String temp = buff.substring(index + 1);
//       temp = "AT+CMGR=" + temp + "\r";
//       sim800.println(temp);
//     }
//     else if (cmd == "+CMGR") {
//       extractSms(buff);

//       // Accept commands from either number
//       if (senderNumber == PHONE1 || senderNumber == PHONE2) {
//         if (msg == "get location") sendLocation();
//         else if (msg == "get speed") sendSpeed();
//       }

//       sim800.println("AT+CMGD=1,4");
//       delay(1000);
//     }
//   }
// }

// // -------------------------------------------------------
// // EXTRACT SMS CONTENT
// // -------------------------------------------------------
// void extractSms(String buff) {
//   unsigned int index;

//   index = buff.indexOf(",");
//   smsStatus = buff.substring(1, index - 1);
//   buff.remove(0, index + 2);

//   senderNumber = buff.substring(0, 13);
//   buff.remove(0, 19);

//   receivedDate = buff.substring(0, 20);
//   buff.remove(0, buff.indexOf("\r"));
//   buff.trim();

//   index = buff.indexOf("\n\r");
//   buff = buff.substring(0, index);
//   buff.trim();

//   msg = buff;
//   msg.toLowerCase();
// }

// // -------------------------------------------------------
// // SEND LOCATION SMS TO BOTH NUMBERS
// // -------------------------------------------------------
// void sendLocation() {

//   bool gotFix = gps.location.isValid();

//   if (!gotFix) {
//     Serial.println("GPS FIX NOT AVAILABLE. TRY OUTDOORS.");
//     return;
//   }

//   String link = "http://maps.google.com/maps?q=loc:" +
//                 String(gps.location.lat(), 6) + "," +
//                 String(gps.location.lng(), 6);

//   // Send to PHONE1
//   sim800.println("AT+CMGF=1");
//   delay(500);
//   sim800.print("AT+CMGS=\"" + PHONE1 + "\"\r");
//   delay(500);
//   sim800.print(link);
//   delay(200);
//   sim800.write(0x1A);
//   delay(1000);

//   // Send to PHONE2
//   sim800.println("AT+CMGF=1");
//   delay(500);
//   sim800.print("AT+CMGS=\"" + PHONE2 + "\"\r");
//   delay(500);
//   sim800.print(link);
//   delay(200);
//   sim800.write(0x1A);
//   delay(1000);

//   Serial.println("GPS Location SMS sent to both numbers!");
// }

// // -------------------------------------------------------
// // SEND SPEED SMS TO BOTH NUMBERS
// // -------------------------------------------------------
// void sendSpeed() {

//   bool gotFix = gps.location.isValid();

//   if (!gotFix) {
//     Serial.println("GPS FIX NOT AVAILABLE. CAN'T SEND SPEED.");
//     return;
//   }

//   String spd = "Speed km/h: " + String(gps.speed.kmph());

//   // Send to PHONE1
//   sim800.println("AT+CMGF=1");
//   delay(500);
//   sim800.print("AT+CMGS=\"" + PHONE1 + "\"\r");
//   delay(500);
//   sim800.print(spd);
//   delay(200);
//   sim800.write(0x1A);
//   delay(1000);

//   // Send to PHONE2
//   sim800.println("AT+CMGF=1");
//   delay(500);
//   sim800.print("AT+CMGS=\"" + PHONE2 + "\"\r");
//   delay(500);
//   sim800.print(spd);
//   delay(200);
//   sim800.write(0x1A);
//   delay(1000);

//   Serial.println("GPS Speed SMS sent to both numbers!");
// }

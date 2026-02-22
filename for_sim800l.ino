// #include <SoftwareSerial.h>

// SoftwareSerial SIM800L(2, 3); // RX, TX

// void setup() {
//   SIM800L.begin(9600);    // SIM800L default baud rate
//   Serial.begin(9600);     // Serial monitor for debugging
//   delay(1000);

//   Serial.println("Initializing...");
//   sendSMS("+919875438279", "Hello from Arduino Nano!"); // Replace with recipient number
// }

// void loop() {
//   // nothing here
// }

// void sendSMS(String number, String text) {
//   SIM800L.println("AT");  // Check communication
//   delay(1000);
//   SIM800L.println("AT+CMGF=1"); // Set SMS mode to text
//   delay(1000);
//   SIM800L.print("AT+CMGS=\"");
//   SIM800L.print(number);
//   SIM800L.println("\"");
//   delay(1000);
//   SIM800L.print(text);
//   delay(500);
//   SIM800L.write(26); // CTRL+Z to send SMS
//   delay(5000);       // Wait for SMS to be sent
//   Serial.println("SMS Sent!");
// }





#include <SoftwareSerial.h>

SoftwareSerial SIM800L(2, 3); // RX, TX for SIM800L

// Button pins
const int button1 = 4;
const int button2 = 5;
const int button3 = 6;
const int button4 = 7;

// Phone number to send SMS
String phoneNumber = "+919875438279"; //  recipient number

void setup() {
  SIM800L.begin(9600);
  Serial.begin(9600);

  // Initialize buttons
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  pinMode(button4, INPUT_PULLUP);

  Serial.println("Ready. Press a button to send SMS.");
}

void loop() {
  if (digitalRead(button1) == LOW) {
    sendSMS(phoneNumber, "Give me food or water!");
    delay(500); // Debounce delay
  }
  if (digitalRead(button2) == LOW) {
    sendSMS(phoneNumber, "Give me medicine!");
    delay(500);
  }
  if (digitalRead(button3) == LOW) {
    sendSMS(phoneNumber, "Feeling sick!");
    delay(500);
  }
  if (digitalRead(button4) == LOW) {
    sendSMS(phoneNumber, "Wheelchair problem!");
    delay(500);
  }
}

void sendSMS(String number, String text) {
  SIM800L.println("AT");
  delay(1000);
  SIM800L.println("AT+CMGF=1"); // Text mode
  delay(1000);
  SIM800L.print("AT+CMGS=\"");
  SIM800L.print(number);
  SIM800L.println("\"");
  delay(1000);
  SIM800L.print(text);
  delay(500);
  SIM800L.write(26); // CTRL+Z to send
  delay(5000);
  Serial.println("SMS Sent: " + text);
}



// #include <SoftwareSerial.h>

// SoftwareSerial SIM800L(2, 3); // RX, TX

// // Button pins
// const int button1 = 4;
// const int button2 = 5;
// const int button3 = 6;
// const int button4 = 7;

// // Two numbers
// String numbers[] = {"+919875438279", "+919836170279","+918013739098","+919007629283"};
// int totalNumbers = 4;

// void setup() {
//   Serial.begin(9600);
//   SIM800L.begin(9600);

//   pinMode(button1, INPUT_PULLUP);
//   pinMode(button2, INPUT_PULLUP);
//   pinMode(button3, INPUT_PULLUP);
//   pinMode(button4, INPUT_PULLUP);

//   Serial.println("Ready. Press a button to send SMS to both numbers.");
// }

// void loop() {
//   if (digitalRead(button1) == LOW) sendToAll("Give me food or water!");
//   if (digitalRead(button2) == LOW) sendToAll("Give me medicine!");
//   if (digitalRead(button3) == LOW) sendToAll("Feeling sick!");
//   if (digitalRead(button4) == LOW) sendToAll("Wheelchair problem!");
// }

// void sendToAll(String text) {
//   for (int i = 0; i < totalNumbers; i++) {
//     Serial.println("Sending to: " + numbers[i]);
//     sendSMS(numbers[i], text);
//     delay(15000); // wait 15 seconds to fully complete SMS before next
//   }
// }

// void sendSMS(String number, String text) {
//   SIM800L.println("AT");       
//   delay(1000);
//   SIM800L.println("AT+CMGF=1"); 
//   delay(1000);
//   SIM800L.print("AT+CMGS=\"");
//   SIM800L.print(number);
//   SIM800L.println("\"");
//   delay(1000);

//   SIM800L.print(text);
//   SIM800L.write(26); // CTRL+Z to send
//   Serial.println("Message sent to " + number);

//   // Wait longer to ensure SIM800L has sent the SMS
//   delay(10000);
// }

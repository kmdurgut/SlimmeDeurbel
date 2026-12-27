#include <WiFi.h>
#include "secure.h"

// Netwerk
const IPAddress ip(192, 168, 2, 2);
const IPAddress gateway(0, 0, 0, 0);
const IPAddress subnet(255, 255, 255, 0);

//Drukknop
const int buttonPin = 4; // GPIO10

struct ButtonState {
  bool newPress; // Nieuw drukevent
  bool longHold; // Wordt true na langdurig ingedrukt houden
};

void checkWifi(){
  if(WiFi.status() != WL_CONNECTED){
    Serial.println("Verbinding verloren.");
    while(!connectWifi()){
      Serial.println("Verbinding mislukt door timeout.");
    }
    
  }
}

bool connectWifi(){
    Serial.println("Proberen te verbinden met de server...");

    WiFi.begin(ssid, pass);
    unsigned long t0 = millis();

    while(WiFi.status() != WL_CONNECTED){
      if(millis() - t0 > 10000){
        Serial.println(WiFi.status());
        return false;
      }

      delay(100);
    }
    
    Serial.println("Verbinding geslaagd!");
    return true;
}

bool readButton(){
  unsigned long t0 = millis();
  // Debounce
  while(millis()-t0 < 50){
    if(digitalRead(buttonPin) == HIGH){
      return false;
    }
    delay(5);
  }
  return true;
}


ButtonState checkButton(){
  static bool previousState = false;
  bool buttonPressed;
  static unsigned long t0 = 0;

  buttonPressed = readButton();

  // Teller gaat in op het moment dat de knop wordt ingedrukt
  if (buttonPressed && !previousState) {
    t0 = millis();
  }

  // Checken of de button te lang wordt ingedrukt
  bool longHold = false;

  if (buttonPressed && (millis() - t0 >= 5000)) {
    longHold = true;
  }

  ButtonState buttonState;
  buttonState.newPress = !previousState && buttonPressed; // Het eerste drukmoment 
  buttonState.longHold = longHold; 

  previousState = buttonPressed; // Huidige toestand wordt vorige toestand
  
  return buttonState; 
}



void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("Setup gestart.");

  // Netwerkconfiguratie
  WiFi.mode(WIFI_STA);

  if (!WiFi.config(ip, gateway, subnet)) {
    Serial.println("Netwerkconfiguratie mislukt.");
  }

  while(!connectWifi()){
    Serial.println("Verbinding mislukt door timeout.");
  }

  // Drukknop
  pinMode(buttonPin, INPUT_PULLUP);

}

void loop() {
  checkWifi(); // Controleert de verbinding en gaat enkel door bij een geslaagde verbinding 

  ButtonState buttonState = checkButton();
  if(buttonState.newPress){
    Serial.println("Knop ingedrukt.");
  }

  if(buttonState.longHold){
    Serial.println("Hold.");
  }

}

// 1/9/2026: Cursor won't refresh outside of main screen | main screen over rides BadUSB screen, but not RC522 or its sub screen somehow?




// THIS IS FOR A ESP32
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <SPI.h>
#include <MFRC522.h>
#include <USB.h>
#include <USBHIDKeyboard.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define RST_PIN 47
#define SS_PIN 11
#define SCK_PIN 12
#define MOSI_PIN 13
#define MISO_PIN 14
MFRC522 mfrc522(SS_PIN, RST_PIN);
MFRC522::MIFARE_Key key;

///

const int SW_pin = 6;
const int X_pin = 4;
const int Y_pin = 5;

int OptionMenu = 0;
int CurrentScreen = 0;

///
USBHIDKeyboard Keyboard;



void setup() {
// ---- OLED setup
  Serial.begin(9600);
  Wire.begin(10, 9); 
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed gang"));
  }
// ---- Joystick setup
  pinMode (SW_pin, INPUT_PULLUP);
//---- RC522 setup
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, SS_PIN);
  mfrc522.PCD_Init();
//---- BadUSB setup
  USB.begin();
  Keyboard.begin();
//----
  delay(1000);
  main_screen();
}

void loop() {
  OptionMenu = constrain(OptionMenu, 0, 3);

  if (analogRead(X_pin) > 3000) {
    OptionMenu -= 1;
  }

  else if (analogRead(X_pin) < 1000) {
    OptionMenu += 1;
  }

  if (analogRead(Y_pin) > 2100) {
    CurrentScreen = 0;
  }

  if (CurrentScreen == 0) {
    main_screen();
  }
  if (CurrentScreen == 1) {
    RC522_main();
  }
  if (CurrentScreen == 2) {
    BadUSB_main();
  }


  if (OptionMenu == 1) {
    display.setCursor(80,25);
    display.print("*");
    Serial.print("Option 1 \n");
  }

  if (OptionMenu == 2) {
    display.setCursor(80,32);
    display.print("*");
    Serial.print("Option 2 \n");
  }

  if (OptionMenu == 3) {
    display.setCursor(80,40);
    display.print("*");
    Serial.print("Option 3 \n");
  }

  display.display();
  delay(150);
}


void main_screen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  display.setCursor(0,5);
  display.print("Menu Screen");

  display.setCursor(0,16);
  display.print("\n");
  display.print("RC522 \n");
  display.print("BadUSB \n");
  display.print("Option 3");
  
  display.display();

  if (digitalRead(SW_pin) == LOW){
    if (OptionMenu == 1){
      RC522_main();
    }
  }

  if (digitalRead(SW_pin) == LOW){
    if (OptionMenu == 2){
      BadUSB_main();
    }
  }
}

void RC522_main() {
  CurrentScreen = 1;
  OptionMenu = 1;
  display.clearDisplay();
  display.setCursor(0,3);
  display.print("RC522: Select option");
  display.setCursor(0,16);
  display.print("Read \n");
  display.print("Write \n");
  display.display();

  if (OptionMenu == 1 || digitalRead(SW_pin) == LOW) {
    RC522_read();
  } 
}

void RC522_read() {

  int Condition = 0;
  while (Condition < 10) {
    if (mfrc522.PICC_IsNewCardPresent() || mfrc522.PICC_ReadCardSerial()) {
      Condition = 11;
      RC522_found();
    }
    else {
      delay(500);
      Condition += 1;
    }
  }
}

void RC522_found() {
  display.clearDisplay();
  display.setCursor(30,32);
  display.print("Card found!");
  display.display();
}

void BadUSB_main() {
  CurrentScreen = 2;
  display.clearDisplay();
  display.setCursor(0,5);
  display.print("BadUSB: Select target");
  display.setCursor(0,25);
  display.print("Windows \n");
  display.print("MacOS \n");
  display.print("Linux \n");
  display.display();

  if (OptionMenu == 1 || digitalRead(SW_pin) == LOW) {
    BadUSB_windows();
  }

}

void BadUSB_windows () {
  CurrentScreen = 21;
  delay(1000);
  Keyboard.press(KEY_LEFT_GUI);
  Keyboard.press('r');
  Keyboard.releaseAll();
  delay(100);
  Keyboard.print("cmd");
  Keyboard.write(KEY_RETURN);
  delay(100);
  Keyboard.print("start https://www.youtube.com/watch?v=dQw4w9WgXcQ");
  delay(100);
  Keyboard.write(KEY_RETURN);
}


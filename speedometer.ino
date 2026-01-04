#include <TinyGPSPlus.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define SCREEN_ADDRESS  0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

#define RX 4
#define TX 2

TinyGPSPlus gps;

void setup() {
  Serial.begin(115200);
  Serial2.begin(9600, SERIAL_8N1, RX, TX); 

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("OLED gagal"));
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(3, 7);
  display.println("GPS ROPIUL");
  display.setTextSize(2);
  display.setCursor(30, 30);
  display.println("READY");
  display.display();

  for (int i = 0; i <= 105; i += 5) {
    display.fillRect(10, 50, i, 10, SSD1306_WHITE);
    display.display();
    delay(70);
  }

  display.display();
  delay(1000);
}
void loop() {
  while (Serial2.available()){
   gps.encode(Serial2.read());
  }
  display.clearDisplay();

  if (gps.location.isValid()) {
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("Kecepatan : ");

    display.setTextSize(2);
    display.setCursor(0, 13);
    display.print(gps.speed.kmph());
    display.print(" km/h");

    display.setTextSize(1);
    display.setCursor(0, 35);
    display.print("Sat: ");
    display.println(gps.satellites.value());

    display.setTextSize(1);
    display.setCursor(0, 45);
    display.print("Lat: ");
    display.println(gps.location.lat(), 6);

    display.setTextSize(1);
    display.setCursor(0, 55);
    display.print("Lng: ");
    display.println(gps.location.lng(), 6);
  } else {
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Mencari Sinyal...");
  }

  display.display();
  delay(200);
}


#include "Arduino.h"
#include "DFRobotDFPlayerMini.h"

// HardwareSerial2 untuk ESP32 (Pin 16 RX, Pin 17 TX)
HardwareSerial mySerial(2);
DFRobotDFPlayerMini myMP3Player;
const int pinBusy = 26;
const int pinSkip = 18;

void setup() {
  // Komunikasi ke Serial Monitor Laptop
  Serial.begin(115200);
  
  // Komunikasi ke DFPlayer (PASTIKAN huruf kecil: begin, bukan BEGIN)
  // Gunakan garis bawah (underscore) di SERIAL_8N1, bukan titik
  mySerial.begin(9600, SERIAL_8N1, 16, 17);

  Serial.println(F("Mencoba koneksi ke DFPlayer..."));

  // Inisialisasi DFPlayer
  if (!myMP3Player.begin(mySerial)) {
    Serial.println(F("Gagal Konek!"));
    Serial.println(F("1. Kabel nya kebalik teu?"));
    Serial.println(F("2. SD nya ada kgk?"));
    Serial.println(F("3. Power udah?"));
    while(true);
  }

  Serial.println(F("DFPlayer Online!"));
  
  myMP3Player.volume(20);  // Volume 0-30
  myMP3Player.play(1);     // Putar 0001.mp3

  delay(3000);

  pinMode(pinBusy, INPUT);
  pinMode(pinSkip, INPUT_PULLUP);
}

void loop() {
  // 1. CEK TOMBOL SKIP
  if (digitalRead(pinSkip) == LOW) { 
    Serial.println(F("Tombol ditekan! Skip lagu..."));
    myMP3Player.next();
    delay(1000); // Jeda biar gak keganti banyak lagu sekaligus (debounce)
  }

  // 2. CEK OTOMATIS LANJUT (BUSY PIN)
  if (digitalRead(pinBusy) == HIGH) {
    Serial.println(F("Lagu selesai, memutar selanjutnya..."));
    myMP3Player.next();
    delay(3000); // Jeda biar pin busy sempat berubah jadi LOW
  }
}
  

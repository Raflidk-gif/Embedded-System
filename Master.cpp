#include iostream;
#include <Wire.h>;

void setup() {
  Wire.begin(); // sebagai master
  Serial.begin(9600);

  Serial.println("=== MASTER I2C ===");
  Serial.println("Ketik:");
  Serial.println("1 = Sensor Suhu");
  Serial.println("2 = Sensor Ultrasonik");
}

void loop() {

  if (Serial.available()) {

    char pilihan = Serial.read();

    if (pilihan == '1' || pilihan == '2') {

      Wire.beginTransmission(8); // alamat slave = 8
      Wire.write(pilihan);
      Wire.endTransmission();

      Serial.print("Mengirim pilihan: ");
      Serial.println(pilihan);
    }
  }
}
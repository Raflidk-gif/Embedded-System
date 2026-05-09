#include <Wire.h>

// TMP36
int sensorTMP = A0;

// Ultrasonik
int trigPin = 9;
int echoPin = 10;

char dataMasuk;

void setup() {

  Wire.begin(8); // alamat slave = 8
  Wire.onReceive(receiveEvent);

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("=== SLAVE I2C ===");
}

void loop() {

}

// Fungsi menerima data dari master
void receiveEvent(int bytes) {

  while (Wire.available()) {

    dataMasuk = Wire.read();

    Serial.print("Pilihan diterima: ");
    Serial.println(dataMasuk);

    // ======================
    // PILIHAN SENSOR SUHU
    // ======================
    if (dataMasuk == '1') {

      int nilaiADC = analogRead(sensorTMP);

      float voltage = nilaiADC * (5.0 / 1023.0);

      float suhu = (voltage - 0.5) * 100;

      Serial.print("Suhu: ");
      Serial.print(suhu);
      Serial.println(" C");
    }

    // ======================
    // PILIHAN ULTRASONIK
    // ======================
    else if (dataMasuk == '2') {

      digitalWrite(trigPin, LOW);
      delayMicroseconds(2);

      digitalWrite(trigPin, HIGH);
      delayMicroseconds(10);

      digitalWrite(trigPin, LOW);

      long durasi = pulseIn(echoPin, HIGH);

      float jarak = durasi * 0.034 / 2;

      Serial.print("Jarak: ");
      Serial.print(jarak);
      Serial.println(" cm");
    }

    else {

      Serial.println("Pilihan tidak valid");
    }

    Serial.println("-------------------");
  }
}
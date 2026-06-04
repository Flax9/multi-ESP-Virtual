#include <Arduino.h>

const int pinSensor = 34; // Pin ADC terhubung ke Potensiometer

void setup() {
  // Mengaktifkan komunikasi Serial standar untuk debugging Wokwi
  Serial.begin(115200); 
  
  // Mengaktifkan Serial1 khusus untuk mengirim data ke Master melalui Pin D15
  // Format: Baudrate 9600, 8 bit data, No parity, 1 stop bit, RX pin (-1/tidak dipakai), TX pin 15
  Serial1.begin(9600, SERIAL_8N1, -1, 15); 
}

void loop() {
  // Membaca nilai ADC (0 - 4095)
  int nilaiAnalog = analogRead(pinSensor);
  
  // Mengubah rentang pembacaan potensiometer menjadi simulasi tegangan (misal: 200V - 250V)
  float tegangan = map(nilaiAnalog, 0, 4095, 200, 250);
  
  // Menambahkan sedikit noise acak desimal agar data terlihat lebih nyata (misal 220.5)
  tegangan += (random(-5, 5) / 10.0);

  // Mengirim data ke Master
  Serial1.println(tegangan);
  
  // Menampilkan di Serial Monitor lokal node (hanya untuk cek)
  Serial.println("Mengirim: " + String(tegangan) + " V");
  
  delay(1000); // Kirim data setiap 1 detik
}
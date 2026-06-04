#include <Arduino.h>
#include <HardwareSerial.h>
#include <SoftwareSerial.h> // Library baru untuk Node C

// Node A dan B pakai Hardware Serial, Node C pakai Software Serial
HardwareSerial SerialNodeA(1);
HardwareSerial SerialNodeB(2);
SoftwareSerial SerialNodeC; 

float vA = 0, vB = 0, vC = 0;
unsigned long waktuTerakhirA = 0, waktuTerakhirB = 0, waktuTerakhirC = 0;
const unsigned long batasTimeout = 3000; 

void setup() {
  // Inisialisasi komunikasi
  // Jalur Serial Monitor (UART0)

  Serial.begin(115200); 
  delay(1500); 
  Serial.println("=== Sistem FTS Master Aktif (Mode Debug) ===");

  // 3. Inisialisasi jalur node setelah Serial0 siap
  SerialNodeA.begin(9600, SERIAL_8N1, 32, -1); 
  SerialNodeB.begin(9600, SERIAL_8N1, 33, -1);
  SerialNodeC.begin(9600, SWSERIAL_8N1, 35, -1);
}

float hitungMedian(float a, float b, float c) {
  float arr[3] = {a, b, c};
  for (int i = 0; i < 2; i++) {
    for (int j = i + 1; j < 3; j++) {
      if (arr[i] > arr[j]) {
        float temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
      }
    }
  }
  return arr[1]; 
}

void loop() {
  unsigned long waktuSekarang = millis();

  if (SerialNodeA.available()) { 
    String dataA = SerialNodeA.readStringUntil('\n'); 
    if(dataA.length() > 0) { vA = dataA.toFloat(); waktuTerakhirA = waktuSekarang; } 
  }
  if (SerialNodeB.available()) { 
    String dataB = SerialNodeB.readStringUntil('\n'); 
    if(dataB.length() > 0) { vB = dataB.toFloat(); waktuTerakhirB = waktuSekarang; } 
  }
  if (SerialNodeC.available()) { 
    String dataC = SerialNodeC.readStringUntil('\n'); 
    if(dataC.length() > 0) { vC = dataC.toFloat(); waktuTerakhirC = waktuSekarang; } 
  }

  static unsigned long waktuEvaluasi = 0;
  if (waktuSekarang - waktuEvaluasi >= 1500) {
    waktuEvaluasi = waktuSekarang;

    bool aMati = (waktuSekarang - waktuTerakhirA > batasTimeout);
    bool bMati = (waktuSekarang - waktuTerakhirB > batasTimeout);
    bool cMati = (waktuSekarang - waktuTerakhirC > batasTimeout);

    int jumlahMati = aMati + bMati + cMati;
    float outputValid = 0;

    Serial.println("\n--- Eksekusi Software Voter ---");
    Serial.printf("Raw Data -> Node A: %.2f | Node B: %.2f | Node C: %.2f\n", vA, vB, vC);

    if (jumlahMati > 1) {
      Serial.println("[CRITICAL] >1 Node Terputus! SYSTEM FAILURE ALARM!");
      return; 
    } 
    else if (jumlahMati == 1) {
      Serial.println("[FAULT] 1 Node mati terdeteksi. Melakukan Isolasi...");
      if (aMati) { outputValid = (vB + vC) / 2.0; Serial.println("Node A Diisolasi. Rata-rata B & C."); }
      if (bMati) { outputValid = (vA + vC) / 2.0; Serial.println("Node B Diisolasi. Rata-rata A & C."); }
      if (cMati) { outputValid = (vA + vB) / 2.0; Serial.println("Node C Diisolasi. Rata-rata A & B."); }
    } 
    else {
      if (abs(vA - vB) > 10 || abs(vB - vC) > 10 || abs(vA - vC) > 10) {
        Serial.println("[FAULT] Transient Fault (Noise) Terdeteksi!");
        outputValid = hitungMedian(vA, vB, vC);
        Serial.println("[MASKING] Majority Voting (Median) Diterapkan.");
      } else {
        outputValid = (vA + vB + vC) / 3.0;
        Serial.println("[NORMAL] Data Stabil. Menghitung Rata-rata.");
      }
    }

    Serial.printf(">> OUTPUT VALID: %.2f V <<\n", outputValid);
  }
}
#include <Servo.h>

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 6;

Servo myServo;

long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  myServo.attach(servoPin);
  myServo.write(90); // posisi awal servo (tengah)
  Serial.begin(9600); 
}

int getDistance() {
  // Kirim pulsa trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Baca durasi echo
  duration = pulseIn(echoPin, HIGH);

  // Hitung jarak dalam cm
  int dist = duration * 0.034 / 2;
  return dist;
}

void loop() {
  distance = getDistance();

  Serial.print("Jarak: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance <= 5) {
    Serial.println("Objek terdeteksi! Servo berputar...");

    // Putar servo searah jarum jam (0 derajat) selama 3 detik
    myServo.write(0);   // searah jarum jam
    delay(1000);        // tahan selama 3 detik

    // Kembalikan ke posisi tengah
    myServo.write(90);
    delay(500);
  }

  delay(100);
}
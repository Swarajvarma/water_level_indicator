// Pin assignments
 const int ledRed = 10;
 // Red LED →D10
 const int ledYellow = 11; // Yellow LED → D11
 const int ledGreen = 12; // Green LED → D12
 const int buzzer = 5;
 const int pingPin = 7;
 void setup() {
 // Buzzer → D5
 // Ultrasonic SIG → D7
 pinMode(ledRed, OUTPUT);
 pinMode(ledYellow, OUTPUT);
 pinMode(ledGreen, OUTPUT);
 pinMode(buzzer, OUTPUT);
 Serial.begin(9600);
 }
void loop() {
 long duration, cm;
 // Triggering the sensor
 pinMode(pingPin, OUTPUT);
 digitalWrite(pingPin, LOW);
 delayMicroseconds(2);
 digitalWrite(pingPin, HIGH);
 delayMicroseconds(5);
 digitalWrite(pingPin, LOW);
 // Reading the echo
 pinMode(pingPin, INPUT);
 duration = pulseIn(pingPin, HIGH, 30000); // 30ms timeout
 if (duration == 0) {
 Serial.println("No Echo");
 cm=0;
 } else {
 cm=duration / 29 / 2;
 Serial.print("Water Level Distance: ");
 Serial.print(cm);
 Serial.println(" cm");
 }
 // Water level LED and buzzer logic
 if (cm > 20) { // Low water level (Red LED blinks, buzzer ON)
 digitalWrite(buzzer, HIGH);
 for (int i = 0; i < 3; i++) { // Blink 3 times
 digitalWrite(ledRed, HIGH);
 delay(250); // ON for 250ms
 digitalWrite(ledRed, LOW);
 delay(250); // OFF for 250ms
}
 digitalWrite(buzzer, LOW); // Turn buzzer OFF after blinking
 digitalWrite(ledYellow, LOW);
 digitalWrite(ledGreen, LOW);
 } else if (cm > 10) { // Medium water level (Yellow LED blinks)
 digitalWrite(buzzer, LOW);
 for (int i = 0; i < 3; i++) { // Blink 3 times
 digitalWrite(ledYellow, HIGH);
 delay(250);
 digitalWrite(ledYellow, LOW);
 delay(250);
 }
 digitalWrite(ledRed, LOW);
 digitalWrite(ledGreen, LOW);
 } else { // High water level (Green LED blinks)
 digitalWrite(buzzer, LOW);
 for (int i = 0; i < 3; i++) { // Blink 3 times
 digitalWrite(ledGreen, HIGH);
 delay(250);
 digitalWrite(ledGreen, LOW);
 delay(250);
 }
 digitalWrite(ledRed, LOW);
 digitalWrite(ledYellow, LOW);
 }
 delay(1000);
 }

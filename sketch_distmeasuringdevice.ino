#define TRIG_PIN 11   
#define ECHO_PIN 12   
#define NUM_READINGS 5

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("Ultrasonic Distance Sensor Test");
}

void loop() {
  long sum = 0;
  int valid_readings = 0;
  for(int i=0; i<=NUM_READINGS; i++){
  // Clear the trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(5);

  // Trigger the sensor
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read the echo time
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  

  if(duration != 0){
    float distanceCM = (duration*0.034)/2;
    sum += distanceCM;
    valid_readings++;
  }

  delay(10);
  }

  if(valid_readings == 0){
    Serial.println("No object found , too far or too close...");

  }else{
    float averageCM = sum/valid_readings;
    Serial.print("Distance=");
    Serial.print(averageCM);
    Serial.println(" cm");
  }

  delay(500);
}
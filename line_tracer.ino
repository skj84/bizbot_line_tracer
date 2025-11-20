//Line tracer - Type Arobot (motor in non reverse polarity)
//Robot follow line and stop at juntion (else continue)
//Owner: Bizbot Technology
//web: https://bveetamini.com
//version: 1.0 (latest version if any)
//special isntructions for user
//Turn on switch, put robot on black line for auto tuning
//robot will ROTATE it self in Place for tuning
//After tuning press start button to run

#include <Servo.h>

// Define sensor pins (from top view)
#define LEFT_PIN A0         // Near left
#define CENTER_PIN A1       // Center
#define RIGHT_PIN A2        // Near right

Servo myServo;

// Motor pins
const int rightMotorPWM = 5;
const int rightMotorIN1 = 2;
const int rightMotorIN2 = 3;
const int leftMotorPWM = 6;
const int leftMotorIN3 = 4;
const int leftMotorIN4 = 7;

int threshold = 250; //default threshold
int i=0; //clear counter junction

// Define buzzer pin
#define BUZZER_PIN 13


// Function to move motors
void forward() {
digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(rightMotorPWM, 130); // Slow speed for right motor (forward)

  digitalWrite(leftMotorIN3, HIGH);
  digitalWrite(leftMotorIN4, LOW);
  analogWrite(leftMotorPWM, 130); // Slow speed for left motor (reverse)
}

void left(){
digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(rightMotorPWM, 200); // Slow speed for right motor (forward)

  digitalWrite(leftMotorIN3, LOW);
  digitalWrite(leftMotorIN4, HIGH);
  analogWrite(leftMotorPWM, 0); // Slow speed for left motor (reverse)
}

void sharp_left(){
digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(rightMotorPWM, 250); // Slow speed for right motor (forward)

  digitalWrite(leftMotorIN3, LOW);
  digitalWrite(leftMotorIN4, HIGH);
  analogWrite(leftMotorPWM, 250); // Slow speed for left motor (reverse)
}

void sharp_left_tune(){
digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(rightMotorPWM, 150); // Slow speed for right motor (forward)

  digitalWrite(leftMotorIN3, LOW);
  digitalWrite(leftMotorIN4, HIGH);
  analogWrite(leftMotorPWM, 150); // Slow speed for left motor (reverse)
}

void right(){
digitalWrite(rightMotorIN1, LOW);
  digitalWrite(rightMotorIN2, HIGH);
  analogWrite(rightMotorPWM, 0); // Slow speed for right motor (reverse)

  digitalWrite(leftMotorIN3, HIGH);
  digitalWrite(leftMotorIN4, LOW);
  analogWrite(leftMotorPWM, 200); // Slow speed for left motor (forward)
}
void sharp_right(){
digitalWrite(rightMotorIN1, LOW);
  digitalWrite(rightMotorIN2, HIGH);
  analogWrite(rightMotorPWM, 250); // Slow speed for right motor (reverse)

  digitalWrite(leftMotorIN3, HIGH);
  digitalWrite(leftMotorIN4, LOW);
  analogWrite(leftMotorPWM, 250); // Slow speed for left motor (forward)
}

void sharp_right_tune(){
digitalWrite(rightMotorIN1, LOW);
  digitalWrite(rightMotorIN2, HIGH);
  analogWrite(rightMotorPWM, 150); // Slow speed for right motor (reverse)

  digitalWrite(leftMotorIN3, HIGH);
  digitalWrite(leftMotorIN4, LOW);
  analogWrite(leftMotorPWM, 150); // Slow speed for left motor (forward)
}

void stop(){
  analogWrite(rightMotorPWM, 0); // Stop right motor
  analogWrite(leftMotorPWM, 0);  // Stop left motor
}

void junction(){
  // do nothing tenmporary
  if(i=1){
    //do someting here
    i=0;//clear counter juntion
  }
}

// Function for chirping sound
void chirp() {
      // First chirp (rise and fall in pitch)
  for (int freq = 1000; freq <= 2000; freq += 50) {
    tone(BUZZER_PIN, freq, 50);  // Play rising tone
    delay(50);                  // Short delay between frequencies
  }
}

// Function for chirping sound
void beep_only() {
    tone(BUZZER_PIN, 1300, 200); // Chirp for 200ms at 1500Hz
}

// Auto-tune threshold function by rotating the robot left and right to record sensor values
void autoTuneThreshold() {
    int maxValLeft = 0, maxValCenter = 0, maxValRight = 0;

    // Rotate left and right two times to gather sensor values
    for (int i = 0; i < 1; i++) {
        // Move left for 0.5 seconds
        sharp_left_tune();
        delay(1500);

        // Read sensor values
        maxValLeft = max(maxValLeft, analogRead(LEFT_PIN));
        maxValCenter = max(maxValCenter, analogRead(CENTER_PIN));
        maxValRight = max(maxValRight, analogRead(RIGHT_PIN));

        // Move right for 0.5 seconds
        sharp_right_tune();
        delay(1500);

        // Read sensor values
        maxValLeft = max(maxValLeft, analogRead(LEFT_PIN));
        maxValCenter = max(maxValCenter, analogRead(CENTER_PIN));
        maxValRight = max(maxValRight, analogRead(RIGHT_PIN));
    }
    // Calculate the average of the maximum sensor values for threshold
    threshold = (maxValLeft + maxValCenter + maxValRight) / 1;
    threshold = threshold - 50;
    // Stop the motors after calibration
    stop();

    // Chirp twice to indicate calibration completion
    chirp();

    // Wait for 2 seconds before starting to follow the line
    delay(1000);

}

void setup() {
  myServo.attach(8); //servo attach to pin A7
  myServo.write(90); //open gripper by default start
  
  // Set motor and buzzer pins as outputs
  pinMode(rightMotorPWM, OUTPUT);
  pinMode(rightMotorIN1, OUTPUT);
  pinMode(rightMotorIN2, OUTPUT);
  pinMode(leftMotorPWM, OUTPUT);
  pinMode(leftMotorIN3, OUTPUT);
  pinMode(leftMotorIN4, OUTPUT);
  pinMode(A7,OUTPUT);
  pinMode(12, INPUT_PULLUP); //input start button internal pullup

  chirp(); //chirp the controller after servo done setup

    // Start serial for debugging (optional)
    Serial.begin(9600);

    // Perform sensor auto-tuning
    autoTuneThreshold();

/*
Robot start move once user press start button
*/
      while(1){
      int result=digitalRead(12);
        if (result==0){
          delay(1000);
          break;
        }
        else
          continue;
      }
}

void loop() {
    // Read sensor values
    int sensorValLeft = analogRead(LEFT_PIN);
    int sensorValCenter = analogRead(CENTER_PIN);
    int sensorValRight = analogRead(RIGHT_PIN);

/*//enable this debug line when you need to find the sensor treshold
Serial.println(sensorValLeft);
Serial.println(sensorValCenter);
Serial.println(sensorValRight);
delay(200);
*/
    // Line following logic based on sensor readings
   if ((sensorValCenter > threshold ) && (sensorValLeft < threshold ) && (sensorValRight < threshold)) {
        // Move straight if center sensor is on the black line
        forward();
    } 
   else if ((sensorValCenter < threshold ) && (sensorValLeft > threshold ) && (sensorValRight < threshold)) { //detect junction
        // Move straight if center sensor is on the black line
        sharp_left();
    } 
   else if ((sensorValCenter < threshold ) && (sensorValRight > threshold) && (sensorValLeft < threshold )) { //detect junction
        // Move straight if center sensor is on the black line
        sharp_right();
    } 
   else if ((sensorValCenter > threshold ) && (sensorValLeft > threshold ) && (sensorValRight < threshold)) { //detect junction
        // Move straight if center sensor is on the black line
        left();
       
    } 
   else if ((sensorValCenter > threshold ) && (sensorValRight > threshold) && (sensorValLeft < threshold )) { //detect junction
        // Move straight if center sensor is on the black line
        right();
       } 

   else if ((sensorValCenter > threshold ) && (sensorValLeft > threshold ) && (sensorValRight > threshold)) { //detect junction
        // Move straight if center sensor is on the black line
        forward();delay(10);beep_only();int i=i+1; junction();
    } 
    else {
        // If no sensor sees the line, forward
        forward();
    }

    // Small delay for stability
    //delay(10);
}

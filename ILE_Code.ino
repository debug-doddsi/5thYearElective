// Resources:
// https://create.arduino.cc/projecthub/abdularbi17/ultrasonic-sensor-hc-sr04-with-arduino-tutorial-327ff6
// https://create.arduino.cc/projecthub/muhammad-aqib/arduino-rgb-led-tutorial-fc003e


    // give names to the pins for use in the code, allows ease of identifiction and readability
#define echoPin 12                                            // attach pin Echo of HC-SR04 to arduino
#define trigPin 8                                             // attach pin Trig of HC-SR04 to arduino


    // defines variables for US code
unsigned long previousMillis = 0;                             // placeholder for time stamps
unsigned long currentMillis;                                  // placeholder for time stamps
float duration;                                               // variable for the duration of sound wave travel
float measured;                                               // variable for the distance measurement
const int upperlim = 15.00;                                   // upper limit of proximity
const int lowerlim = 7.00;                                    // lower limit of proximity (minus 5cm for length of bonnet, allowing a very small distance betweeen the car and surface)
bool TooClose;                                                // a bool which flips between true and false to indicate whether the car is / is not too close to a surface
int red_pin= 2;                                               // init red pin on RGD LED
int green_pin = 4;                                            // init green pin on RGD LED
int blue_pin = 7;                                             // init blue pin on RGD LED

    // defines variables for bluetooth potentiometer
int state = 0;

    // define variables for motors
const int EN2 = 10;
const int IN3 = 5;
const int IN4 = 6;


    // initialise the pins to be used on the arduino
void setup() {
  // US code
  pinMode(trigPin, OUTPUT);                                   // Sets the trigPin as an OUTPUT
  pinMode(echoPin, INPUT);                                    // Sets the echoPin as an INPUT
  pinMode(red_pin, OUTPUT);                                   // Sets RGB LED as OUTPUT
  pinMode(green_pin, OUTPUT);                                 // Sets RGB LED as OUTPUT
  pinMode(blue_pin, OUTPUT);                                  // Sets RGB LED as OUTPUT
  pinMode(IN3,OUTPUT);
  pinMode(IN4,OUTPUT);
  pinMode(EN2,OUTPUT);
  Serial.begin(9600);                                         // Serial Communication is starting with 9600 of baudrate speed, establishes serial communication between Arduino and another device
  //Serial.begin(9600);                                         // Default communication rate of the Bluetooth module

}


      // enter the main body of the code
void loop() {
  
      // Control Motor
  int z=map(state,0,255,0,180);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(EN2, z); // adjustable according to potentiometer value
    Serial.println(z);

      //Control Bluetooth
  if(Serial.available() > 0){                                 // Checks whether data is comming from the serial port
      state = Serial.read();                                  // Reads the data from the serial port
      Serial.println(state);                                  // Print to the serial monitor the value of the potentiometer
  }

  
      // Output and Collect US Wave
  digitalWrite(trigPin, LOW);                                 // Clears the trigPin condition

  currentMillis = millis();                                   // capture current time
  if (currentMillis - previousMillis >= 0.002) {              // delay for 2 microseconds
    digitalWrite(trigPin, HIGH);                              // Sets the trigPin HIGH (ACTIVE)
    previousMillis = currentMillis;}   
  currentMillis = millis(); 
  if (currentMillis - previousMillis >= 0.01) {               // delay for 10 microseconds
    digitalWrite(trigPin, LOW);                               // Reset to LOW (INACTIVE)
    previousMillis = currentMillis;}
  
      // Read echoPin, return the sound wave travel time in microseconds
  duration = pulseIn(echoPin, HIGH);
  measured = (duration * 0.034) / 2;                          // Speed of sound wave divided by 2 (distance there and back /2), 0.034 ~ speed of sound converted into centimeters per microsecond
  Serial.print("Distance: ");                                 // Displays the distance on the Serial Monitor
  Serial.print(measured);
  Serial.println(" cm");


      // SAFE DISTANCE FROM OBJECTS AND SURFACES
  if (upperlim < measured)                                    // exceeding upper limit
  { 
    RGB_colour(0, 255, 0);                                    // Set RGB LED to GREEN  
    digitalWrite(TooClose,false);                             // set the bool TRUE to reflect the status, this allows someone else to use this to activate another section of the system
    }

  
      // GETTING TOO CLOSE
  else if ((lowerlim < measured) && (measured <= upperlim))   // between the limits, approaching danger zone      
  { 
    RGB_colour(0, 0, 255);                                    // Set RGB LED to BLUE  (easier to distinguish from green, the yellow colour was too similar and not noticable)
    digitalWrite(TooClose,true);                              // set the bool TRUE to reflect the status, this allows someone else to use this to activate another section of the system
    }

  
      // TOO CLOSE- DANGER!!
  else if (lowerlim > measured)                               // below max limit!! danger!!
  { 
    RGB_colour(255, 0, 0);                                    // Set RGB LED to RED  
    digitalWrite(TooClose,true);                              // set the bool TRUE to reflect the status, this allows someone else to use this to activate another section of the systeM
    }

  
      // ERROR DUE TO BEING TOO CLOSE (3cm or less)
  else if (measured > 1000)                                   // if far greater than the feasible distance, there is an error due to being far too close to a surface
                                                              // however, due to bonnet length exceeding the min distance of 3cm, this should technically not happen
                                                              // initialise it anyway for debugging purposes incase a protruding obstacle occurs
  {
    RGB_colour(255, 255, 255);                                // Set RGB LED to white        
    digitalWrite(TooClose,true);
    }


  else 
  {
                                                              // do nothing, if outwith the parameters established above
    }
}


// Function to change led colour based on RGB input
void RGB_colour(int red_val, int green_val, int blue_val)
 {
  analogWrite(red_pin, red_val);                              // set the value of the red pin
  analogWrite(green_pin, green_val);                          // set the value of the green pin
  analogWrite(blue_pin, blue_val);                            // set the value of the blue pin
}

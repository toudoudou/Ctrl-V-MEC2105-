#include <PS2X_lib.h>  //for v1.6
#include <Servo.h> //library for servo

//servo
#include <Servo.h> 
// Declare the Servo pin 
int servoPin1 = 3; // articulation du milieu
int servoPin2 = 9; // pince left
int servoPin3 = 5; // pince droite
int servoPin4 = 6; // trappe
int servoPin5 = 7; // roue 1(continuous motor)
int servoPin6 = 2; // roue 2(continuous motor)
int servoPin7 = 8; // crochet


int art_angle = 0;


// Create a servo object 
Servo Servo1; 
Servo Servo2; 
Servo Servo3; 
Servo Servo4; 
Servo Servo5; 
Servo Servo6; 
Servo Servo7;



//manette
#define PS2_DAT        13    
#define PS2_CMD       12  
#define PS2_SEL        11  
#define PS2_CLK        10  


#define pressures   true
//#define pressures   false
#define rumble      true
//#define rumble      false

PS2X ps2x; // create PS2 Controller Class







// ---------------------------------------------------SETUP--------------------------------------------------------------------------------

void setup(){
  Servo1.attach(servoPin1); 
  Servo1.write(0); 
  Servo2.attach(servoPin2); 
  Servo2.write(71); 
  Servo3.attach(servoPin3); 
  Servo3.write(85); 
  Servo4.attach(servoPin4); 
  Servo4.write(0); 
  Servo5.attach(servoPin5); 
  Servo5.write(90); 
  Servo6.attach(servoPin6); 
  Servo6.write(90);
  Servo7.attach(servoPin7); 
  Servo7.write(0);  

  
  Serial.begin(9600);
  delay(300); 
   

}

// ---------------------------------------------------LOOP--------------------------------------------------------------------------------

void loop() {

  ps2x.read_gamepad(); 

// PAD CONTROLS --------------------------------------------------------------------------------------------------------------------------------
    if(ps2x.Button(PSB_PAD_UP)) {      //will be TRUE as long as button is pressed
      art_angle = art_angle + 5;
      Servo1.write(art_angle);
      Serial.print("Up held this hard: ");
      Serial.println(ps2x.Analog(PSAB_PAD_UP), DEC);
    }
    
    if(ps2x.Button(PSB_PAD_DOWN)){
      art_angle = art_angle - 5;
      Servo1.write(art_angle);
      Serial.print("DOWN held this hard: ");
      // Serial.println(ps2x.Analog(PSAB_PAD_DOWN), DEC);
    }
    if(ps2x.Button(PSB_PAD_RIGHT)){
      Servo5.write(10); 
      Servo6.write(170);
      Serial.print("Right held this hard: ");
 
      //Serial.println(ps2x.Analog(PSAB_PAD_RIGHT), DEC);
    }
    if(ps2x.ButtonReleased(PSB_PAD_RIGHT)) {
      Servo5.write(90); 
      Servo6.write(90);             //will be TRUE if button was JUST released
      Serial.println("right just released");     
    }
    if(ps2x.Button(PSB_PAD_LEFT)){
      Servo5.write(170);  
      Servo6.write(10); 
      Serial.print("LEFT held this hard: ");
      //Serial.println(ps2x.Analog(PSAB_PAD_LEFT), DEC);
    }
    if(ps2x.ButtonReleased(PSB_PAD_LEFT)) {
      Servo5.write(90);  
      Servo6.write(90);              //will be TRUE if button was JUST released
      Serial.println("Left just released");     
    }




 // CROSS SQUARE TRIANGLE CIRCLE --------------------------------------------------------------------------------------------------------------
    if(ps2x.Button(PSB_TRIANGLE)) {
      Servo4.write(0);
      Serial.println("Triangle pressed");
    }

    if(ps2x.ButtonPressed(PSB_CROSS)) {
      Servo4.write(80);             //will be TRUE if button was JUST pressed OR released
      Serial.println("X just changed");
    }
    if(ps2x.ButtonPressed(PSB_CIRCLE)) {
      Servo1.write(90);
      Servo4.write(0); 
      Servo5.write(90);  
      delay(3000);  
      Serial.println("RED BUTTON just changed");
    }


// L1 L2 L3 R1 R2 R3 ----------------------------------------------------------------------------------------------------------------------------
    if(ps2x.Button(PSB_L1)) { 
      Servo2.write(112);    
    }     
    if(ps2x.Button(PSB_R1)) { 
      Servo3.write(85); 
    }


    if (ps2x.NewButtonState()) {        //will be TRUE if any button changes state (on to off, or off to on)
      if(ps2x.Button(PSB_L3)){
        Servo7.write(0); 
        Serial.println("L3 pressed");
      }
      if(ps2x.Button(PSB_R3)) {
        Servo7.write(70);
        Serial.println("R3 pressed");
      }

      if(ps2x.Button(PSB_L2)){
        Servo2.write(71); 
        Serial.println("L2 pressed");
      }
      if(ps2x.Button(PSB_R2)){
        Servo3.write(50); 
        Serial.println("R2 pressed");
      }        
    }

  delay(50);  
}
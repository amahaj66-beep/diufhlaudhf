//define variables these based on construction
//try to do servo and IR reciever as PWM pins

static int ir = 6;     // set to arduino pin connected to Y pin on IRreciever

//servos
static int rservo = 0;   // yellow wire on right servo
static int lservo = 0;   // yellow wire on left servo

//motors
static int rw1 = 2;      //right wheel posotive
static int rw2 = 3;      //right wheel neg
static int lw1 = 4;      //left wheel posotive
static int lw2 = 5;      // left wheel neg
//these must be tested. to test press button 0 on IR remote which will call forward 
// if one of the wheels are turning backwards swap the positions of black and red 
// wires on the l293d configuration for that motor


// if open and close dont work find leftCLaw.write and rightClaw.write in the setup
//in void open and close method and change the angles inside the Claw.write() parenthesis

static int ftr = 7;      // front trig
static int fe = 8;       // front echo
static int ltr = 9;      // left trig
static int  le = 10;     // left echo
static int rtr = 11;     // right trig
static int re = 12;      // right echo
float fd;
float ld;
float rd;
// position tracking stuff


#include<Servo.h>
#include <IRremote.hpp>
Servo rightClaw;
Servo leftClaw;
#define IR_RECEIVE_PIN ir  
byte command;    



void setup() {
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);   
  pinMode(lservo,OUTPUT);                       //6right 5 left
  pinMode(rservo,OUTPUT);
  rightClaw.attach(rservo);
  leftClaw.attach(lservo);
  leftClaw.write(90);               // starts 90 ends 0
  rightClaw.write(90);              // starts 90 ends 180
 
  pinMode(rw1,OUTPUT);
  pinMode(rw2,OUTPUT);
  pinMode(lw1,OUTPUT);
  pinMode(lw2,OUTPUT);

  pinMode(fe,INPUT);
  pinMode(ftr,OUTPUT);
  pinMode(le,INPUT);
  pinMode(ltr,OUTPUT);
  pinMode(re,INPUT);
  pinMode(rtr,OUTPUT);

  //Serial.begin(9600);
  


  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  
}
void forward(){
    digitalWrite(rw1,1);
    digitalWrite(rw2,0);
    digitalWrite(lw1,0);
    digitalWrite(lw2,1);
    delay(50);
    digitalWrite(rw1,0);
    digitalWrite(rw2,0);
    digitalWrite(lw1,0);
    digitalWrite(lw2,0);
}

void back(){
    digitalWrite(rw1,1);
    digitalWrite(rw2,0);
    digitalWrite(lw1,0);
    digitalWrite(lw2,1);
    delay(50);
    digitalWrite(rw1,0);
    digitalWrite(rw2,0);
    digitalWrite(lw1,0);
    digitalWrite(lw2,0);
}

void left(){
  digitalWrite(rw1,1);
    digitalWrite(rw2,0);
    digitalWrite(lw1,1);
    digitalWrite(lw2,0);
      delay(50);
    digitalWrite(rw1,0);
    digitalWrite(rw2,0);
    digitalWrite(lw1,0);
    digitalWrite(lw2,0);

}

void right(){
  digitalWrite(rw1,0);
    digitalWrite(rw2,1);
    digitalWrite(lw1,0);
    digitalWrite(lw2,1);
      delay(50);
    digitalWrite(rw1,0);
    digitalWrite(rw2,0);
    digitalWrite(lw1,0);
    digitalWrite(lw2,0);
}

void open(){
  leftClaw.write(90);               
  rightClaw.write(90);
}
void close(){
   leftClaw.write(0);               
  rightClaw.write(180);
}

void position1(){                  // position1 is at very right of cabinet
  digitalWrite(ftr,HIGH);
  delayMicroseconds(10);
  digitalWrite(ftr,LOW);
  fd = 0.0068 * pulseIn(fe,HIGH);

  digitalWrite(ltr,HIGH);
  delayMicroseconds(10);
  digitalWrite(ltr,LOW);
  ld = 0.0068 * pulseIn(le,HIGH);

  digitalWrite(rtr,HIGH);
  delayMicroseconds(10);
  digitalWrite(rtr,LOW);
  rd = 0.0068 * pulseIn(re,HIGH);

  while(fd>1){
    forward();
    digitalWrite(ftr,HIGH);
    delayMicroseconds(10);
    digitalWrite(ftr,LOW);
    fd = 0.0068 * pulseIn(fe,HIGH);
  }
  right();
  while(fd>1){
    forward();
    digitalWrite(ftr,HIGH);
    delayMicroseconds(10);
    digitalWrite(ftr,LOW);
    fd = 0.0068 * pulseIn(fe,HIGH);
  }
  right();
  open();
  for(int i=0; i<4; i++){
    forward();
  }
  close();
  for(int i=0; i<4; i++){
    back();
  }
  right();
  while(fd>1){
    forward();
    digitalWrite(ftr,HIGH);
    delayMicroseconds(10);
    digitalWrite(ftr,LOW);
    fd = 0.0068 * pulseIn(fe,HIGH);
  }
  left();
  for(int i=0; i<4; i++){
    forward();
  }
}


void loop() {
  if (IrReceiver.decode()) {

    command = IrReceiver.decodedIRData.command ;
    if(command = 22){
      forward();
    }
    if(command == 12){     // item in position 1
      delay(12000);   // time for elevator to go up or down
      position1();
    }
    

    IrReceiver.resume();
  }
}
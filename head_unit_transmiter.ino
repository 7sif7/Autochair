
#include <Wire.h>
#include <Servo.h>
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>



RF24 radio(8,9);

const byte address[6]="00001";





int16_t Acc_rawX, Acc_rawY, Acc_rawZ;
 

float Acceleration_angle[2];



float elapsedTime, time, timePrev;
int i;
float rad_to_deg = 180/3.141592654;


                         


void setup() {
  Serial.begin(9600);
  Wire.begin();
  Wire.beginTransmission(0x68);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);
  
 

  time = millis();

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();



   
}

void loop() 
{

   
    
/////////////////////////////I M U/////////////////////////////////////
    timePrev = time;  
    time = millis();  
    elapsedTime = (time - timePrev) / 1000;

  
    Serial.print(-45);
    Serial.print(" ");
    Serial.print(45);
    Serial.print(" ");
    Serial.println(Acceleration_angle[1]);
    Serial.println(Acceleration_angle[0]);
   
  
  
    
     Wire.beginTransmission(0x68);
     Wire.write(0x3B);
     Wire.endTransmission(false);
     Wire.requestFrom(0x68,6,true); 
   
   
    
     Acc_rawX=Wire.read()<<8|Wire.read();
     Acc_rawY=Wire.read()<<8|Wire.read();
     Acc_rawZ=Wire.read()<<8|Wire.read();

 
    
     /*---X---*/
     Acceleration_angle[0] = atan((Acc_rawY/16384.0)/sqrt(pow((Acc_rawX/16384.0),2) + pow((Acc_rawZ/16384.0),2)))*rad_to_deg;
     /*---Y---*/
     Acceleration_angle[1] = atan(-1*(Acc_rawX/16384.0)/sqrt(pow((Acc_rawY/16384.0),2) + pow((Acc_rawZ/16384.0),2)))*rad_to_deg;


  
     radio.write(Acceleration_angle, sizeof(Acceleration_angle));



  



}

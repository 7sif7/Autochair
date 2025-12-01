
#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(8,9);

const byte address[6]="00001";

float Acceleration_angle[2];
float a,b;

const int In1=2;
const int In2=3;
const int In3=4;
const int In4=5;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);
  radio.startListening();

  pinMode(In1, OUTPUT);
  pinMode(In2, OUTPUT);
  pinMode(In3, OUTPUT);
  pinMode(In4, OUTPUT);

  

}

void loop() {
  if(radio.available())
    {
      
      radio.read(Acceleration_angle, sizeof(Acceleration_angle));

      if(Acceleration_angle[1]>20){
          digitalWrite(In2,LOW);
          digitalWrite(In1,HIGH);
          digitalWrite(In4,LOW);
          digitalWrite(In3,HIGH);
      }
      if(Acceleration_angle[1]<-20){
          digitalWrite(In1,LOW);
          digitalWrite(In2,HIGH);
          digitalWrite(In3,LOW);
          digitalWrite(In4,HIGH); 
      }
      if(Acceleration_angle[0]>20){
        digitalWrite(In2,LOW);
        digitalWrite(In1,HIGH);
        digitalWrite(In3,LOW);
        digitalWrite(In4,HIGH);
        
      }
      if(Acceleration_angle[0]<-20){
        digitalWrite(In1,LOW);
        digitalWrite(In2,HIGH);
        digitalWrite(In4,LOW);
        digitalWrite(In3,HIGH);
        
      }

      

      if(Acceleration_angle[1]>-20 && Acceleration_angle[1]<20 && Acceleration_angle[0]>-20 && Acceleration_angle[0]<20 ){
         digitalWrite(In2,LOW);
         digitalWrite(In1,LOW);
         digitalWrite(In4,LOW);
         digitalWrite(In3,LOW);
      }
      
      
    }
    a=Acceleration_angle[0];
    b=Acceleration_angle[1];
    Serial.print(-45);  // To freeze the lower limit
    Serial.print(" ");
    Serial.print(45);  // To freeze the upper limit
    Serial.print(" ");
    Serial.println(b);
    Serial.println(a);
    
    
 }

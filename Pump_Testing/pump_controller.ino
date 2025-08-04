#define EN 10
#define DIR 9 
#define PUL 8
#define button_in 4
#define ledPin 13

int buttonState = HIGH;
int direction = HIGH;
unsigned long startTime = 0;
const long duration = 10000; // 10 seconds in milliseconds
unsigned long currentTime = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(EN, OUTPUT);
  pinMode(DIR,OUTPUT);
  pinMode(PUL,OUTPUT);
  pinMode(button_in, INPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(EN,LOW);
  delayMicroseconds(300);
  digitalWrite(EN,HIGH);
  delayMicroseconds(300);
  digitalWrite(DIR, LOW);
  delayMicroseconds(1);
  digitalWrite(DIR, HIGH);
  delayMicroseconds(1);
  
startTime = millis();   

}
void switch_direction()
{

  
  if (direction == HIGH) {
    //direction is high
    digitalWrite(DIR,HIGH);
    direction = LOW;
    digitalWrite(ledPin, LOW);
  }else{
    // direction is low
    direction = HIGH;
    digitalWrite(DIR,LOW);
    digitalWrite(ledPin, HIGH);
  }
}
void loop() {
  // put your main code here, to run repeatedly:

  buttonState = digitalRead(button_in);
  currentTime = millis();
  if (currentTime - startTime >= 70000){
    switch_direction();
    startTime = millis();
  }
  if (buttonState == HIGH) {
    delay(500);
    switch_direction();
  } 


  digitalWrite(PUL,HIGH);
  delayMicroseconds(3);
  digitalWrite(PUL, LOW);
  delayMicroseconds(3);


}
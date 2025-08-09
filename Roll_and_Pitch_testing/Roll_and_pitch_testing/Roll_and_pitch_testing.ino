#define PITCH_STILL 0
#define LEFT 1
#define RIGHT 2

#define ROLL_STILL 0
#define AWAY 1
#define TOWARDS 2

#define PITCH_EN 12
#define PITCH_PWM 5
#define ROLL_PWM 6
#define PITCH_DIR 13
#define ROLL_DIR 7

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(PITCH_EN, OUTPUT);
  pinMode(PITCH_PWM, OUTPUT);
  pinMode(PITCH_DIR, OUTPUT);

  pinMode(ROLL_PWM, OUTPUT);
  pinMode(ROLL_DIR, OUTPUT);

  digitalWrite(PITCH_EN, HIGH);

  
}

int roll_analog_v = 0;
int pitch_analog_h = 0;

int roll_pwm = 0;
int pitch_pwm = 0;
int roll_direction = ROLL_STILL;
int pitch_direction = PITCH_STILL;

void loop() {
  // put your main code here, to run repeatedly:
  roll_analog_v = analogRead(A0);
  pitch_analog_h = analogRead(A1);



  

  if(roll_analog_v < 600 && roll_analog_v > 400){
    roll_direction = ROLL_STILL;
    roll_pwm = 0;
  }else if (roll_analog_v >= 600) {
    roll_direction = AWAY;
    roll_pwm = int(((roll_analog_v - 473)/550.0)*255);
  }else{
    roll_direction = TOWARDS;
    roll_pwm = int((1-((roll_analog_v)/510.0))*255);

  }



  if(pitch_analog_h < 600 && pitch_analog_h > 400){
  pitch_direction = PITCH_STILL;
  pitch_pwm = 0;
  }else if (pitch_analog_h >= 600) {
    pitch_direction = RIGHT;
    //pitch_pwm = int(((pitch_analog_h - 473)/550.0)*255);
    pitch_pwm = 150;
  }else{
    pitch_direction = LEFT;
    //pitch_pwm = int((1-((pitch_analog_h)/510.0))*255);
    pitch_pwm = 150;

  }
  Serial.print("roll v:"+ String(roll_analog_v) + "   roll pwm: " + String(roll_pwm) +"   pitch h:" +   
  String(pitch_analog_h) + "   pitch pwm:"+ String(pitch_pwm));
  if(pitch_direction == PITCH_STILL)
  {
    Serial.print("  STILL   ");
    digitalWrite(PITCH_EN, LOW);
    pitch_pwm = 0;
  }else if(pitch_direction == RIGHT)
  {
    Serial.print("   RIGHT   ");
    digitalWrite(PITCH_EN, HIGH);
    delay(300);
    digitalWrite(PITCH_DIR, HIGH);
    delay(1);
    analogWrite(PITCH_PWM,pitch_pwm);
  }else{
    Serial.print("   LEFT    ");
    
    digitalWrite(PITCH_EN, HIGH);
    delay(300);
    digitalWrite(PITCH_DIR, LOW);
    delay(1);
    analogWrite(PITCH_PWM,pitch_pwm);
  }
  




  if(roll_direction == ROLL_STILL)
  {
    Serial.print("STILL   ");
    roll_pwm = 0;
  }else if(roll_direction == TOWARDS)
  {
    Serial.print("TOWARDS   ");
    digitalWrite(ROLL_DIR, HIGH);
    analogWrite(ROLL_PWM,roll_pwm);
  }else{
    Serial.print("AWAY    ");
    digitalWrite(ROLL_DIR, LOW);
    analogWrite(ROLL_PWM,roll_pwm);
  }

  Serial.println();

  delay(100);

}

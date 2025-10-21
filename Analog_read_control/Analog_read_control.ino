#include <EEPROM.h>
const int pot_in = A0;
const int key_out = 7;
const int cal_sw = 6;
const int audio_out = 5;
int address = 0; // Address in EEPROM
// const int ledPin = 13;

unsigned long previousMillis = 0; //reference for timer
int ledState = LOW;
bool isStart = 0; //flag for checking if engine is start or not
int isCalibrate = 0; //flag for calibrate
const double min_val = 0; //min sensor read while in mid air (value change depent on sensor)
double max_val = 0; //max sensor calibrate value
int calibrateMode = 0;

void calibratesensor(){
  if(calibrateMode){
    Serial.print("Calibrating");
    // blinking(true); //blinking on calibrate state
    int cal_counter = 0;
    double max_read = 0;
    double current_read = 0;
    for (cal_counter;cal_counter<=5;cal_counter++){ // take 5 sample data point for calibrate
      Serial.print(".");
      current_read = analogRead(pot_in);
      delay(500); //take sample every 500ms
      if(max_read<current_read){ //find maximun sensor reading
        max_read = current_read;
        cal_counter = 0;
      }else if(max_read > (current_read+(current_read*0.1))){ //check if maximum is a spike reading
        max_read = current_read;
        cal_counter = 0;
      }else if(max_read > (current_read+(current_read*0.05)) || max_read < (current_read-(current_read*0.05))){ //check if read value pass 5% hysteresis
        max_read = current_read;
        cal_counter = 0;
      }
      Serial.print("Current read is: ");
      Serial.println(current_read);

      ledState = !ledState;  //Toggle the LED state
      digitalWrite(LED_BUILTIN, ledState);
      
    }
    Serial.println("Calibrate Done");
    isCalibrate = 1;
    max_val = max_read;
    byte* ptr = (byte*)&max_val; // Store value in EEPROM
    for (int i = 0; i < sizeof(double); i++) {
      EEPROM.write(address + i, *ptr++);
    }
    Serial.println("Max Calibration is: ");
    Serial.println(max_val);
  }
  
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(key_out, OUTPUT);
  pinMode(audio_out, OUTPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(pot_in, INPUT);
  pinMode(cal_sw, INPUT_PULLUP);
  byte* ptr = (byte*)&max_val;
  for (int i = 0; i < sizeof(double); i++) { // reaad store value in EEPROM
    *ptr++ = EEPROM.read(address + i);
  }
  Serial.print("EEPROM value is: ");
  Serial.println(max_val);
  calibrateMode = digitalRead(cal_sw); //check if calibrate mode switch is on 
  if(calibrateMode) calibratesensor();
  digitalWrite(LED_BUILTIN, HIGH);
  digitalWrite(audio_out, HIGH);//paly welcome sound
  delay(50);
  digitalWrite(audio_out, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  float value = analogRead(pot_in);
  int percentage = map(value, 0, max_val, 0, 100);
  Serial.print("fuel is now: ");
  Serial.print(percentage);
  Serial.println("%");
  if(percentage<=25){
    Serial.println("Playing alarm messege");
    digitalWrite(audio_out, HIGH);
    digitalWrite(key_out, HIGH);
  }else if (percentage>=30) {
    digitalWrite(key_out, LOW);
    digitalWrite(audio_out, LOW);
  }
  delay(5000);
}

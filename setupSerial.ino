
void setupSerial(){
  int time_now = millis();
  Serial.begin(115200);
  while (!Serial && (millis() < (time_now + 3000) ) ) {
    // wait for serial port to connect. Needed for native USB port only
  } 
  if(Serial){
      Serial.println("Serial running setup");
  }
 
  Serial.println("Make sure to turn on the device.");
}


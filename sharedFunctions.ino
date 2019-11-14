

void setupTimers_0_1_4_and_direction_pins(){
 // pinMode(LED_PIN,OUTPUT); //this configures the LED pin, you can remove this it's just example code
	pinMode(4, OUTPUT);    // sets the digital pin 6 as output for pan direction
	pinMode(6, OUTPUT);    // sets the digital pin 6 as output for titl direction
	digitalWrite(4, HIGH);
	digitalWrite(6, HIGH);

	configureGenericCLK4();
  //tc0Configure(timer1Rate); //configure the timer to run at <sampleRate>Hertz
	//tc0StartCounter(); //starts the timer
	Serial.println("Timer TCC4 started ");
	
  tc4Configure(timer4Rate); //configure the timer to run at <sampleRate>Hertz
  tcc0Configure(timer1Rate); //configure the timer to run at <sampleRate>Hertz
	
  tc1Configure(timer1Rate); //configure the timer to run at <sampleRate>Hertz
	
	tcc0StartCounter(); //starts the timer
	tc1StartCounter(); //starts the timer
	tc4StartCounter(); //starts the timer
	Serial.println("Timer TCC1 started and end of setup");
}

void	cycleTgtSpeedDirection(int *speed, int *step){
	if(*speed >= 1000){
		*step = -100;
	}else if(*speed <= -1000){
			*step = 100;
	}
	*speed = *speed + *step;
}

void printSpeedInfo(){
	//	
//		if( runT){
//		//	tc0StartCounter();
//				TCC0->CTRLBSET.bit.CMD =0x1;  //restart counter from where it stopped
//			runT =false;
//		}else{
//			TCC0->CTRLBSET.bit.CMD = 0x2;  // stop counter and retain value
//		//	tc0StopCounter();
//			runT =true;
//		}
	Serial.println();
	Serial.print("x Tgt= ");
	Serial.print(xTgtSPS);
	Serial.print(", curr= ");
	Serial.print(xCurrSPS);
	Serial.print(", tgtDir= ");
	Serial.println(xTgtSPS >=0);
	
	Serial.print("y Tgt= ");
	Serial.print(yTgtSPS);
	Serial.print(", curr= ");
	Serial.print(yCurrSPS);
	Serial.print(", tgtDir= ");
	Serial.println(yTgtSPS >=0);
	Serial.println();
	
}



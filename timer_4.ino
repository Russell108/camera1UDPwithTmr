
void tc4Configure(unsigned int sampleRate){


// 	 TC4->COUNT16.CTRLA.reg = TC_CTRLA_SWRST;
// 	 while (GCLK->STATUS.bit.SYNCBUSY);              // Wait for synchronization
// 	 while (TC5->COUNT16.CTRLA.bit.SWRST);
	
//  // Set Timer counter Mode to 16 bits
  TC4->COUNT16.CTRLA.reg |= TC_CTRLA_MODE_COUNT16;
//  // Set TC4 mode as match frequency
  TC4->COUNT16.CTRLA.reg |= TC_CTRLA_WAVEGEN_MFRQ;
//  //set prescaler and enable TC4
	//	tcSetPreScaleRegister( prescaler);
  TC4->COUNT16.CTRLA.reg |= TC_CTRLA_PRESCALER_DIV4 | TC_CTRLA_ENABLE;
//  //set TC4 timer counter based off of the system clock and the user defined sample rate or waveform
  TC4->COUNT16.CC[0].reg = (uint16_t) (SystemCoreClock /(4 * sampleRate - 1));
  while (tc4IsSyncing());
//  // prescaler DIV1 (=no prescaler div)
//
//	
//	
	// Configure interrupt request
	NVIC_DisableIRQ(TC4_IRQn);
	NVIC_ClearPendingIRQ(TC4_IRQn);
	NVIC_SetPriority(TC4_IRQn, 0);
	NVIC_EnableIRQ(TC4_IRQn);
	
//	
//	// Enable the TC5 interrupt request
	TC4->COUNT16.INTENSET.bit.MC0 = 1;
	while (tc4IsSyncing());              // Wait for synchronization
//	
//  
}

void tc4SetPreScaleRegister(int prescaler){
	uint32_t prescalerConfigBits;
  switch(prescaler)
  {
		case 1: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV1; break;
		
    case 2: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV2; break;
    
    case 4: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV4; break;
    
    case 8: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV8; break;
    
    case 16: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV16; break;
    
    case 64: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV64; break;
      
    case 256: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV256; break;
    
    case 1024: prescalerConfigBits = TC_CTRLA_PRESCALER_DIV1024; break;
    
    default: break;
  }
	TC4->COUNT16.CTRLA.reg |= prescalerConfigBits | TC_CTRLA_ENABLE;
}

bool tc4IsSyncing(){
  return TC4->COUNT16.STATUS.reg & TC_STATUS_SYNCBUSY;
}



//This function enables TC5 and waits for it to be ready
void tc4StartCounter(){
  TC4->COUNT16.CTRLA.reg |= TC_CTRLA_ENABLE; //set the CTRLA register
  while (tc4IsSyncing()); //wait until snyc'd
}


void TC4_Handler (void) {
  //YOUR CODE HERE 
 	//t4cnt++;
	setSpdAndDir(&xCurrSPS, &xCurDir, xTgtSPS , &REG_TCC0_CCB1, 4);
	setSpdAndDir(&yCurrSPS, &yCurDir, yTgtSPS , &REG_TCC1_CCB0, 6);
	unsigned	long spsPan = constrain(xCurrSPS,1,1000 );
	unsigned	long spsTilt = constrain(yCurrSPS,1,1000 );
	timer0Rate = (3200 * spsPan /1000);//	(25600 * spsTilt )/1000 1 rotqtion per sec at 128 microsteps where max spsTilt =1000
	timer1Rate = (3200 * spsTilt/1000 );//	(25600 * spsTilt )/1000 1 rotqtion per sec at 128 microsteps where max spsTilt =1000
	unsigned int periodPan=  (SystemCoreClock /(4  * timer0Rate - 1));
	unsigned int periodTilt=  (SystemCoreClock /(4  * timer1Rate - 1));
	
	REG_TCC0_PERB =periodPan; 
	REG_TCC1_PERB =periodTilt; 
			

 
  // END OF YOUR CODE
  TC4->COUNT16.INTFLAG.bit.MC0 = 1; //reset interrupt flag
}


void setSpdAndDir(volatile unsigned int*	currSpd, volatile boolean *currDir,
									const int tgtSpd, volatile unsigned long * timerCCR, const int pin){
	
	if((*currSpd ==0)){
		flag=123;
		calNewDirSpd(currSpd, currDir, tgtSpd, timerCCR, pin);
		
	}else{
		
		calNewSpd(currSpd, currDir, tgtSpd, timerCCR);
	}
}

void calNewDirSpd(volatile unsigned int*	currSpd, volatile boolean *currDir,
	 								const int tgtSpd, volatile unsigned long * timerCCR, const int pin){
	
	if(tgtSpd > 0){
		*timerCCR = 20;
		*currDir = true;
		digitalWrite(pin, HIGH);
		 ++*currSpd ;
	}else if(tgtSpd < 0){
		*timerCCR = 20;
		*currDir = false;
		digitalWrite(pin, LOW);
		++*currSpd ;
	}else{
		*timerCCR = 0;
	}
	
}


void calNewSpd(volatile unsigned int*	currSpd, volatile boolean *currDir,
	 								const int tgtSpd, volatile unsigned long * timerCCR){
 
  bool tgtDir = (tgtSpd >0)	? true : false;		
	if(tgtDir == *currDir){
		unsigned int abstgtSpd= abs(tgtSpd);
		if( abstgtSpd > *currSpd){
			++*currSpd;
		}else if ( abstgtSpd < *currSpd){
			--*currSpd;
		}
	}else if(tgtDir != *currDir){
		--*currSpd;
	}
	tgtflag=tgtSpd;
	flag=*currSpd;
//	unsigned int abstgtSpd= abs(tgtSpd);
//	// flag = (*currDir == tgtDir)	? 11 : 22	;	
//	tgtflag= *currSpd;
//	 flag= *currSpd;				
//   if( abstgtSpd > *currSpd){
//		 flag= tgtSpd;
// 		++*currSpd;
//   }else if(*currSpd >0){
//		// flag= 5432;
//   	--*currSpd;
//	 
//   }
 	if (currSpd ==0){
 		*timerCCR = 0;
 	}
	
}
//void setPanSpdAndDir(){
//	if (xCurrSPS == 0){
//		//	REG_TCC0_CCB1 =0;
//		if (xTgtSPS != 0){
//			setPanDir();
//		}
//	}else{
//		//	REG_TCC0_CCB1 =40;
//	}
//	CalNewCurrSpeed( xTgtSPS, &xCurrSPS,&xCurDir);
//	
//};

//void setTiltSpdAndDir(){
//	
//	if (yCurrSPS == 0){
//		if (yTgtSPS == 0){
//			REG_TCC1_CCB0 =0;
//		}else{
//			//set direction
//			setTiltDir();
//			REG_TCC1_CCB0 =40;
//		
//		}
//	}//else{
//		
////	}
//		CalNewCurrSpeed( yTgtSPS, &yCurrSPS,&yCurDir);
//	
//};
//
//void setPanDir( ){
//	if (xTgtSPS >0){
//		xCurDir=true;
//		digitalWrite(4, HIGH);
//	}else{
//		xCurDir=false;
//		digitalWrite(4, LOW);
//	}
//}
//
//void setTiltDir(){
//	if (xTgtSPS >0){
//		digitalWrite(6, LOW);
//	}else{
//		digitalWrite(6, HIGH);
//	}
//}

void CalNewCurrSpeed(const int tgtSpd, volatile unsigned long*	currS,bool volatile * dir){
	
		 bool tgtDir = (tgtSpd > 0) ? true : false ;
		 long absTgtSpd = abs(tgtSpd);
		 if((*currS ==0) and (tgtSpd==0)){
	 	
		 }else if((*currS ==0) and (tgtSpd !=0)){
		 	 ++*currS;
		 }else if(*currS < absTgtSpd){
		 	 if(tgtDir == *dir){
		 	 	++*currS;
		 	 }else{
		 	 	--*currS;
		 	 }
		 }else if(*currS > absTgtSpd){
		 	 if(tgtDir == *dir){
		 	 	--*currS;
		 	 }else{
		 	 	++*currS;
		 	 }
		 }
	 
	//	if(absTgtSpd > *currS){
	//		++*currS;
	//	}else if(absTgtSpd < *currS){
	//		--*currS;
	//	}
	}

void calSpeedOppDir(const int tgtSpd, volatile  long* 	currS){
	 long absTgtSpd;
  absTgtSpd= abs(tgtSpd);
	if(absTgtSpd > *currS){
		--*currS;
	}else if(absTgtSpd < *currS){
		++*currS;
	}
}
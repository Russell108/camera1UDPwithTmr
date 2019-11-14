


// alt function E 
// Digital 7 PA6  => TCC1/WO[0]   // set this pin to alternate function
// Digital 4 PA7  => TCC1/WO[1]
// PA 11 =>
void tc1Configure(int sampleRate){
  const uint8_t CHANNELS = 2;
  const uint8_t pwmPins[] = {  7};   //PA6, PA7  7,4 samd pins 11,12
  for (uint8_t i = 0; i < CHANNELS; i++)
  {
     PORT->Group[g_APinDescription[pwmPins[i]].ulPort].PINCFG[g_APinDescription[pwmPins[i]].ulPin].bit.PMUXEN = 1;
  }
  // Connect the TCC0 timer to the port outputs - port pins are paired odd PMUO and even PMUXE
  // F & E specify the timers: TCC0, TCC1 and TCC2
  PORT->Group[g_APinDescription[7].ulPort].PMUX[g_APinDescription[7].ulPin >> 1].reg = PORT_PMUX_PMUXO_E | PORT_PMUX_PMUXE_E;
//  //PORT->Group[g_APinDescription[6].ulPort].PMUX[g_APinDescription[6].ulPin >> 1].reg = PORT_PMUX_PMUXO_F | PORT_PMUX_PMUXE_F;

  // Dual slope PWM operation: timers countinuously count up to PER register value then down 0
 // REG_TCC1_WAVE |= TCC_WAVE_WAVEGEN_NFRQ;    // Setup dual slope PWM on TCC1
	 REG_TCC1_WAVE |=  TCC_WAVE_WAVEGEN_NPWM;
 // REG_TCC1_WAVE |= TCC_WAVE_POL(0xF) |         // Reverse the output polarity on all TCC1 outputs
 //                    TCC_WAVE_WAVEGEN_DSBOTTOM;    // Setup dual slope PWM on TCC1
  while (TCC1->SYNCBUSY.bit.WAVE);               // Wait for synchronization

  // Each timer counts up to a maximum or TOP value set by the PER register,
  // this determines the frequency of the PWM operation:
  // 20000 = 50Hz, 10000 = 100Hz, 2500  = 400Hz
	int ctrTop=  (SystemCoreClock /(4  * sampleRate - 1));
	Serial.print("ctrTop = ");
	Serial.println(ctrTop );
  REG_TCC1_PER = ctrTop;      // Set the frequency of the PWM on TCC1 to 50Hz
  while(TCC1->SYNCBUSY.bit.PER);

  // The CCBx register value corresponds to the pulsewidth in microseconds (us)
  REG_TCC1_CCB0 = 40;       // TCC1 CCB0 - center the servo on D2
  while(TCC1->SYNCBUSY.bit.CCB0);
//  REG_TCC1_CCB1 = 40;       // TCC1 CCB1 - center the servo on D5
  while(TCC1->SYNCBUSY.bit.CCB1);


  // Divide the 16MHz signal by 8 giving 2MHz (0.5us) TCC1 timer tick and enable the outputs
  REG_TCC1_CTRLA |= TCC_CTRLA_PRESCALER_DIV4 |    // Divide GCLK4 by 8
                    TCC_CTRLA_ENABLE;             // Enable the TCC1 output
  while (TCC1->SYNCBUSY.bit.ENABLE);              // Wait for synchronization
	
	// Configure interrupt request
 	NVIC_DisableIRQ(TCC1_IRQn);
// Interrupts 
  TCC1->INTENSET.reg = 0;                 // disable all interrupts
  TCC1->INTENSET.reg |= TCC_INTENSET_OVF; // enable overfollow
 	//NVIC_ClearPendingIRQ(TCC0_IRQn);
 	//NVIC_SetPriority(TCC0_IRQn, 0);
 	NVIC_EnableIRQ(TCC1_IRQn);

	
//	
//	// Enable the TC5 interrupt request
	TCC1->CTRLA.reg |= TCC_CTRLA_ENABLE ;
  while (TCC0->SYNCBUSY.bit.ENABLE);              // Wait for synchronization
//	
	
}


bool tc1IsSyncing(){
  return (TCC1->SYNCBUSY.bit.ENABLE == 1);
}



//This function enables TC5 and waits for it to be ready
void tc1StartCounter(){
  TCC1->CTRLA.reg |= TCC_CTRLA_ENABLE;//set the CTRLA register
  while (tc1IsSyncing()); //wait until snyc'd
}

void tc1StopCounter(){
  TCC1->CTRLA.reg &= ~TCC_CTRLA_ENABLE;//set the CTRLA register
  //while (tc0IsSyncing()); //wait until snyc'd
}


void TCC1_Handler (void) {
  //YOUR CODE HERE 
 //	t1cnt++;
  // END OF YOUR CODE
  TCC1->INTFLAG.bit.OVF = 0x01;; //reset interrupt flag
}


void parsePanTiltUDPPacket(){
	char indicator[1];
  int packetSize = Udp.parsePacket();
	
//	IPAddress remoteIp = Udp.remoteIP();
	
  if (packetSize >0) {
	//	Serial.print("Packet size ");
	//	Serial.println(packetSize);
 		int len = Udp.read(packetBuffer, 9); 
 	  if (len > 0) {
 	    packetBuffer[len] = 0;
 	  }
 		indicator[0] =  packetBuffer[0];
 	//  Serial.print("Indicator: ");
 	//  Serial.println(indicator);
 		if (strcmp(indicator, "J") == 0){
 			lpr =millis(); // set last packet received
 			panSpeed = packetBuffer[1] | ( (int)packetBuffer[2] << 8 ) | ( (int)packetBuffer[3] << 16 ) | ( (int)packetBuffer[4] << 24 );
 			tiltSpeed = packetBuffer[5] | ( (int)packetBuffer[6] << 8 ) | ( (int)packetBuffer[7] << 16 ) | ( (int)packetBuffer[8] << 24 );
 			
 		}
 		 
   } 
 	else if (millis()>( lpr+ 500)){
 		// set panttilt to 0 if valid packet not received in last 500 milli secs
    			panSpeed=tiltSpeed=0;
 }
 	xTgtSPS = panSpeed;
   yTgtSPS = tiltSpeed;
}

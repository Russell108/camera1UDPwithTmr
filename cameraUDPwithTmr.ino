
/*
  WiFi UDP Send and Receive String

 This sketch wait an UDP packet on localPort using the WiFi module.
 When a packet is received an Acknowledge packet is sent to the client on port remotePort

 created 30 December 2012
 by dlf (Metodo2 srl)

 */


#include <SPI.h>
#include <WiFiNINA.h>
#include <WiFiUdp.h>
#include "arduino_secrets.h" 
#include "networkVariableDefinitions.h"
#include "timerVariabledefs.h"
int old_millis;
int old_millis2;
// IPneeds to be configured per arduino depending on which camera it is to be
//IPAddress camIP(10, 10, 10, 13);   /// For SML net work
IPAddress camIP(192, 168, 4, 13);   /// For Arduino Ap

///////please enter your sensitive data in the Secret tab/arduino_secrets.h
int panSpeed, tiltSpeed=0;


void setup() {
  setupSerial();
	setupNetworkConnection();
	setupTimers_0_1_4_and_direction_pins();
  Udp.begin(localPort);
//// while (millis() < (old_millis + 5000)  ) {}
//	Serial.println("send first pkt");
// // only run this code on server
// Udp.beginPacket({10,10,10,255},2390);
//  Udp.write("hello world");
// Udp.endPacket();
	//yTgtSPS=100;
}

void loop() {

	
	parsePanTiltUDPPacket();

	if (millis() > (old_millis + 1000)  ) {
		
	
		checkWiFIConn();
		printSpeeds();
    old_millis = millis();  
	}
}


void printSpeeds(){
 Serial.print("\nCam Pan/tilt spds: ");
 Serial.print(panSpeed);
 Serial.print(", ");
 Serial.println(tiltSpeed);	
// Serial.print("\ntgtflag: ");
// Serial.print(tgtflag);
// Serial.print("\nflag: ");
// Serial.println(flag);
}
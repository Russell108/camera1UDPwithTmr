
void setupNetworkConnection(){
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    // don't continue
    while (true);
  }

  String fv = WiFi.firmwareVersion();
  if (fv < "1.0.0") {
    Serial.println("Please upgrade the firmware");
  }
// 	WiFi.setHostname("Camera3");
  // attempt to connect to Wifi network:
 
  WiFi.config(camIP);
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(ssid);
    // Connect to WPA/WPA2 network. Change this line if using open or WEP network:
	
    status = WiFi.begin(ssid, pass);

  }
  Serial.println("Connected to wifi");
  printWifiStatus();

  Serial.println("Starting connection to server...");
	
}

void checkWiFIConn(){
		//Serial.print(" WiFI status= ");
		
	//	switch (WiFi.status()) {
	//	  case WL_CONNECTED:
	//	    Serial.println("WL_CONNECTED");
	//	    break;
	//	  case WL_CONNECTION_LOST:
	//	    Serial.println("WL_CONNECTION_LOST");
	//	    break;
	//		  case WL_DISCONNECTED:
	//		    Serial.println("WL_DISCONNECTED");
	//		    break;
	//	  default:
	//			Serial.println("TBA");
	//	    break;
	//	}
  while((status = WiFi.status()) != WL_CONNECTED){
  	  Serial.println("WWe need to reconnect!!");
			WiFi.end();
  		setupNetworkConnection();
			Udp.begin(localPort);
  }
}


void printWifiStatus() {
  // print the SSID of the network you're attached to:
  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
}
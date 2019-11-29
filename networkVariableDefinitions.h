int status = WL_IDLE_STATUS;
WiFiUDP Udp;
char ssid[] = SECRET_SSID;        // your network SSID (name)
char pass[] = SECRET_PASS;    // your network password (use for WPA, or use as key for WEP)

//boolean serverACk= false;
unsigned int localPort = 2390;      // local port to listen on

char packetBuffer[9]; //buffer to hold incoming packet
//char  ReplyBuffer[] = "Camera,3";       // a string to send back
unsigned long lpr=0; // last packet received from Joystick
bool connInPrgrss = false;
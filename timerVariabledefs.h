volatile unsigned int xCurrSPS; 
volatile unsigned int yCurrSPS; 
volatile boolean xCurDir=true;
volatile boolean yCurDir=true;
int xTgtSPS=0;
int yTgtSPS= 0;
int xstep = 100;
int ystep = 100;
int prescaler =1;
volatile unsigned	long timer0Rate =200*128/1000; // steps per second
volatile unsigned	long timer1Rate =200*128/1000; // steps per second
long timer4Rate =25600/1;  // steps per second
//boolean runT = true;
//volatile unsigned	long var=1000;
 int  volatile flag, tgtflag;


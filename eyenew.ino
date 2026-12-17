#include <FastLED.h>
#include <math.h>

#define LED_PIN     6
#define COLOR_ORDER GRB
#define CHIPSET     WS2812B
#define NUM_LEDS    408
#define WIDTH       34
#define HEIGHT      12
#define BRIGHTNESS  110

CRGB leds[NUM_LEDS];
const bool kMatrixSerpentine = true;

// ==== Eye parameters ====
const int LEFT_EYE_CENTER_X  = 7;
const int RIGHT_EYE_CENTER_X = 25;
const int EYE_CENTER_Y       = 6;
const float BASE_EYE_RADIUS  = 4.5;
const int MAX_BLINK_ROWS = (int)BASE_EYE_RADIUS;

enum BlinkState { OPEN, CLOSING, CLOSED, OPENING };
BlinkState blinkState = OPEN;
unsigned long lastBlinkTime = 0;

struct Vec { float x; float y; };
Vec irisPos = {0,0}, irisVel = {0,0}, irisTarget = {0,0};
const float SPRING_K = 0.08;
const float DAMPING  = 0.15;
const unsigned long TARGET_CHANGE_MS = 1000;
unsigned long lastTargetChange = 0;

// ==== Timer control ====
unsigned long phaseTimer = 0;
bool showText = false;
const unsigned long EYE_TIME = 12000;   // 12 seconds eyes
const unsigned long TEXT_TIME = 6000;   // 6 seconds text

// ==== Scrolling text ====
const char message[] = "Hi... Welcome Our University   ";
int scrollX = WIDTH; // start off-screen right

// ==== 5x7 font (tiny) ====
const byte font5x7[][5] = {
  {0x7E,0x11,0x11,0x7E,0x00}, // A
  {0x7F,0x49,0x49,0x36,0x00}, // B
  {0x3E,0x41,0x41,0x22,0x00}, // C
  {0x7F,0x41,0x41,0x3E,0x00}, // D
  {0x7F,0x49,0x49,0x41,0x00}, // E
  {0x7F,0x09,0x09,0x01,0x00}, // F
  {0x3E,0x41,0x51,0x32,0x00}, // G
  {0x7F,0x08,0x08,0x7F,0x00}, // H
  {0x41,0x7F,0x41,0x00,0x00}, // I
  {0x20,0x40,0x41,0x3F,0x00}, // J
  {0x7F,0x08,0x14,0x63,0x00}, // K
  {0x7F,0x40,0x40,0x40,0x00}, // L
  {0x7F,0x06,0x06,0x7F,0x00}, // M
  {0x7F,0x06,0x18,0x7F,0x00}, // N
  {0x3E,0x41,0x41,0x3E,0x00}, // O
  {0x7F,0x09,0x09,0x06,0x00}, // P
  {0x3E,0x41,0x61,0x7E,0x00}, // Q
  {0x7F,0x19,0x29,0x46,0x00}, // R
  {0x46,0x49,0x49,0x31,0x00}, // S
  {0x01,0x7F,0x01,0x00,0x00}, // T
  {0x3F,0x40,0x40,0x3F,0x00}, // U
  {0x1F,0x60,0x60,0x1F,0x00}, // V
  {0x7F,0x30,0x30,0x7F,0x00}, // W
  {0x63,0x1C,0x1C,0x63,0x00}, // X
  {0x07,0x78,0x07,0x00,0x00}, // Y
  {0x61,0x51,0x49,0x47,0x00}, // Z
  {0x00,0x00,0x00,0x00,0x00}  // space
};

int getFontIndex(char c) {
  if (c >= 'A' && c <= 'Z') return c - 'A';
  return 26; // space
}

// ==== Helpers ====
uint16_t XY(uint8_t x, uint8_t y) {
  if (!kMatrixSerpentine) return (y * WIDTH) + x;
  if (y & 1) return (y * WIDTH) + ((WIDTH - 1) - x);
  return (y * WIDTH) + x;
}
int iClamp(int v,int lo,int hi){return (v<lo)?lo:(v>hi)?hi:v;}

// ==== Draw iris ====
void drawIris(int cx,int cy,float r,int topMask){
  for(int y=cy-r-1;y<=cy+r+1;y++){
    for(int x=cx-r-1;x<=cx+r+1;x++){
      if(x<0||x>=WIDTH||y<0||y>=HEIGHT) continue;
      float dx=x-cx, dy=y-cy;
      float d=sqrt(dx*dx+dy*dy);
      if(d<=r){
        int ydist=abs(y-cy);
        if(ydist>MAX_BLINK_ROWS-topMask) continue;
        float rn=d/r;
        uint8_t hue=16; // orange hue
        uint8_t val=(uint8_t)constrain(200*(1.0-rn*0.5)+55,50,255);
        leds[XY(x,y)]=CHSV(hue,255,val);
      }
    }
  }
}

// ==== Blink logic ====
int updateBlink(){
  unsigned long t=millis(), e=t-lastBlinkTime;
  int top=0;
  switch(blinkState){
    case OPEN:
      top=0;
      if(e>3000 && random8()<5){ blinkState=CLOSING; lastBlinkTime=t; }
      break;
    case CLOSING:
      top=(e<140)?(MAX_BLINK_ROWS*e/140):MAX_BLINK_ROWS;
      if(e>=140){ blinkState=CLOSED; lastBlinkTime=t; }
      break;
    case CLOSED:
      top=MAX_BLINK_ROWS;
      if(e>60){ blinkState=OPENING; lastBlinkTime=t; }
      break;
    case OPENING:
      top=(e<140)?MAX_BLINK_ROWS-(MAX_BLINK_ROWS*e/140):0;
      if(e>=140){ blinkState=OPEN; lastBlinkTime=t; }
      break;
  }
  return top;
}

// ==== Eye physics ====
void updateIris(float maxMove){
  unsigned long t=millis();
  if(t-lastTargetChange>TARGET_CHANGE_MS){
    lastTargetChange=t;
    if(random(0,10)>=2){
      irisTarget.x=random(-(int)maxMove,(int)maxMove+1);
      irisTarget.y=random(-(int)maxMove,(int)maxMove+1);
    }
  }
  float fx=(irisTarget.x-irisPos.x)*SPRING_K;
  float fy=(irisTarget.y-irisPos.y)*SPRING_K;
  irisVel.x+=fx; irisVel.y+=fy;
  irisVel.x*=(1.0-DAMPING); irisVel.y*=(1.0-DAMPING);
  irisPos.x+=irisVel.x; irisPos.y+=irisVel.y;
  irisPos.x+=random(-15,16)/100.0;
  irisPos.y+=random(-15,16)/100.0;
  irisPos.x=iClamp((int)irisPos.x,-maxMove,maxMove);
  irisPos.y=iClamp((int)irisPos.y,-maxMove,maxMove);
}

// ==== Draw character ====
void drawChar(char c,int xOff,int yOff,CRGB color){
  int idx=getFontIndex(toupper(c));
  for(int col=0;col<5;col++){
    byte line=font5x7[idx][col];
    for(int row=0;row<7;row++){
      if(line & (1<<row)){
        int x=xOff+col, y=yOff+row;
        if(x>=0 && x<WIDTH && y>=0 && y<HEIGHT)
          leds[XY(x,y)]=color;
      }
    }
  }
}

// ==== Draw scrolling text ====
void drawScrollingText(){
  CRGB color = CHSV(16,255,255); // orange
  int x = scrollX;
  for(int i=0;i<strlen(message);i++){
    drawChar(message[i],x,2,color);
    x += 6;
  }
  scrollX--;
  if(scrollX < -((int)strlen(message)*6)) {
    scrollX = WIDTH;
    showText = false;
    phaseTimer = millis();
  }
}

// ==== Setup ====
void setup(){
  FastLED.addLeds<CHIPSET,LED_PIN,COLOR_ORDER>(leds,NUM_LEDS);
  FastLED.setBrightness(BRIGHTNESS);
  random16_add_entropy(millis());
  phaseTimer = millis();
  lastTargetChange = millis();
}

// ==== Main loop ====
void loop(){
  FastLED.clear();

  unsigned long now = millis();
  if(!showText && now - phaseTimer >= EYE_TIME){
    showText = true;
  }

  if(showText){
    drawScrollingText();
  } else {
    int topMask = updateBlink();
    updateIris(4.0);
    int lx=LEFT_EYE_CENTER_X+(int)round(irisPos.x);
    int rx=RIGHT_EYE_CENTER_X+(int)round(irisPos.x);
    int cy=EYE_CENTER_Y+(int)round(irisPos.y);
    drawIris(lx,cy,BASE_EYE_RADIUS,topMask);
    drawIris(rx,cy,BASE_EYE_RADIUS,topMask);
  }

  FastLED.show();
  delay(40);
}

/*
 * Cute Kitty Adventures - OLED Animation for ESP32
 * Long creative animation with adorable cat scenes
 * For 128x64 OLED (SSD1306)
 * 
 * Install: Adafruit SSD1306 and Adafruit GFX Library
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Kitty sitting (24x24)
const unsigned char kittySit[] PROGMEM = {
  0x00, 0x00, 0x00, 0x01, 0x80, 0x80, 0x03, 0xc1, 0xc0, 0x07, 0xe3, 0xe0,
  0x0f, 0xf7, 0xf0, 0x0f, 0xff, 0xf0, 0x1f, 0xff, 0xf8, 0x1f, 0xff, 0xf8,
  0x1f, 0xff, 0xf8, 0x1e, 0xbd, 0x78, 0x1e, 0x18, 0x78, 0x1f, 0x18, 0xf8,
  0x0f, 0x99, 0xf0, 0x0f, 0xff, 0xf0, 0x07, 0xff, 0xe0, 0x03, 0xff, 0xc0,
  0x01, 0xff, 0x80, 0x01, 0xff, 0x80, 0x03, 0xff, 0xc0, 0x07, 0xe7, 0xe0,
  0x0f, 0xc3, 0xf0, 0x0f, 0x81, 0xf0, 0x07, 0x00, 0xe0, 0x00, 0x00, 0x00
};

// Kitty sleeping (28x20)
const unsigned char kittySleep[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0xff, 0xe0, 0x01, 0xff, 0xff, 0xf0,
  0x03, 0xff, 0xff, 0xf8, 0x07, 0xff, 0xff, 0xfc, 0x0f, 0xff, 0xff, 0xfe,
  0x0f, 0xff, 0xff, 0xfe, 0x1f, 0xff, 0xff, 0xff, 0x1f, 0xe0, 0x07, 0xff,
  0x1f, 0xc0, 0x03, 0xff, 0x1f, 0x80, 0x01, 0xff, 0x0f, 0xff, 0xff, 0xfe,
  0x0f, 0xff, 0xff, 0xfe, 0x07, 0xff, 0xff, 0xfc, 0x03, 0xff, 0xff, 0xf8,
  0x01, 0xff, 0xff, 0xf0, 0x00, 0x7f, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// Kitty playing/jumping (24x28)
const unsigned char kittyPlay[] PROGMEM = {
  0x00, 0x81, 0x00, 0x01, 0xc3, 0x80, 0x03, 0xe7, 0xc0, 0x07, 0xff, 0xe0,
  0x0f, 0xff, 0xf0, 0x0f, 0xff, 0xf0, 0x1f, 0xff, 0xf8, 0x1f, 0xff, 0xf8,
  0x1f, 0xff, 0xf8, 0x1e, 0xbd, 0x78, 0x1e, 0x18, 0x78, 0x1f, 0x18, 0xf8,
  0x0f, 0x99, 0xf0, 0x0f, 0xff, 0xf0, 0x07, 0xff, 0xe0, 0x03, 0xff, 0xc0,
  0x01, 0xff, 0x80, 0x00, 0xff, 0x00, 0x00, 0x7e, 0x00, 0x00, 0x3c, 0x00,
  0x00, 0x18, 0x00, 0x00, 0x18, 0x00, 0x00, 0x3c, 0x00, 0x00, 0x7e, 0x00,
  0x00, 0x66, 0x00, 0x00, 0xc3, 0x00, 0x00, 0x81, 0x00, 0x00, 0x00, 0x00
};

// Kitty eating (24x24)
const unsigned char kittyEat[] PROGMEM = {
  0x00, 0x00, 0x00, 0x01, 0x80, 0x80, 0x03, 0xc1, 0xc0, 0x07, 0xe3, 0xe0,
  0x0f, 0xf7, 0xf0, 0x0f, 0xff, 0xf0, 0x1f, 0xff, 0xf8, 0x1f, 0xff, 0xf8,
  0x1f, 0xff, 0xf8, 0x1e, 0xbd, 0x78, 0x1e, 0x18, 0x78, 0x1f, 0x3c, 0xf8,
  0x0f, 0x7e, 0xf0, 0x0f, 0x7e, 0xf0, 0x07, 0x3c, 0xe0, 0x03, 0xff, 0xc0,
  0x01, 0xff, 0x80, 0x01, 0xff, 0x80, 0x03, 0xff, 0xc0, 0x07, 0xe7, 0xe0,
  0x0f, 0xc3, 0xf0, 0x0f, 0x81, 0xf0, 0x07, 0x00, 0xe0, 0x00, 0x00, 0x00
};

// Food bowl (20x16)
const unsigned char bowl[] PROGMEM = {
  0x00, 0x00, 0x00, 0x00, 0x07, 0xe0, 0x0f, 0xf0, 0x1f, 0xf8, 0x1f, 0xf8,
  0x3f, 0xfc, 0x3f, 0xfc, 0x3f, 0xfc, 0x3f, 0xfc, 0x1f, 0xf8, 0x0f, 0xf0,
  0x07, 0xe0, 0x03, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// Ball of yarn (20x20)
const unsigned char yarn[] PROGMEM = {
  0x00, 0x00, 0x00, 0x01, 0xf8, 0x00, 0x07, 0xfe, 0x00, 0x0f, 0xff, 0x00,
  0x1f, 0xff, 0x80, 0x3f, 0xdf, 0xc0, 0x3f, 0x8f, 0xc0, 0x7f, 0x07, 0xe0,
  0x7e, 0x03, 0xe0, 0x7c, 0x01, 0xe0, 0x7e, 0x03, 0xe0, 0x7f, 0x07, 0xe0,
  0x3f, 0x8f, 0xc0, 0x3f, 0xdf, 0xc0, 0x1f, 0xff, 0x80, 0x0f, 0xff, 0x00,
  0x07, 0xfe, 0x00, 0x01, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

// Heart (16x16)
const unsigned char heart[] PROGMEM = {
  0x00, 0x00, 0x0e, 0x70, 0x1f, 0xf8, 0x3f, 0xfc, 0x7f, 0xfe, 0x7f, 0xfe,
  0xff, 0xff, 0xff, 0xff, 0x7f, 0xfe, 0x7f, 0xfe, 0x3f, 0xfc, 0x1f, 0xf8,
  0x0f, 0xf0, 0x07, 0xe0, 0x03, 0xc0, 0x01, 0x80
};

// Star (12x12)
const unsigned char star[] PROGMEM = {
  0x01, 0x00, 0x01, 0x00, 0x07, 0xc0, 0x0f, 0xe0, 0x3f, 0xf8, 0xff, 0xfe,
  0x3f, 0xf8, 0x0f, 0xe0, 0x1f, 0xf0, 0x3e, 0xf8, 0x78, 0x3c, 0x00, 0x00
};

// Fish (16x12)
const unsigned char fish[] PROGMEM = {
  0x00, 0x00, 0x00, 0x60, 0x01, 0xf8, 0x07, 0xfe, 0x1f, 0xff, 0x7f, 0xf8,
  0x7f, 0xf8, 0x1f, 0xff, 0x07, 0xfe, 0x01, 0xf8, 0x00, 0x60, 0x00, 0x00
};

// Butterfly (16x12)
const unsigned char butterfly[] PROGMEM = {
  0x00, 0x00, 0x36, 0x6c, 0x7f, 0xfe, 0xff, 0xff, 0xff, 0xff, 0x7f, 0xfe,
  0x7f, 0xfe, 0xff, 0xff, 0xff, 0xff, 0x7f, 0xfe, 0x36, 0x6c, 0x00, 0x00
};

// Paw print (12x12)
const unsigned char paw[] PROGMEM = {
  0x06, 0x60, 0x0f, 0xf0, 0x0f, 0xf0, 0x06, 0x60, 0x00, 0x00, 0x0f, 0xf0,
  0x1f, 0xf8, 0x3f, 0xfc, 0x3f, 0xfc, 0x1f, 0xf8, 0x0f, 0xf0, 0x00, 0x00
};

// Zzz (16x12)
const unsigned char zzz[] PROGMEM = {
  0x00, 0x00, 0x1f, 0xf0, 0x00, 0xf0, 0x00, 0xf0, 0x01, 0xe0, 0x03, 0xc0,
  0x07, 0x80, 0x0f, 0x00, 0x1f, 0xf0, 0x1f, 0xf0, 0x00, 0x00, 0x00, 0x00
};

unsigned long startTime;
int scene = 0;
int frame = 0;

// Function declarations
void sceneWakeUp(unsigned long t);
void sceneStretch(unsigned long t);
void sceneExplore(unsigned long t);
void scenePlayYarn(unsigned long t);
void sceneChaseButterfly(unsigned long t);
void sceneMealTime(unsigned long t);
void sceneChaseFish(unsigned long t);
void sceneNapTime(unsigned long t);
void sceneDreamTime(unsigned long t);
void sceneNightPlay(unsigned long t);
void sceneLoveTime(unsigned long t);
void sceneSleepTight(unsigned long t);

void setup() {
  Serial.begin(115200);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 failed"));
    while(1);
  }
  
  display.clearDisplay();
  display.display();
  startTime = millis();
}

void loop() {
  unsigned long elapsed = millis() - startTime;
  display.clearDisplay();
  
  // Long animation sequence - A Day in Kitty's Life
  if(elapsed < 5000) {
    scene = 0; // Wake up
    sceneWakeUp(elapsed);
  }
  else if(elapsed < 10000) {
    scene = 1; // Morning stretch
    sceneStretch(elapsed - 5000);
  }
  else if(elapsed < 16000) {
    scene = 2; // Explore around
    sceneExplore(elapsed - 10000);
  }
  else if(elapsed < 23000) {
    scene = 3; // Play with yarn
    scenePlayYarn(elapsed - 16000);
  }
  else if(elapsed < 30000) {
    scene = 4; // Chase butterfly
    sceneChaseButterfly(elapsed - 23000);
  }
  else if(elapsed < 37000) {
    scene = 5; // Meal time
    sceneMealTime(elapsed - 30000);
  }
  else if(elapsed < 44000) {
    scene = 6; // Chase fish in bowl
    sceneChaseFish(elapsed - 37000);
  }
  else if(elapsed < 50000) {
    scene = 7; // Nap time
    sceneNapTime(elapsed - 44000);
  }
  else if(elapsed < 57000) {
    scene = 8; // Dream time
    sceneDreamTime(elapsed - 50000);
  }
  else if(elapsed < 64000) {
    scene = 9; // Night play
    sceneNightPlay(elapsed - 57000);
  }
  else if(elapsed < 71000) {
    scene = 10; // Love time
    sceneLoveTime(elapsed - 64000);
  }
  else if(elapsed < 78000) {
    scene = 11; // Sleep tight
    sceneSleepTight(elapsed - 71000);
  }
  else {
    // Loop back
    startTime = millis();
    frame = 0;
  }
  
  display.display();
  frame++;
  delay(50);
}

// Scene 0: Kitty waking up
void sceneWakeUp(unsigned long t) {
  // Sun rising
  int sunY = 60 - (t / 80);
  if(sunY < 10) sunY = 10;
  display.fillCircle(100, sunY, 8, WHITE);
  
  // Kitty sleeping then opening eyes
  if(t < 2500) {
    display.drawBitmap(50, 35, kittySleep, 28, 20, WHITE);
    // Zzz above kitty
    display.drawBitmap(40, 15, zzz, 16, 12, WHITE);
  } else if(t < 3500) {
    display.drawBitmap(50, 35, kittySleep, 28, 20, WHITE);
    // Blinking
    if((t / 200) % 2 == 0) {
      display.fillRect(58, 42, 4, 1, BLACK);
      display.fillRect(66, 42, 4, 1, BLACK);
    }
  } else {
    // Sitting up
    display.drawBitmap(52, 30, kittySit, 24, 24, WHITE);
  }
  
  // Ground line
  display.drawLine(0, 54, 128, 54, WHITE);
}

// Scene 1: Morning stretch
void sceneStretch(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Stretching animation
  int stretchFrame = (t / 500) % 4;
  
  if(stretchFrame == 0 || stretchFrame == 2) {
    display.drawBitmap(52, 30, kittySit, 24, 24, WHITE);
  } else {
    // Stretched kitty
    display.drawBitmap(52, 28, kittyPlay, 24, 28, WHITE);
  }
  
  // Sparkles around during stretch
  if(stretchFrame == 1 || stretchFrame == 3) {
    display.drawBitmap(40, 25, star, 12, 12, WHITE);
    display.drawBitmap(80, 30, star, 12, 12, WHITE);
    display.drawBitmap(60, 20, star, 12, 12, WHITE);
  }
}

// Scene 2: Exploring around
void sceneExplore(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Kitty walking across screen
  int kittyX = (t / 30) % 140 - 12;
  
  // Walking animation
  if((t / 200) % 2 == 0) {
    display.drawBitmap(kittyX, 30, kittySit, 24, 24, WHITE);
  } else {
    display.drawBitmap(kittyX, 31, kittySit, 24, 24, WHITE);
  }
  
  // Paw prints behind
  for(int i = 0; i < 5; i++) {
    int pawX = kittyX - (i * 15);
    if(pawX > 0 && pawX < 128) {
      display.drawBitmap(pawX, 50, paw, 12, 12, WHITE);
    }
  }
}

// Scene 3: Playing with yarn
void scenePlayYarn(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Yarn ball rolling
  int yarnX = 80 + sin(t / 300.0) * 20;
  int yarnY = 30 + cos(t / 400.0) * 5;
  display.drawBitmap(yarnX, yarnY, yarn, 20, 20, WHITE);
  
  // Kitty playing
  int kittyX = 40 + sin(t / 500.0) * 10;
  if((t / 300) % 2 == 0) {
    display.drawBitmap(kittyX, 28, kittyPlay, 24, 28, WHITE);
  } else {
    display.drawBitmap(kittyX, 30, kittySit, 24, 24, WHITE);
  }
  
  // Yarn trail
  for(int i = 0; i < 8; i++) {
    int trailX = yarnX + cos((t + i * 100) / 200.0) * 15;
    int trailY = yarnY + sin((t + i * 100) / 200.0) * 10;
    display.drawPixel(trailX, trailY, WHITE);
  }
  
  // Hearts when playing
  if((t / 600) % 3 == 0) {
    display.drawBitmap(56, 15, heart, 16, 16, WHITE);
  }
}

// Scene 4: Chase butterfly
void sceneChaseButterfly(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Butterfly flying pattern
  int butterflyX = 30 + sin(t / 300.0) * 40;
  int butterflyY = 15 + cos(t / 400.0) * 10;
  display.drawBitmap(butterflyX, butterflyY, butterfly, 16, 12, WHITE);
  
  // Kitty jumping and chasing
  int kittyX = butterflyX - 20;
  int kittyJump = abs(sin(t / 200.0)) * 15;
  
  display.drawBitmap(kittyX, 38 - kittyJump, kittyPlay, 24, 28, WHITE);
  
  // Motion lines
  if(kittyJump > 5) {
    display.drawLine(kittyX + 5, 48, kittyX, 54, WHITE);
    display.drawLine(kittyX + 19, 48, kittyX + 24, 54, WHITE);
  }
  
  // Excited stars
  display.drawBitmap(kittyX - 8, 30 - kittyJump, star, 12, 12, WHITE);
  display.drawBitmap(kittyX + 28, 35 - kittyJump, star, 12, 12, WHITE);
}

// Scene 5: Meal time
void sceneMealTime(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Food bowl
  display.drawBitmap(70, 38, bowl, 20, 16, WHITE);
  
  // Kitty eating
  display.drawBitmap(45, 30, kittyEat, 24, 24, WHITE);
  
  // Eating animation - bowl contents
  int foodLevel = 10 - (t / 700);
  if(foodLevel < 2) foodLevel = 2;
  display.fillRect(74, 42, 12, foodLevel, WHITE);
  
  // Happy hearts floating up
  int heartY = 54 - (t / 100) % 30;
  display.drawBitmap(50, heartY, heart, 16, 16, WHITE);
  display.drawBitmap(60, heartY - 10, heart, 16, 16, WHITE);
  
  // Satisfied face
  if(t > 5000) {
    display.fillCircle(57, 40, 1, WHITE);
    display.fillCircle(62, 40, 1, WHITE);
  }
}

// Scene 6: Watching fish
void sceneChaseFish(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Fish bowl
  display.drawCircle(80, 30, 18, WHITE);
  display.drawCircle(80, 30, 17, WHITE);
  
  // Fish swimming
  int fishX = 80 + sin(t / 300.0) * 12;
  int fishY = 30 + cos(t / 400.0) * 10;
  display.drawBitmap(fishX - 8, fishY - 6, fish, 16, 12, WHITE);
  
  // Bubbles
  display.drawCircle(75, 20, 2, WHITE);
  display.drawCircle(85, 18, 1, WHITE);
  display.drawCircle(78, 15, 1, WHITE);
  
  // Kitty watching intently
  display.drawBitmap(40, 30, kittySit, 24, 24, WHITE);
  
  // Eyes following fish
  int eyeOffset = (fishX - 80) / 8;
  display.fillCircle(50 + eyeOffset, 38, 2, WHITE);
  display.fillCircle(58 + eyeOffset, 38, 2, WHITE);
  
  // Tail wagging
  int tailWag = sin(t / 150.0) * 3;
  display.drawLine(64, 50, 70 + tailWag, 48, WHITE);
  display.drawLine(70 + tailWag, 48, 75 + tailWag, 45, WHITE);
}

// Scene 7: Nap time
void sceneNapTime(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Kitty curling up
  if(t < 2000) {
    // Sitting
    display.drawBitmap(52, 30, kittySit, 24, 24, WHITE);
  } else if(t < 3500) {
    // Lying down
    display.drawBitmap(50, 35, kittySleep, 28, 20, WHITE);
  } else {
    // Sleeping peacefully
    display.drawBitmap(50, 35, kittySleep, 28, 20, WHITE);
    
    // Zzz floating up
    int zzzY = 25 - ((t - 3500) / 100) % 20;
    display.drawBitmap(45, zzzY, zzz, 16, 12, WHITE);
    display.drawBitmap(40, zzzY + 10, zzz, 16, 12, WHITE);
  }
  
  // Cozy pillow
  display.fillRect(45, 48, 35, 6, WHITE);
}

// Scene 8: Dream time
void sceneDreamTime(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Sleeping kitty
  display.drawBitmap(50, 35, kittySleep, 28, 20, WHITE);
  display.drawBitmap(45, 48, (const uint8_t*)"\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff\xff", 35, 6, WHITE);
  
  // Dream bubble
  display.drawCircle(90, 25, 18, WHITE);
  display.drawCircle(80, 35, 4, WHITE);
  display.drawCircle(75, 38, 2, WHITE);
  
  // Dream content cycling
  int dreamCycle = (t / 1500) % 4;
  
  if(dreamCycle == 0) {
    // Dreams of fish
    display.drawBitmap(82, 19, fish, 16, 12, WHITE);
  } else if(dreamCycle == 1) {
    // Dreams of yarn
    display.drawBitmap(80, 15, yarn, 20, 20, WHITE);
  } else if(dreamCycle == 2) {
    // Dreams of butterfly
    display.drawBitmap(82, 19, butterfly, 16, 12, WHITE);
  } else {
    // Dreams of hearts
    display.drawBitmap(82, 17, heart, 16, 16, WHITE);
  }
  
  // Stars twinkling
  if((t / 300) % 2 == 0) {
    display.drawBitmap(100, 10, star, 12, 12, WHITE);
  }
  display.drawBitmap(115, 20, star, 12, 12, WHITE);
}

// Scene 9: Night play
void sceneNightPlay(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Moon
  display.fillCircle(100, 15, 10, WHITE);
  display.fillCircle(105, 13, 8, BLACK);
  
  // Stars
  display.drawBitmap(20, 10, star, 12, 12, WHITE);
  display.drawBitmap(80, 8, star, 12, 12, WHITE);
  display.drawBitmap(115, 25, star, 12, 12, WHITE);
  
  // Kitty playing energetically
  int playX = 30 + sin(t / 400.0) * 25;
  int playY = 30 + abs(cos(t / 300.0)) * 18;
  
  display.drawBitmap(playX, playY, kittyPlay, 24, 28, WHITE);
  
  // Energy sparkles
  display.drawBitmap(playX - 5, playY + 5, star, 12, 12, WHITE);
  display.drawBitmap(playX + 25, playY + 10, star, 12, 12, WHITE);
  
  // Shadow
  display.fillEllipse(playX + 12, 53, 10, 2, WHITE);
}

// Scene 10: Love time
void sceneLoveTime(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Happy kitty
  display.drawBitmap(52, 30, kittySit, 24, 24, WHITE);
  
  // Big happy eyes
  display.fillCircle(58, 38, 3, WHITE);
  display.fillCircle(66, 38, 3, WHITE);
  
  // Hearts everywhere
  int heart1Y = 20 - (t / 100) % 25;
  int heart2Y = 25 - (t / 120) % 30;
  int heart3Y = 15 - (t / 80) % 20;
  
  display.drawBitmap(40, heart1Y, heart, 16, 16, WHITE);
  display.drawBitmap(70, heart2Y, heart, 16, 16, WHITE);
  display.drawBitmap(55, heart3Y, heart, 16, 16, WHITE);
  display.drawBitmap(85, heart1Y + 5, heart, 16, 16, WHITE);
  
  // Purring effect - wavy lines
  for(int i = 0; i < 3; i++) {
    int waveY = 42 + i * 3;
    for(int x = 35; x < 85; x += 3) {
      int y = waveY + sin((x + t / 50.0) / 5.0) * 2;
      display.drawPixel(x, y, WHITE);
    }
  }
}

// Scene 11: Sleep tight
void sceneSleepTight(unsigned long t) {
  display.drawLine(0, 54, 128, 54, WHITE);
  
  // Comfy bed/pillow
  display.fillRoundRect(40, 45, 45, 9, 3, WHITE);
  
  // Kitty sleeping peacefully
  display.drawBitmap(48, 35, kittySleep, 28, 20, WHITE);
  
  // Blanket
  if(t > 2000) {
    display.fillRoundRect(50, 42, 24, 8, 2, WHITE);
  }
  
  // Peaceful Zzz
  int zzz1Y = 20 - ((t / 150) % 18);
  int zzz2Y = 25 - ((t / 180) % 20);
  display.drawBitmap(35, zzz1Y, zzz, 16, 12, WHITE);
  display.drawBitmap(80, zzz2Y, zzz, 16, 12, WHITE);
  
  // Night stars
  display.drawPixel(15, 10, WHITE);
  display.drawPixel(25, 8, WHITE);
  display.drawPixel(100, 12, WHITE);
  display.drawPixel(110, 18, WHITE);
  display.drawPixel(120, 10, WHITE);
  
  // Twinkling stars
  if((t / 400) % 3 == 0) {
    display.drawBitmap(90, 8, star, 12, 12, WHITE);
  }
  if((t / 500) % 3 == 1) {
    display.drawBitmap(18, 15, star, 12, 12, WHITE);
  }
  
  // Moon
  display.fillCircle(110, 20, 8, WHITE);
  display.fillCircle(114, 18, 6, BLACK);
  
  // Goodnight message fade in
  if(t > 4000) {
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(35, 5);
    display.print("Good Night!");
  }
}
#include <Rainbowduino.h>

unsigned char x,y,z;


 int move_count = 0;

 bool win_con = false;

bool playing = false;

bool temp_go = false;
int goalX,goalY,playerX,playerY;
int analogPin1 = A1; // potentiometer wiper (middle terminal) connected to analog pin 3
int analogPin2 = A2; // potentiometer wiper (middle terminal) connected to analog pin 3
int analogPin3 = A3; // potentiometer wiper (middle terminal) connected to analog pin 3
int analogPin4 = A6; // potentiometer wiper (middle terminal) connected to analog pin 3
int analogPin5 = A7; // potentiometer wiper (middle terminal) connected to analog pin 3

                    // outside leads to ground and +5V
int val1 = 0;  // variable to store the value read
int val2 = 0;  // variable to store the value read
int val3 = 0;  // variable to store the value read
int val4 = 0;  // variable to store the value read
int val5 = 0;

bool pressed = false;
bool go = false;
int frame = 0;
int playerstats[] = {0,0};

String moves = "";

int animation_count = 0;
int animation_frame = 0;
int win_animation_frame = 0;
void setup() {
  Rb.init();
  Serial.begin(9600);           //  setup serial
  goalX = 0;
  goalY = 0;
  playerX = 0;
  playerY = 0;
}

void loop() {
  
  frame += 1;

  if (!win_con){

  if (!playing){GameStart();}

  if (go){

    int i = animation_frame;
    
    // Serial.println(moves[i]); // Print each character on a new line

    if (moves[i] == '1'){
      playerX -=1;
    }
    if (moves[i] == '2'){
      playerX +=1;
    }
    if (moves[i] == '3'){
      playerY -=1;
    }
    if (moves[i] == '4'){
      playerY +=1;
      
    }


  
if (playerX < 0){playerX = 0;}
if (playerY < 0){playerY = 0;}
if (playerX > 7){playerX = 7;}
if (playerY > 7){playerY = 7;}
    
  

    animation_count -=1;
    if (animation_count < 0){animation_count = 0;}

    animation_frame += 1;
    delay(200);

    if (animation_count == 0){
      go = false;
     animation_frame = 0;
      moves = "";
    if (playerX == goalX && playerY == goalY){
      Serial.println("victory!");
      win_con = true;
      playing = false;
    }

  }

  }
  
  val1 = analogRead(analogPin1);
  val2 = analogRead(analogPin2);
  val3 = analogRead(analogPin3);
  val4 = analogRead(analogPin4);  // read the input pin
  val5 = analogRead(analogPin5);
          // debug value
  
  
  
  if (val1 > 500){if(!pressed){Serial.println("up");pressed=true;Arrow(1,playerX,playerY);}}
  else if(val2 > 500){if(!pressed){Serial.println("down");pressed=true;Arrow(2,playerX,playerY);}}
  else if(val3 > 500){if(!pressed){Serial.println("left");pressed=true;Arrow(3,playerX,playerY);}}
  else if(val4 > 500){if(!pressed){Serial.println("right");pressed=true;Arrow(4,playerX,playerY);}}
  else if(val5 > 500){if(!pressed){Serial.println("go");pressed=true;Arrow(5,playerX,playerY);}}
  else if(val1 == 0 && val2 == 0 && val3 == 0 && val4 == 0){pressed = false; Arrow(6,playerX,playerY);}

  delay(50); //change to 100 if stuff glitches

  }
  else{
    
    Rb.clearDisplay();
     Rb.blankDisplay();
    if (win_animation_frame % 2 == 0){
    Rb.setPixelXY(playerX,playerY,0xFFD700);
    }

    win_animation_frame +=1;
    delay(500);
    

    if (win_animation_frame == 5){
      win_animation_frame = 0;
      win_con = false;
      playing = false;
    }
  }
}


void Arrow(int x, int px, int py){



 //60 left, 62 right,94 up,
  
  Rb.clearDisplay();
  Rb.blankDisplay();

  if (playing){
Rb.setPixelXY(px,py,0xFF0000); //player pixel
Rb.setPixelXY(goalX,goalY,0xFFFFFF); // goal pixel
}

if (x == 3){ //left
  Rb.setPixelXY(0,1,0xFFFF00);
  Rb.setPixelXY(1,0,0xFFFF00);
  Rb.setPixelXY(2,1,0xFFFF00);
  move_count +=1;
  moves += 3;

}

if (x == 1){ //up
  Rb.setPixelXY(0,1,0xFFFF00);
  Rb.setPixelXY(1,0,0xFFFF00);
  Rb.setPixelXY(1,2,0xFFFF00);
  move_count +=1;
  moves += 1;
}

if (x == 2){ //down
  Rb.setPixelXY(1,2,0xFFFF00);
  Rb.setPixelXY(1,0,0xFFFF00);
  Rb.setPixelXY(2,1,0xFFFF00);
  move_count +=1;
  moves += 2;
}

if (x == 4){ // right
  Rb.setPixelXY(0,1,0xFFFF00);
  Rb.setPixelXY(1,2,0xFFFF00);
  Rb.setPixelXY(2,1,0xFFFF00);

  move_count +=1;
  moves += 4;
}

if (x == 5){

  temp_go = true;
 
  
} else if(temp_go == true){
 go = true;
  animation_count = moves.length();
  temp_go = false;
}


}

void GameStart(){

playing = true;
Serial.println("Start!");

while(playerX == goalX && playerY == goalY){
playerX = random(0,8);
playerY = random(0,8);
goalX = random(0,8);
goalY = random(0,8);
}

}



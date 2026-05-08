#include <Arduino.h>
#include <FastLED.h>
#include "all_headers.h"

#define DATA_PIN 6
#define CHIPSET WS2812B
#define num_led 200
#define COLOR_ORDER GRB
#define VOLTS 5
#define MAX_AMPS 500
#define BRIGHTNESS 30

//control pins
#define JOYSTICK A0
#define FIRE_BUTTON A2

int y_value = 0;
int up_threshold = 700;
int down_threshold = 300;
bool fire_button_pressed = false;

enum GameState{
    gameOver,
    play
};
GameState gameState = play;

//timers---------------------------------------
unsigned long lastFrame = 0;
int frame_delay = 120;

unsigned long enemy_spawnTimer = 0;
unsigned long bomb_spawnTimer = 0;
unsigned long wall_spawnTimer = 0;

int enemy_spawnRate = 1200;
int reset_enemy_spawnRate = enemy_spawnRate;

int bomb_spawnRate = 5333;
int reset_bomb_spawnRate = bomb_spawnRate;

int wall_spawnRate = 7002;
int reset_wall_spawnRate = wall_spawnRate;
//----------------------------------------------

void resetGame(){
    resetPlayer();
    resetBullets();
    resetEnemy();
    resetBomb();
    resetWall();
    reset_shooter();
    
    enemy_spawnTimer = 0;
    bomb_spawnTimer = 0;
    wall_spawnTimer = 0;

    enemy_spawnRate = reset_enemy_spawnRate;
    bomb_spawnRate = reset_bomb_spawnRate;
    wall_spawnRate = reset_wall_spawnRate;
}

//function to read control signals from keyboard (using python script)-----
// char readInput(){
//     if(Serial.available()){
//         char data = Serial.read();
//         return data;
//     }

//     return '\0';
// }
//-------------------------------------------------------------------------

//function to read control inputs from joystick and pushbutton--------------
int read_joystick(){
    y_value = analogRead(JOYSTICK);

    if(y_value > up_threshold) return 1;     //move up
    if(y_value < down_threshold) return -1;  //move down

    return 0;     //no movement
}

void read_fire_button(){
    if(!digitalRead(FIRE_BUTTON))
    fire_button_pressed = true;
}

void setup(){
    //fastled setup
    FastLED.addLeds<CHIPSET, DATA_PIN, COLOR_ORDER>(led, num_led);
    FastLED.setMaxPowerInVoltsAndMilliamps(VOLTS, MAX_AMPS);
    FastLED.setBrightness(BRIGHTNESS);
    FastLED.clear();
    FastLED.show();

    randomSeed(analogRead(A0));
    Serial.begin(9600);

    //pins setup
    
    pinMode(DATA_PIN, OUTPUT);
    pinMode(JOYSTICK, INPUT);
    pinMode(FIRE_BUTTON, INPUT_PULLUP);
    
    resetGame();
    ship.alive = true;
}


void loop(){

        

if(millis() - lastFrame >= frame_delay){
lastFrame = millis();

    if(gameState == play){


        FastLED.clear();

        // controls
        int move_dir = read_joystick();
        read_fire_button();

        if(move_dir == 1){
            move_up();
        }
        else if(move_dir == -1){
           move_down();
        }
        if(fire_button_pressed){
            fireBullet();
            fire_button_pressed = false;
        }
        updateBullets();


        if(Level != 2){

            if(millis()-enemy_spawnTimer > enemy_spawnRate){
                spawnEnemy(random(1, HEIGHT));
                enemy_spawnTimer = millis();
            }

            if(millis()-bomb_spawnTimer > bomb_spawnRate){
                spawnBomb(random(1, HEIGHT));
                bomb_spawnTimer = millis();
            }

            if(millis()-wall_spawnTimer > wall_spawnRate){
                spawnWall(random(0, HEIGHT-1));
                wall_spawnTimer = millis();
            }

            updateEnemy();
            updateBomb();
            updatewall();

            check_bombHit();
            check_enemyHit();
            check_wallHit_player();

            //draw entities
            render_player();
            renderBullets();
            renderEnemy();
            renderBomb();
            renderWall();

            if(newscore-score > 7){
                enemy_spawnRate -= 400;
                bomb_spawnRate -= 300;
                wall_spawnRate -= 400;
                score = newscore;
                Level++;
            }
        }

        if(Level == 2){
            
            spawn_shooter();

            render_shooter();
            render_player();
            render_shooter_bullet();
            renderBullets();

            update_shooter();
            update_shooter_bullet();

            check_shooterHit_player();
            check_shooterHit();

            if(!shooter.alive){
                newscore += 4;
                score = newscore;
                Level++;
            }
            
        } 
    FastLED.show();
        if(!ship.alive) gameState = gameOver;


    } //end of gamesate play

    else if(gameState == gameOver)
        { 
            delay(1600);
            FastLED.clear();
            for(int i=0; i<num_led; i++){
                led[i] = CRGB::Red;
            }
            FastLED.show();

            if(newscore>highscore) highscore = newscore;

            Serial.println("===============GAMEOVER===============");
            Serial.println(" ");
            Serial.print("Your Score : ");
            Serial.println(newscore);
            Serial.print("High Score : ");
            Serial.println(highscore);
            Serial.println(" ");
            Serial.println("======================================");

            while(gameState == gameOver){
                read_fire_button();
                if(fire_button_pressed){
                    gameState = play;
                    resetGame();
                    newscore = score = 0;
                    Level = 1;

                    fire_button_pressed = false;
                }
            }
            
        }//end of gameover
  } // end of frame delay
} //end of void loop


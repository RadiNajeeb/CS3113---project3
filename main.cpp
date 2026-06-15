/**
* Author: Radi Najeeb
* Assignment: Lunar Lander
* Date due: 14 June 2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
*
*Resources used: https://www.raylib.com/cheatsheet/cheatsheet.html
*                https://www.w3schools.com/cpp/cpp_operators.asp 
* Disclamer: In the code, I name Xochi as Ball because I had initially thought of making it a 
*            basketball, but then changed it to animated Xochi so I can match expectations better.
* 
**/

#include "CS3113/Entity.h"
#include "CS3113/cs3113.h"


struct GameState
{
    Entity *ball;// basektball previously - Now its an animated Xochi
    Entity *hoops; // basket
    Entity *spikes;
    Entity *tiles;

    Music bgm;
    Sound jumpSound;
    Sound thrustSound;
};

enum GameStatus { MENU, PLAYING, FAILED, WIN };

// Global Constants
constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;
              

constexpr int STILL_SPIKES[] = { 2, 4, 11 };


constexpr char    BG_COLOUR[]      = "#C0897E";
constexpr Vector2 ORIGIN           = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
                  ATLAS_DIMENSIONS = { 6, 8 };

constexpr int   NUMBER_OF_STARS = 3,
                NUMBER_OF_SPIKES = 12,
                NUMBER_OF_HOOPS = 3,
                NUMBER_OF_TILES = 1;

constexpr float TILE_DIMENSION          = 50.0f,
                ACCELERATION_OF_GRAVITY = 981.0f,
                FIXED_TIMESTEP          = 1.0f / 60.0f,
                END_GAME_THRESHOLD      = 800.0f,
                THRUST_X = 2000.0f,
                THRUST_Y = 1500.0f,
                MAX_FUEL = 1300.0f,
                FUEL_BURN_RATE = 25.0f,
                SPIKE_AMPLITUDE = 40.0f,
                SPIKE_SPEED = 1.2f;
                


// constexpr Vector2 BALL_START_POSITION = { 60.0f, 530.0f };
constexpr Vector2 BALL_START_POSITION = { 60.0f, 500.0f };
constexpr Vector2 PAD_POSITION = { 60.0f, 570.0f };
                constexpr Vector2 PAD_SCALE= { 120.0f, 30.0f };

constexpr int SPIKES[] = {3, 6, 8};
float   gSpikeBaseY[NUMBER_OF_SPIKES];
Vector2 gStarPositions[NUMBER_OF_STARS];

bool isBallTouching(const Entity *a, const Entity *b);


constexpr Vector2 SPIKE_POSITIONS[NUMBER_OF_SPIKES] = {
    { 250.0f, 420.0f }, { 320.0f, 150.0f }, { 430.0f, 300.0f },
    { 520.0f,  90.0f }, { 560.0f, 550.0f }, { 640.0f, 230.0f },
    { 700.0f, 420.0f }, { 760.0f, 100.0f }, { 830.0f, 300.0f },
    { 150.0f, 250.0f }, { 400.0f, 530.0f }, { 870.0f, 480.0f },
};

bool isStillSpike(int index) {
    for (int s : STILL_SPIKES) {
        if (s == index) return true;
    }
    return false;
}

// Global Variables
AppStatus gAppStatus   = RUNNING;
GameStatus gGameStatus = MENU;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

      Texture2D gSmokeTexture;
bool gThrustingUp = false;
// bool gIsMoving = false;
Texture2D gGraveTexture;

float gFuel = MAX_FUEL;

GameState gState;

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "PROJECT 3 - LUNAR LANDER");
    // InitAudioDevice();
    // gState.bgm = LoadMusicStream("assets/game/04 - Silent Forest.wav");
    // PlayMusicStream(gState.bgm);

    gSmokeTexture = LoadTexture("assets/game/smoke3.png");
    gGraveTexture = LoadTexture("assets/game/grave.png");

    // gState.jumpSound = LoadSound("assets/game/Dirt Jump.wav");

    std::map<Direction, std::vector<int>> animationAtlas = {
        {DOWN,  {  0,  1,  2,  3,  4,  5,  6,  7 }},
        {LEFT,  {  8,  9, 10, 11, 12, 13, 14, 15 }},
        {UP,    { 24, 25, 26, 27, 28, 29, 30, 31 }},
        {RIGHT, { 40, 41, 42, 43, 44, 45, 46, 47 }},
    };

    // Ball

    gState.ball = new Entity(
        BALL_START_POSITION,
        { 120.0f, 120.0f },
        "assets/game/walk.png",
        ATLAS,
        { 6, 8 },
        animationAtlas,
        PLAYER 
    );
    // gState.ball = new Entity (
    //     {BALL_START_POSITION},
    //     {60.0f, 60.0f},
    //     "assets/game/walk.png",
    //     PLAYER
    // );

    gState.ball->setColliderDimensions({
        gState.ball->getScale().x * 0.4f,
        gState.ball->getScale().y * 0.5f
    });

    gState.ball->setAcceleration({0.0f, ACCELERATION_OF_GRAVITY});

    // TILE
    gState.tiles = new Entity[NUMBER_OF_TILES];
    gState.tiles[0].setTexture("assets/game/tile_0000.png");
    gState.tiles[0].setEntityType(PLATFORM);
    gState.tiles[0].setScale(PAD_SCALE);
    gState.tiles[0].setColliderDimensions(PAD_SCALE*0.6);
    gState.tiles[0].setPosition(PAD_POSITION);
    
    //SPIKES 

    gState.spikes = new Entity[NUMBER_OF_SPIKES];

    for (int i = 0; i < NUMBER_OF_SPIKES; i++) {
        gState.spikes[i].setTexture("assets/game/spiky2.png");
        gState.spikes[i].setEntityType(PLATFORM);
        gState.spikes[i].setScale({ TILE_DIMENSION, TILE_DIMENSION });
        gState.spikes[i].setColliderDimensions(
            { TILE_DIMENSION * 0.6f, TILE_DIMENSION *0.7f}
        );
        gState.spikes[i].setPosition(SPIKE_POSITIONS[i]);
        gSpikeBaseY[i] = SPIKE_POSITIONS[i].y;
    }

    // Hoops

    gState.hoops = new Entity[NUMBER_OF_HOOPS];
    
    for(int i = 0; i < NUMBER_OF_HOOPS; i++) {
        gState.hoops[i].setTexture("assets/game/hoops.png");
        gState.hoops[i].setEntityType(BLOCK);
        gState.hoops[i].setScale({TILE_DIMENSION* 1.5f, TILE_DIMENSION});
        gState.hoops[i].setColliderDimensions({TILE_DIMENSION * 0.4f, TILE_DIMENSION * 0.4f}); 
        // lowered it so collision is not detected from far away
    }

    gState.hoops[0].setPosition({930.0f, 480.0f});
    gState.hoops[1].setPosition({620.0f,550.0f});
    gState.hoops[2].setPosition({490.0f, 300.0f});

    for (int i = 0; i < NUMBER_OF_STARS; i++) {
        gStarPositions[i] = { (float) GetRandomValue(0, SCREEN_WIDTH),
                              (float) GetRandomValue(0, SCREEN_HEIGHT) };
    }


    // No gravity — this ghost floats freely through the air.
    // This lets the lerp interpolation work across both axes, which makes
    // the smooth-following effect much more visible.

    SetTargetFPS(FPS);
}

void resetGame() {
    gGameStatus = PLAYING;
    gFuel       = MAX_FUEL;
    gState.ball->setPosition(BALL_START_POSITION);

    gState.ball->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });
    gState.ball->setAngle(0.0f);
}

// void resetGame()
// {
//     gGameStatus = PLAYING;
//     gFuel       = MAX_FUEL;

//     gState.ball->setPosition({100.0f, 100.0f});
//     gState.ball->setAcceleration({ 0.0f, ACCELERATION_OF_GRAVITY });
//     gState.ball->setAngle(0.0f);
// }

void processInput()
{
    gThrustingUp = false;
    gState.ball->resetMovement();

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;

    if (gGameStatus == MENU) {
        if (IsKeyPressed(KEY_SPACE)) gGameStatus = PLAYING;
        return;
    }
    
    if(gGameStatus != PLAYING) {
        if (IsKeyPressed(KEY_R)) resetGame();
        return;
    }

    Vector2 acceleration = {0.0f, ACCELERATION_OF_GRAVITY};
    if(gFuel > 0.0f) {
        bool fuelburning = false;
        if(IsKeyDown(KEY_A)) {
            acceleration.x = acceleration.x - THRUST_X;
            fuelburning = true;
            gState.ball->setDirection(LEFT);
            // gIsMoving = true;
        }
        if(IsKeyDown(KEY_D)) {
            acceleration.x = acceleration.x + THRUST_X;
            fuelburning = true;
            gState.ball->setDirection(RIGHT);
            // gIsMoving = true;
        }
        if(IsKeyDown(KEY_W)) {
            acceleration.y = acceleration.y - THRUST_Y;
            fuelburning = true;
            gState.ball->setDirection(UP);
            gThrustingUp = true;
            // gIsMoving = true;
        }
        if(fuelburning) {
            gFuel = gFuel - (FUEL_BURN_RATE)*(FIXED_TIMESTEP);
            if(gFuel < 0.0f) {
                gFuel = 0.0f;
            }
        }
    }
    gState.ball->setAcceleration(acceleration);
    
}

bool isBallTouching(const Entity *a, const Entity *b)
{
    float xDistance = fabs(a->getPosition().x - b->getPosition().x) -
        ((a->getColliderDimensions().x + b->getColliderDimensions().x) / 2.0f);

    float yDistance = fabs(a->getPosition().y - b->getPosition().y) -
        ((a->getColliderDimensions().y + b->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}



void update()
{
    float ticks    = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    deltaTime += gTimeAccumulator;

    while(deltaTime >= FIXED_TIMESTEP) {
        deltaTime -= FIXED_TIMESTEP;
        // UpdateMusicStream(gState.bgm);
        if(gGameStatus == PLAYING) {
            float time = (float) GetTime();

            // used an AI for this specific loop. I wanted to get its hit to cause a wall effect when hit on its bottom
            // and cause it to fail when it hits the top or side of the spike entity. nvm, I changed the spike to be 
            //  desructive from top and bottom.

            gState.ball->update(
                FIXED_TIMESTEP,
                nullptr,
                nullptr,
                0,
                gState.tiles,
                NUMBER_OF_TILES
            );


for (int i = 0; i < NUMBER_OF_SPIKES; i++) {
    if (isStillSpike(i)) continue;
    float newY = gSpikeBaseY[i] + SPIKE_AMPLITUDE * sinf(time * SPIKE_SPEED + i);
    Vector2 pos = gState.spikes[i].getPosition();
    gState.spikes[i].setPosition({ pos.x, newY });
}
            
for (int i = 0; i < NUMBER_OF_SPIKES; i++)
{
    if (isBallTouching(gState.ball, &gState.spikes[i]))
    {
        gGameStatus = FAILED;
        break;
    }
}


            for(int i = 0; i < NUMBER_OF_HOOPS; i++) {
                if(isBallTouching(gState.ball, &gState.hoops[i])) {
                    gGameStatus = WIN;
                    break;
                }
            }

            if (gState.ball->getPosition().y >= END_GAME_THRESHOLD) {
                gGameStatus = FAILED;
            }

        }
    }
    gTimeAccumulator = deltaTime;
}


void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    if (gGameStatus == MENU) {
        DrawText("BASKETBALL LANDER", 300, 130, 40, WHITE);
        DrawText("HOW TO PLAY:", 400, 220, 25, WHITE);
        DrawText("W — thrust up", 400, 270, 20, WHITE);
        DrawText("A — thrust left", 400, 300, 20, WHITE);
        DrawText("D — thrust right", 400, 330, 20, WHITE);
        DrawText("Land in a hoop to win!", 370, 380, 20, WHITE);
        DrawText("Avoid the spikes from all sides!", 350, 410, 20, WHITE);
        DrawText("Fuel runs out — no more thrust!", 350, 440, 20, WHITE);
        DrawText("IDEA: Bob is tryna get better at BasketBall", 250, 480, 20, BLACK);
        DrawText("Press SPACE to start", 350, 520, 25, RED);
        EndDrawing();
        return;
    }

    for(int i = 0; i < NUMBER_OF_STARS; i++) {
        DrawCircle((int) gStarPositions[i].x, (int) gStarPositions[i].y, (i%3 == 0)? 2.0f:1.0f , WHITE);
    }
    for(int i = 0; i < NUMBER_OF_SPIKES; i++) {
        gState.spikes[i].render();
    }
    for(int i = 0; i < NUMBER_OF_HOOPS; i++) {
        gState.hoops[i].render();
    }

    
    if (gGameStatus == FAILED) {
        Vector2 pos = gState.ball->getPosition();
        Rectangle source = { 0, 0, (float)gGraveTexture.width, (float)gGraveTexture.height };
        Rectangle dest   = { pos.x, pos.y, 80.0f, 80.0f };
        Vector2 origin   = { 40.0f, 40.0f };
        DrawTexturePro(gGraveTexture, source, dest, origin, 0.0f, WHITE);
    } else {
        gState.ball->render();
    }

    for (int i = 0; i < NUMBER_OF_TILES; i++) gState.tiles[i].render();

    if (gThrustingUp) {
        Vector2 pos = gState.ball->getPosition();
        Rectangle source = { 0, 0, (float)gSmokeTexture.width, (float)gSmokeTexture.height };
        Rectangle dest   = { pos.x, pos.y + 20.0f, 60.0f, 60.0f };
        Vector2 origin   = { 30.0f, 0.0f };
        DrawTexturePro(gSmokeTexture, source, dest, origin, 0.0f, WHITE);
    }

    // para fuel
    DrawText("BOOST", 20, 18, 20, RAYWHITE);
    DrawRectangleLines(100, 18, 204, 20, RAYWHITE);
    DrawRectangle(102, 20, (int)(200.0f * gFuel / MAX_FUEL), 16, ORANGE);


    if (gGameStatus == FAILED) {
        DrawText("Mission Failed!!!", ORIGIN.x, ORIGIN.y - 20, 40, RED);
        DrawText("NICE TRY MATE!!!", ORIGIN.x, ORIGIN.y - 60, 40, DARKBLUE);

        DrawText("Press [R] to retry", ORIGIN.x, ORIGIN.y + 30, 20, RAYWHITE);
        DrawText("Or [Q] or ESC to QUIT", ORIGIN.x, ORIGIN.y + 60, 20, RAYWHITE);
        
    } else if (gGameStatus == WIN) {
        DrawText("Mission Accomplished!", ORIGIN.x, ORIGIN.y - 20, 40, GOLD);
        DrawText("Press R to play again", ORIGIN.x, ORIGIN.y + 30, 20, RAYWHITE);
        DrawText("Or [Q] or ESC to QUIT", ORIGIN.x, ORIGIN.y + 60, 20, RAYWHITE);
    }

    EndDrawing();
}

void shutdown()
{
    delete   gState.ball;
    delete[] gState.spikes;
    delete[] gState.hoops;
    delete[] gState.tiles;

    // UnloadMusicStream(gState.bgm);
    // UnloadSound(gState.jumpSound);
    UnloadTexture(gSmokeTexture);
    UnloadTexture(gGraveTexture);

    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}

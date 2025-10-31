#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include <raygui.h>
#include <stdlib.h> 
#include <stdio.h>

#define GRAVITY 600
#define PLAYER_JUMP_SPEED 500.0f
#define PLAYER_HORIZONTAL_SPEED 400.0f
#define PLATFORMCOUNT 1000
#define MAX_LINES 500

typedef enum { normal, spring, red, blue, invisible } platformType;

typedef struct Player {
    Rectangle PlayerFootRect;
    Rectangle CollisionRect;
    Texture2D playerRightTexture;
    Texture2D playerLeftTexture;
    float speed;

    bool isDead;
    bool isHat;
    bool isJet;
    bool canJump;
    bool isFacingRight;

    platformType lastPlatformType;
} Player;

typedef struct Monster {
    Rectangle rect;
    Rectangle MonsterHeadRect;
    Texture2D texture;
    bool isDead;
    bool isActive;
    float speed;
}Monster;

typedef struct Platform {
    Rectangle rect;
    Texture platformTexture;

    bool isHat;
    bool isJet;
    bool isCrashed;

    float speed;
    platformType type;

} Platform;

typedef enum GameScreen { TITLE, GAMEPLAY, SCORE, HIGHSCORES } GameScreen;

typedef struct stats {
    float startingTime;
    float FirstTimeGetItem;
    float currentTime;

    int score;
}stats;

typedef struct {
    int points;
    char text[30];
} ScoreEntry;

char array[10][30];
int point[10];
ScoreEntry entries[500];
Platform platforms[PLATFORMCOUNT];
Texture2D normalTexture;
Texture2D springTexture;
Texture2D usedSpringTexture;
Texture2D redTexture;
Texture2D blueTexture;
Texture2D redCrashedTexture;

Texture2D enterTexture;
Texture2D ninjaTexture;
Texture2D playButton;
Texture2D playAgainButton;
Texture2D saveButton;
Texture2D menuButton;
Texture2D ticketTexture;


Texture2D hatTexture;
Texture2D jetTexture;

Texture2D LeftTexture;
Texture2D RightTexture;
Texture2D RightWithHat;
Texture2D LeftWithHat;
Texture2D RightWithJet;
Texture2D LeftWithJet;
Texture2D deadTexture;
Texture2D trophyTexture;

Texture2D highscoresTexture;
Texture2D monsterTexture;
Texture2D deadMonsterTexture;


Texture2D right_doodle;
Texture2D left_doodle;
Texture2D backgroundTexture;
Texture2D backgroundTexture2;


Sound brokenSound;
Sound getHatSound;
Sound getJetSound;
Sound hatSound;
Sound jetSound;
Sound jumpSound;
Sound jumpOnMonsterSound;
Sound killMonsterSound;
Sound springSound;
Sound ifMonsterKillsSound;
Sound normalFallingSound;
Sound buttonSound;


float deltaTime = 0.0166667; // 1 second / FPS 
char text[15];

Vector2 mousePosition;
Monster blueMonster = { 0 };
Monster monster = { 0 };
Player player = { 0 };
Camera2D camera = { 0 };
stats gameStats = { 0 };
GameScreen currentScreen;
int GeneratedPlatformYaxisValue = 1000;
const int ScreenWidth = 500;
const int ScreenHeight = 750;
int PlatformsLength;
FILE* file;

Rectangle highscoresRec = { 60, 620, 140, 45 };
Rectangle playagainRec = { 170, 500, 165, 65 };
Rectangle saveRec = { 170, 350, 170, 75 };
Rectangle menuRec = { 170, 650, 170, 65 };
Rectangle playRec = { 210, 260, 220, 80 };
Vector2 mousePosition;

bool GameOver = false;
bool bPaused = false;
bool saveGuiVisible = true;

//Sets up the game, including the player, camera, monster, and game score settings.
void InitGame(Player* player, Camera2D* camera, Monster* monster, stats* gameStats);

//Changes the player's position and checks interactions based on player actions.
void UpdatePlayer(Player* player, Platform* platform, int platformsLength);

//Adjusts the camera to smoothly follow the player, especially when they land.
void UpdateCameraEvenOutOnLanding(Camera2D* camera, Player* player, Platform* platform, int platformsLength, int width, int height);

//Creates random platforms for the player to jump on throughout the game.
void RandomPlatformGenerator();

//Removes platforms that have moved off the screen to keep the game running smoothly.
void ExterminatePlatformBeyondScreenBorder(Platform* platform, Camera2D* camera);

//Checks if the game should end, like if the player falls too fast.
void CheckForGameOver(Player* player, Camera2D* camera);

//Works out the score based on how high the player has jumped.
void UpdateScore(Player* player, stats* gameStats);

//Saves the player’s score and name into a file.
void saveScore(char text[], FILE* file, stats gameStats);

//Manages blue platforms that move and need to turn around when they hit the screen's edge.
void updateBluePlatform();

//Loads images for the game
void InitTextures();

//Updates the game by checking everything that happens.
void update();

//Draws everything you see in the game.
void draw();

//Handles how all parts of the game are shown on the screen.
void drawGame();

//Changes where the monster is and how it behaves.
void updateMonster(Monster* x);

//Checks if the player has hit a monster.
void checkCollisionWMonster(Player* player, Monster* monster);

//Checks if the player has landed on a platform.
void checkCollisionWithPlatforms(Player* player, Platform platforms[]);

//Changes the player's image based on what they are doing, like jumping or dying.
void updateDoodleTexture(Player* player);

//Shows and manages the screen where you can save your game score.
void saveGUI();

//Puts scores in order and writes them into a file.
void sortAndWriteScores(const char* text, int points);

//Shows the top 10 scores.
void getTop10();

//Starts the sound system and loads sounds for the game.
void InitSound();

int compare_scores(const void* a, const void* b);

int main()
{
    SetTargetFPS(60);
    InitWindow(ScreenWidth, ScreenHeight, "Doodle Jump Clone");
    InitAudioDevice();
    InitTextures();
    InitSound();
    InitGame(&player, &camera, &blueMonster, &gameStats);

    currentScreen = TITLE;

    while (!WindowShouldClose())
    {
        update();
        draw();

    }
    return 0;
    CloseAudioDevice();
    CloseWindow();
}

void update() {
    switch (currentScreen) {
    case TITLE:
    {
        if (CheckCollisionPointRec(mousePosition, highscoresRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // Play button sound
            PlaySound(buttonSound);

            currentScreen = HIGHSCORES;
        }
        if (CheckCollisionPointRec(mousePosition, playRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // Play button sound
            PlaySound(buttonSound);

            if (GameOver) {
                InitGame(&player, &camera, &blueMonster, &gameStats); // Initialize the game
                GameOver = false; // Reset game over state
            }
            currentScreen = GAMEPLAY;
        }
    } break;

    case GAMEPLAY:
    {
        // If the game is not over
        if (!GameOver) {
            // Press 'P' to pause or unpause the game
            if (IsKeyPressed('P')) bPaused = !bPaused;

            // If the game is not paused
            if (!bPaused) {
                gameStats.currentTime += deltaTime; // Update the game time
                UpdatePlayer(&player, platforms, PlatformsLength); // Update player state
                UpdateCameraEvenOutOnLanding(&camera, &player, platforms, PlatformsLength, ScreenWidth, ScreenHeight); // Update camera position
                UpdateScore(&player, &gameStats); // Update the score
                updateBluePlatform(); // Update the blue platforms
                updateMonster(&blueMonster); // Update the monster
                ExterminatePlatformBeyondScreenBorder(platforms, &camera); // Remove platforms below the screen
                updateDoodleTexture(&player); // Update the player's texture
                CheckForGameOver(&player, &camera); // Check if the game is over
                checkCollisionWithPlatforms(&player, platforms); // Check for collisions with platforms
                checkCollisionWMonster(&player, &blueMonster); // Check for collisions with the monster
                printf("%f\n", player.speed);
            }
        }
        // If the game is over
        else if (GameOver) {
            // Press enter to restart the game
            if (IsKeyPressed(KEY_ENTER)) {
                InitGame(&player, &camera, &blueMonster, &gameStats); // Initialize the game
                GameOver = false; // Reset game over state
            }
            // Press 'S' to change to the SCORE screen
            if (IsKeyPressed(KEY_SPACE)) {
                currentScreen = SCORE;
            }
        }

        // Generate new platforms if the player goes higher
        if (player.PlayerFootRect.y < GeneratedPlatformYaxisValue) {
            GeneratedPlatformYaxisValue += 500; // Increase the Y-axis value for platform generation
            RandomPlatformGenerator(); // Generate new platforms
        }
    } break;

    case SCORE:
    {
        getTop10();
        
        if (GameOver) {
            // Press enter to restart the game
            if (CheckCollisionPointRec(mousePosition, playagainRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                // Play button sound
                PlaySound(buttonSound);

                currentScreen = GAMEPLAY;
                InitGame(&player, &camera, &blueMonster, &gameStats); // Initialize the game
                GameOver = false; // Reset game over state
            }
        }
    } break;
    case HIGHSCORES:
    {
        getTop10();
    } break;
    default: break;
    }
    mousePosition = GetMousePosition();
}

void draw() {

    BeginDrawing();

    switch (currentScreen)
    {
    case TITLE:
    {
        DrawTexture(backgroundTexture, 0, 0, RAYWHITE);
        DrawTexture(LeftWithJet, 120, 500, RAYWHITE);
        DrawTexture(RightWithHat, 50, 400, RAYWHITE);
        DrawTexture(ninjaTexture, 280, 460, RAYWHITE);
        DrawTexture(monsterTexture, 140, 350, RAYWHITE);
        DrawTexture(highscoresTexture, 60, 620, RAYWHITE);
        DrawTexture(playButton, playRec.x, playRec.y, RAYWHITE);
        DrawTexture(ticketTexture, 0, 0, RAYWHITE);
    } break;

    case GAMEPLAY:
    {

        DrawTexture(backgroundTexture, 0, 0, WHITE);
        BeginMode2D(camera);

        drawGame();
        EndMode2D();
        DrawText(TextFormat("%08d", gameStats.score), 5, 5, 35, RED);
        DrawText("press 'P' to PAUSE", 220, 10, 20, BLACK);
        if (GameOver) {
            DrawTexture(backgroundTexture, 0, 0, (Color) { 100, 100, 100, 200 });
            DrawText(TextFormat("GAME OVER"), 40, 150, 70, RED);
            DrawText("press 'SPACE' to end & save", 35, 300, 30, BLACK);
            DrawText("ENTER to PLAY AGAIN", 65, 350, 30, BLACK);
            DrawTexture(deadTexture, 200, 450, (Color) { 100, 100, 100, 200 });

        }

    } break;

    case SCORE:
    {
        DrawTexture(backgroundTexture, 0, 0, WHITE);
        DrawTexture(ticketTexture, 0, 0, RAYWHITE);
        DrawTexture(trophyTexture, 40, 350, RAYWHITE);
        DrawTexture(deadTexture, 50, 550, RAYWHITE);
        DrawTexture(LeftWithHat, 380, 400, RAYWHITE);
        DrawTexture(RightWithJet, 380, 600, RAYWHITE);
        DrawText(TextFormat("Your score: %d", gameStats.score), 50, 270, 30, RED);

        DrawTexture(playAgainButton, 170, 500, RAYWHITE);

        saveGUI();
        if (saveGuiVisible == false) {
            if (CheckCollisionPointRec(mousePosition, menuRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                // Play button sound
                PlaySound(buttonSound);
                currentScreen = TITLE;
            }
            DrawTexture(menuButton, 170, 650, RAYWHITE);
        }
        if (CheckCollisionPointRec(mousePosition, playagainRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            // Play button sound
            PlaySound(buttonSound);
            currentScreen = GAMEPLAY;
            InitGame(&player, &camera, &blueMonster, &gameStats);
            GameOver = false;
        }

    } break;
    case HIGHSCORES:
    {
        DrawTexture(backgroundTexture, 0, 0, WHITE);
        DrawTexture(menuButton, 170, 650, RAYWHITE);


        if (CheckCollisionPointRec(mousePosition, menuRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ENTER)) {
            // Play button sound
            PlaySound(buttonSound);
            currentScreen = TITLE;
        }
        for (int i = 0; i < 10; i++) {
            DrawText(TextFormat("%d. %5s %d", i + 1, array[i], point[i]), 60, 60 + i * 50, 30, RED); // Adjust position and size as needed
        }

    } break;
    default: break;
    }
    EndDrawing();
}

void InitGame(Player* player, Camera2D* camera, Monster* monster, stats* gameStats)
{
    // Start generating platforms at a specific height.
    GeneratedPlatformYaxisValue = 1000;

    // Reset the score to zero and show the save game interface.
    gameStats->score = 0;
    saveGuiVisible = true;
    // Reset the text input.
    strcpy(text, "\0");

    // Set the initial properties of the monster.
    monster->texture = monsterTexture;       // Use the predefined texture for the monster.
    monster->isActive = false;               // Start with the monster not being active.
    monster->speed = 3.0;                    // Set the initial speed of the monster.

    // Set the dimensions of the player's foot, used for platform detection.
    player->PlayerFootRect.width = 50;
    player->PlayerFootRect.height = 15;

    // Set the starting position of the player.
    player->PlayerFootRect.x = 275;
    player->PlayerFootRect.y = 400;
    // Start with the player not moving.
    player->speed = 0;
    // Allow the player to jump from the start.
    player->canJump = true;
    // The player starts facing to the right.
    player->isFacingRight = true;

    // The player starts alive.
    player->isDead = false;

    player->isJet = false; 

    player->isHat = false; 

    // Set the player's textures for when they face right and left.
    player->playerRightTexture = RightTexture;
    player->playerLeftTexture = LeftTexture;

    // Set the camera's focus on the player.
    camera->target.x = player->PlayerFootRect.x;
    camera->target.y = player->PlayerFootRect.y;
    // The camera does not rotate.
    camera->rotation = 0.0f;
    // Set the camera's zoom level to normal.
    camera->zoom = 1.0f;

    // Create the initial platforms for the game.
    RandomPlatformGenerator();
}

// Update player's position and state based on user input and collisions
void UpdatePlayer(Player* player, Platform* platforms, int numPlatforms)
{
    // Check for left and right key presses to move the player horizontally.
    if (IsKeyDown(KEY_LEFT)) {
        player->PlayerFootRect.x -= PLAYER_HORIZONTAL_SPEED * deltaTime; // Move left
        player->isFacingRight = false; // Player faces left
    }
    if (IsKeyDown(KEY_RIGHT)) {
        player->PlayerFootRect.x += PLAYER_HORIZONTAL_SPEED * deltaTime; // Move right
        player->isFacingRight = true; // Player faces right
    }

    // Allow the player to jump if they are on a platform and able to jump.
    if (player->canJump) {
        if (player->lastPlatformType == spring) {
            PlaySound(springSound);
            player->speed = 2 * -PLAYER_JUMP_SPEED; // Jump higher from spring platform
            player->canJump = false; // Disable jumping until the player lands again
        }
        else if (player->lastPlatformType == red) {
            PlaySound(brokenSound);
            player->canJump = true; // Allow continuous jumping on red platforms
        }
        else if (player->lastPlatformType == normal || player->lastPlatformType == blue) {
            PlaySound(jumpSound);
            player->speed = -PLAYER_JUMP_SPEED; // Regular jump height
            player->canJump = false; // Disable jumping until landing
        }
    }

    // Allow the player to wrap around the screen horizontally.
    if (player->PlayerFootRect.x > GetScreenWidth() + 100) {
        player->PlayerFootRect.x = 40; // Wrap to the left side
    }
    if (player->PlayerFootRect.x < 0) {
        player->PlayerFootRect.x = GetScreenWidth() + 80; // Wrap to the right side
    }

    // Set up a secondary rectangle for collision detection with monsters.
    player->CollisionRect.x = player->PlayerFootRect.x;
    player->CollisionRect.y = player->PlayerFootRect.y - 80;
    player->CollisionRect.width = 70;
    player->CollisionRect.height = 100;

    if(player->isDead){
        if(player->isJet || player->isHat){
                PauseSound(jetSound);
            }
    }
}

void UpdateCameraEvenOutOnLanding(Camera2D* camera, Player* player, Platform* platform, int platformsLength, int width, int height)
{
    // Declare static variables to maintain their values between function calls.
    static float evenOutSpeed = 300; // The speed at which the camera adjusts to even out its position.
    static bool eveningOut = false;  // A flag to indicate whether the camera is in the process of evening out.
    static float evenOutTarget;      // The target vertical position for the camera to achieve when evening out.

    // Center the camera horizontally on the middle of the screen.
    camera->offset = (Vector2){ width / 2.0f, height / 2.0f };

    // If the player is in the upper half of the screen, adjust the camera to follow the player vertically.
    // if (player->PlayerFootRect.y <= height / 2) {
    //     camera->target.y = player->PlayerFootRect.y;
    // }
    if (player->PlayerFootRect.y <= ScreenHeight/2 ) {  // Assuming speedY is negative for upward movement
        camera->target.y = player->PlayerFootRect.y ;  // Center camera on player's y-position
        }

    // If the camera is evening out after a player landing,
    else if (eveningOut) {
        if (evenOutTarget > camera->target.y) {
            // Move the camera upwards to reach the even out target.
            camera->target.y += evenOutSpeed * deltaTime;
            // If the camera goes above the even out target, stop adjusting and lock the position.
            if (camera->target.y > evenOutTarget) {
                camera->target.y = evenOutTarget;
                eveningOut = false;
            }
        }
        else {
            // Move the camera downwards to reach the even out target.
            camera->target.y -= evenOutSpeed * deltaTime;
            // If the camera drops below the even out target, stop adjusting and lock the position.
            if (camera->target.y < evenOutTarget) {
                camera->target.y = evenOutTarget;
                eveningOut = false;
            }
        }
    }
}

void RandomPlatformGenerator()
{
    // Create platforms with random properties.
    for (int i = 0; i < PLATFORMCOUNT; i++)
    {
        // Generate a random position for each platform and decrease the y-axis for the next platform.
        Rectangle tempRandomRec = { GetRandomValue(0, 500), GeneratedPlatformYaxisValue -= 30, 55, 20 };
        // Choose a random type for the platform.
        int random = GetRandomValue(0, 1000);

        // Set initial properties: no hat or jetpack.
        platforms[i].isHat = false;
        platforms[i].isJet = false;

        // Determine platform type and appearance based on a random number.
        if (random < 550) {
            // Most common, normal platforms.
            platforms[i].platformTexture = normalTexture;
            platforms[i].type = normal;

            // Small chance for a platform to have a hat or a jetpack.
            if (random <= 10) {
                platforms[i].isHat = true; // 1% chance of having a hat.
            }
            else if (random > 10 && random < 20) {
                platforms[i].isJet = true; // 1% chance of having a jetpack.
            }
        }
        else if (random >= 550 && random < 750) {
            // Invisible platforms.
            platforms[i].platformTexture = blueTexture;
            platforms[i].type = invisible;
        }
        else if (random >= 750 && random < 800) {
            // Spring platforms that boost the player higher.
            platforms[i].platformTexture = springTexture;
            platforms[i].type = spring;
        }
        else if (random >= 800 && random < 900) {
            // Blue moving platforms.
            platforms[i].platformTexture = blueTexture;
            platforms[i].type = blue;
            platforms[i].speed = 4.0; // Moving speed for blue platforms.
        }
        else if (random >= 900 && random < 1000) {
            // Red platforms that break after being used.
            platforms[i].platformTexture = redTexture;
            platforms[i].type = red;
        }

        // Set the platform's rectangle properties.
        platforms[i].rect = tempRandomRec;
        platforms[i].isCrashed = false; // Initially, platforms are not crashed.
    }

    // Record the total number of platforms created.
    PlatformsLength = PLATFORMCOUNT;
}

void ExterminatePlatformBeyondScreenBorder(Platform* platform, Camera2D* camera) {
    int platformsLength = PLATFORMCOUNT; // Total number of platforms currently active
    float cameraBottom = camera->target.y + GetScreenHeight() / 2; // Calculate the bottom edge of the camera's view

    int i = 0; // Start checking from the first platform
    while (i < platformsLength) {
        // Check if the platform is below the bottom edge of the camera's view
        if (platform[i].rect.y > cameraBottom) {
            // Remove this platform by shifting all platforms above it one position down
            for (int j = i; j < platformsLength - 1; j++) {
                platform[j] = platform[j + 1];
            }
            platformsLength--; // Decrease the count of platforms since one is removed
        }
        else {
            i++; // Move to the next platform
        }
    }
}

void CheckForGameOver(Player* player, Camera2D* camera) {
    // Check if the player's falling speed is too high
    if (player->speed > 1000.f) {
        GameOver = true; // If so, the game ends
        PlaySound(normalFallingSound);

    }
}

void UpdateScore(Player* player, stats* gameStats) {
    // Check if the player is in the air and moving upward.
    if (!player->canJump && player->speed < 0) {
        // Calculate the score based on the player's current height above a baseline of 600 units.
        int score = (player->PlayerFootRect.y - 375) * -1;
        // Update the high score if this new score is higher than the previous high score.
        if (score > gameStats->score) {
            gameStats->score = score;
        }
    }
}

void updateBluePlatform() {
    // Loop through all platforms
    for (int i = 0; i < PLATFORMCOUNT; i++) {
        // If the platform is blue
        if (platforms[i].type == blue) {
            // If the platform reaches the screen edge, reverse its direction
            if (platforms[i].rect.x >= GetScreenWidth() || platforms[i].rect.x <= 30) {
                platforms[i].speed *= -1; // Change direction
            }
            // Move the platform horizontally
            platforms[i].rect.x += platforms[i].speed;
        }
    }
}

void drawGame() {
    // Draw the blue monster on the screen.
    DrawTexture(blueMonster.texture, blueMonster.rect.x, blueMonster.rect.y, RAYWHITE);

    // Loop through all platforms and draw them if they are not invisible.
    for (int i = 0; i < PLATFORMCOUNT; i++) {
        // Draw visible platforms.
        if (platforms[i].type != invisible) {
            DrawTexture(platforms[i].platformTexture, platforms[i].rect.x, platforms[i].rect.y - 15, WHITE);
        }
        // If a red platform has crashed, make it sink slowly.
        if (platforms[i].type == red && platforms[i].isCrashed == true) {
            platforms[i].rect.y += 7.0; // Move the platform down.
        }

        // Draw a hat on the platform if it has one and the player doesn't have a hat.
        if (platforms[i].isHat == true && player.isHat == false) {
            DrawTexture(hatTexture, platforms[i].rect.x, platforms[i].rect.y - 26, WHITE);
        }

        // Draw a jetpack on the platform if it has one and the player doesn't have a jetpack.
        if (platforms[i].isJet == true && player.isJet == false) {
            DrawTexture(jetTexture, platforms[i].rect.x, platforms[i].rect.y - 26, WHITE);
        }
    }

    // Draw the player's texture depending on which way they are facing.
    if (player.isFacingRight) {
        DrawTexture(player.playerRightTexture, player.PlayerFootRect.x, player.PlayerFootRect.y - 60, WHITE);
    }
    else {
        DrawTexture(player.playerLeftTexture, player.PlayerFootRect.x - 20, player.PlayerFootRect.y - 60, WHITE);
    }
}

void InitTextures() {
    hatTexture = LoadTexture("resources/hatlogo.png");
    RightWithHat = LoadTexture("resources/Doodleright.png");
    LeftWithHat = LoadTexture("resources/Doodlerleft.png");

    jetTexture = LoadTexture("resources/jetlogo.png");
    RightWithJet = LoadTexture("resources/jetRight.png");
    LeftWithJet = LoadTexture("resources/jetLeft.png");

    RightTexture = LoadTexture("resources/doodlejump-right.png");
    LeftTexture = LoadTexture("resources/doodlejump-left.png");
    deadTexture = LoadTexture("resources/doodlejump_dead.png");
    trophyTexture = LoadTexture("resources/trophy.png");

    normalTexture = LoadTexture("resources/platform.png");
    springTexture = LoadTexture("resources/spring.png");
    usedSpringTexture = LoadTexture("resources/spring2.png");
    blueTexture = LoadTexture("resources/blue.png");
    redTexture = LoadTexture("resources/red.png");
    redCrashedTexture = LoadTexture("resources/red2.png");

    monsterTexture = LoadTexture("resources/monster.png");
    deadMonsterTexture = LoadTexture("resources/deadmonster.png");
    backgroundTexture = LoadTexture("resources/background.png");

    enterTexture = LoadTexture("resources/enter.png");
    ninjaTexture = LoadTexture("resources/ninja.png");

    highscoresTexture = LoadTexture("resources/highscores.png");

    enterTexture = LoadTexture("resources/enter.png");
    ninjaTexture = LoadTexture("resources/ninja.png");
    highscoresTexture = LoadTexture("resources/highscores.png");
    playButton = LoadTexture("resources/play-button.png");
    playAgainButton = LoadTexture("resources/playagain.png");
    saveButton = LoadTexture("resources/save.png");
    menuButton = LoadTexture("resources/menu.png");
    ticketTexture = LoadTexture("resources/yeni.png");
}

void updateMonster(Monster* monster) {
    // Activate the monster if it is currently not active.
    if (!monster->isActive) {
        // Generate a new position for the monster randomly below the player's current position.
        Rectangle tempRandomRec = { GetRandomValue(0, 500), player.PlayerFootRect.y - GetRandomValue(2000, 3000), 140, 80 };
        monster->rect = tempRandomRec; // Assign this new position to the monster.
        monster->isActive = true; // Set the monster to active.
        monster->texture = monsterTexture; // Set the default texture for the monster.
        monster->isDead = false; // The monster starts alive.
    }

    // If the monster is already active, update its behavior.
    if (monster->isActive) {
        // Reverse the monster's direction if it reaches the screen edges.
        if (monster->rect.x >= GetScreenWidth() || monster->rect.x <= 0) {
            monster->speed *= -1; // Change the horizontal speed to the opposite.
        }
        // Update the monster's horizontal position based on its speed.
        monster->rect.x += monster->speed;
    }

    // Deactivate the monster if it moves too far below the player's position.
    if (monster->rect.y - player.PlayerFootRect.y > ScreenHeight/2) {
        monster->isActive = false;
    }

    // Adjust the hitbox for the monster's head for collision detection.
    monster->MonsterHeadRect.x = monster->rect.x + 20;
    monster->MonsterHeadRect.y = monster->rect.y;
    monster->MonsterHeadRect.width = monster->rect.width - 40;
    monster->MonsterHeadRect.height = monster->rect.height - 60;
}

void checkCollisionWMonster(Player* player, Monster* monster) {
    // Check for collisions between the player's and the monster's rectangles
    if (CheckCollisionRecs(monster->rect, player->CollisionRect)) {
        // If the player has a jetpack and collides with the monster
        if (player->isJet == true) {
            PlaySound(killMonsterSound); // Play the sound for defeating the monster
            PauseSound(jetSound);
            monster->isDead = true; // Mark the monster as dead
            monster->texture = deadMonsterTexture; // Change the monster's texture to indicate it is dead
            player->isJet = false; // Remove the jetpack from the player after use
        }
        // If the player collides with the monster's head while moving downward and is not already dead
        else if (CheckCollisionRecs(monster->MonsterHeadRect, player->PlayerFootRect) && player->speed > 0.0 && player->isDead == false) {
            PlaySound(killMonsterSound); // Play the sound for defeating the monster
            monster->isDead = true; // Mark the monster as dead
            player->canJump = true; // Allow the player to jump again
            monster->texture = deadMonsterTexture; // Change the monster's texture to indicate it is dead
        }
        // If none of the above conditions are met and the monster is alive
        else if (monster->isDead == false && !player->isDead) {
            PlaySound(ifMonsterKillsSound); // Play the sound for the monster killing the player
            player->isDead = true; // Mark the player as dead
        }
    }
}

void checkCollisionWithPlatforms(Player* player, Platform platforms[]) {
    int numPlatforms = PLATFORMCOUNT; // Total number of platforms to check
    int hasCollided = 0; // Indicates whether a collision has occurred

    // Loop through all platforms to check for collisions
    for (int i = 0; i < numPlatforms; i++) {
        Platform* currentPlatform = &platforms[i]; // Reference the current platform in the loop

        // Check if there is a collision while the player is falling
        if (CheckCollisionRecs(currentPlatform->rect, player->PlayerFootRect) && player->speed > 20.0 && !player->isDead) {
            // If the platform is neither red nor invisible, handle a normal collision
            if (currentPlatform->type != red && currentPlatform->type != invisible) {
                PlaySound(jumpSound);
                hasCollided = 1; // Mark that a collision has occurred
                player->speed = 0; // Reset player's falling speed
                player->PlayerFootRect.y = currentPlatform->rect.y; // Position player on top of the platform
                player->lastPlatformType = currentPlatform->type; // Record the type of platform
            }

            // Special handling for different types of platforms
            if (currentPlatform->type == red) {
                PlaySound(brokenSound);
                currentPlatform->platformTexture = redCrashedTexture; // Change to crashed texture
                currentPlatform->isCrashed = true; // Mark the platform as crashed
            }
            if (currentPlatform->type == spring) {
                PlaySound(springSound);
                currentPlatform->platformTexture = usedSpringTexture; // Change to used spring texture
                currentPlatform->isCrashed = true; // Mark the platform as used
            }

            // Assign special items to the player if available
            if (currentPlatform->isHat) {
                PlaySound(getHatSound);
                PlaySound(jetSound);
                player->isHat = true; // Give the player a hat
                gameStats.FirstTimeGetItem = gameStats.currentTime; // Record the time when the item was collected
            }
            if (currentPlatform->isJet) {
                PlaySound(getJetSound);
                PlaySound(jetSound);
                player->isJet = true; // Give the player a jetpack
                gameStats.FirstTimeGetItem = gameStats.currentTime; // Record the time when the item was collected
            }
        }
    }

    // Manage temporary power-ups: Hat and Jetpack
    if (player->isHat && gameStats.currentTime - gameStats.FirstTimeGetItem > 5.0) {
        player->isHat = false; // Remove the hat after 5 seconds
        PauseSound(jetSound);
    }
    if (player->isJet && gameStats.currentTime - gameStats.FirstTimeGetItem > 10.0) {
        player->isJet = false; // Remove the jetpack after 10 seconds
        PauseSound(jetSound);
    }

    // Apply gravity if no collision occurred, and manage player state if dead
    if (!player->isDead && !GameOver) {
        if (!hasCollided) {
            player->PlayerFootRect.y += player->speed * deltaTime; // Move player down
            if (!player->isHat && !player->isJet) {
                player->speed += GRAVITY * deltaTime; // Apply gravity to increase speed
            }
        }
        else {
            player->canJump = true; // Allow the player to jump again after landing
        }
    }
    else {
        // Handle player's movement and disable jumping if the player is dead
        player->canJump = false;
        player->PlayerFootRect.y += player->speed * deltaTime;
        player->speed += GRAVITY * deltaTime;
    }
}


void updateDoodleTexture(Player* player) {
    // Update the player's texture based on their current state.
    if (!player->isDead && !player->isHat && !player->isJet) {
        // If the player is alive and has no special items, use the normal textures.
        player->playerRightTexture = RightTexture;
        player->playerLeftTexture = LeftTexture;
    }
    else if (player->isDead) {
        // If the player is dead, change textures to indicate death.
        player->playerRightTexture = deadTexture;
        player->playerLeftTexture = deadTexture;
    }
    else if (player->isHat) {
        // If the player has a hat, change textures to show the player wearing a hat.
        player->playerRightTexture = RightWithHat;
        player->playerLeftTexture = LeftWithHat;
    }
    else if (player->isJet) {
        // If the player is using a jetpack, change textures to show the player with a jetpack.
        player->playerRightTexture = RightWithJet;
        player->playerLeftTexture = LeftWithJet;
    }
}

void saveScore(char text[], FILE* file, stats gameStats) {
    // Open the file for appending scores. This mode adds to the file without erasing existing data.
    file = fopen("resources/highScores.txt", "a+");

    // Check if the file opened successfully.
    if (file == NULL) {
        // If the file did not open, display an error message and exit the function.
        printf("File could not be opened\n");
        return;
    }

    // Write the player's name and score to the file in a formatted manner.
    fprintf(file, "%s %d\n", text, gameStats.score);

    // Always close the file after writing to ensure data is saved properly.
    fclose(file);
}

void sortAndWriteScores(const char* text, int points) {
    int count = 0;
    ScoreEntry entries[MAX_LINES];  // Assuming this is defined somewhere globally or passed in.

    // Open the file to read existing scores.
    FILE* file = fopen("resources/highScores.txt", "r+");
    if (file != NULL) {
        // Read existing entries from the file.
        while (fscanf(file, "%s %d\n", entries[count].text, &entries[count].points) == 2) {
            if (++count >= MAX_LINES) break;
        }
    }
    else {
        // If the file doesn't exist, open it for writing (this creates the file).
        file = fopen("resources/highScores.txt", "w");
        if (file == NULL) return; // If the file still can't be opened, exit the function.
    }

    // Add the new score to the list of entries.
    strcpy(entries[count].text, text);
    entries[count].points = points;
    count++;

    // Sort the scores.
    qsort(entries, count, sizeof(ScoreEntry), compare_scores);

    // Rewind the file to start writing from the beginning.
    rewind(file);

    // Write the sorted scores back to the file.
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d\n", entries[i].text, entries[i].points);
    }

    // Close the file.
    fclose(file);
}

void getTop10() {
    // Open the high scores file for reading.
    FILE* file2 = fopen("resources/highScores.txt", "r");
    if (file2 == NULL) {
        perror("Failed to open file"); // Print an error message if the file cannot be opened.
        return; // Exit the function if file opening fails.
    }

    char line[50]; // Buffer to hold each line from the file.
    int i = 0; // Counter to track the number of entries read.
    while (fgets(line, sizeof(line), file2) && i < 10) {
        // Try to extract a name and score from each line of the file.
        if (sscanf(line, "%50[^\n0123456789] %d", array[i], &point[i]) != 2) {
            printf("Error reading line %d\n", i + 1); // Print an error message if parsing fails.
            break; // Stop reading if there is a formatting error.
        }
        i++; // Increment the counter after a successful read.
    }

    fclose(file2); // Always close the file once done to avoid resource leaks.
}

int compare_scores(const void* a, const void* b) {
    // Convert the generic void pointers to specific ScoreEntry pointers.
    ScoreEntry* entryA = (ScoreEntry*)a;
    ScoreEntry* entryB = (ScoreEntry*)b;

    // Return the difference between the scores of entryB and entryA.
    // This result determines their order when sorting:
    // If entryB's score is higher, it will come before entryA, sorting the scores in descending order.
    return (entryB->points - entryA->points);
}

void saveGUI() {
    // Check if the save GUI should be visible
    if (saveGuiVisible) {
        // Draw the save button on the GUI
        DrawTexture(saveButton, 170, 350, RAYWHITE);
        // Draw a rectangle around the save area for visual emphasis
        // Display text asking for the player's nickname
        DrawText("nick_name: ", 90, 305, 20, RED);
        // Check if the save button is pressed or if the Enter key is pressed
        if (CheckCollisionPointRec(mousePosition, saveRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ENTER)) {
            // Hide the save GUI elements after interaction
            saveGuiVisible = false;

            // Play button sound
            PlaySound(buttonSound);

            // Save the score and show the nickname that was entered
            sortAndWriteScores(text, gameStats.score);
        }

        // Display a text box for the player to enter their nickname
        GuiTextBox((Rectangle) { GetScreenWidth() / 2 - 50, 300, 100, 30 }, text, 256, true);
    }
    else {
        // If the GUI is not visible, display a "Saved!" message
        DrawText("Saved!", 200, 350, 35, MAROON);
    }
}

void InitSound() {
    brokenSound = LoadSound("sounds/broken.mp3");
    getHatSound = LoadSound("sounds/gethat.mp3");
    getJetSound = LoadSound("sounds/getjet.mp3");
    hatSound = LoadSound("sounds/hat.mp3");
    jetSound = LoadSound("sounds/jet.mp3");
    jumpSound = LoadSound("sounds/jump.mp3");
    jumpOnMonsterSound = LoadSound("sounds/jumponmonster.mp3");
    killMonsterSound = LoadSound("sounds/killmonster.mp3");
    springSound = LoadSound("sounds/spring.mp3");
    ifMonsterKillsSound = LoadSound("sounds/ifmonsterkills.mp3");
    normalFallingSound = LoadSound("sounds/normalfalling.mp3");
    buttonSound = LoadSound("sounds/click-button.mp3");
}
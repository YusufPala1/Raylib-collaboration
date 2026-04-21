#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"


int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;
    
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");
    InitAudioDevice();   

    

    Sound hoverSound = LoadSound("SoundEffects\\HoverSound.mp3");
    Sound ClickSound = LoadSound("SoundEffects\\drop_004.mp3");
    Sound UnClickSound = LoadSound("SoundEffects\\drop_002.mp3");
    Music BackGroundMusic = AddMusic("Music\\Snowman.mp3");
    
    SetSoundVolume(hoverSound, 0.1f);
    SetSoundVolume(ClickSound,1);
    SetSoundVolume(UnClickSound,1);
    SetMusicVolume(BackGroundMusic, 0.5f);

    float MessageTimer = 10.0f;

    float gameAreaHeight = screenHeight * 0.65f;
    float padding = 0.15f;

    float usableWidth = screenWidth * (1.0f - padding);
    float usableHeight = gameAreaHeight * (1.0f - padding);

    float hexRadiusX = usableWidth / (COLS * 1.8f);
    float hexRadiusY = usableHeight / (ROWS * 1.5f);
    float hexRadius = (hexRadiusX < hexRadiusY ? hexRadiusX : hexRadiusY);

    float hexSpacingX = hexRadius * 1.65f;
    float hexSpacingY = hexRadius * 1.4f;

    GridCell platform[ROWS][COLS];
    
    Color GridColor = (Color){235, 235, 235, 255};

    float gridWidth = COLS * hexSpacingX;
    float gridHeight = ROWS * hexSpacingY;

    float startX = (screenWidth - gridWidth) / 2.0f;
    float startY = ((gameAreaHeight - gridHeight) / 2.0f) + (screenHeight * 0.05f);
    

    InitGameGrid(platform, startX, startY, hexSpacingX, hexSpacingY, hexRadius);

    GridCell waitSlots[3];

    HexStack activeHexagons[3];

    InitWaitArea(waitSlots, activeHexagons, screenWidth, screenHeight, hexRadius);
    int hoverX = -1;
    int hoverY = -1;    
    
    SetTargetFPS(60);   
    
    int lastHoveredX = -1;
    int lastHoveredY = -1;

    int selectedSlotIndex = -1;
    float thickness = 5.0f; 

    Vector2 PlayIconPos={5,905};
    Vector2 PauseIconPos={35,905};

    Color playColor = GRAY;
    Color pauseColor = GRAY;

    Texture2D PlayIcon= LoadIcon("icons\\play4.png",35,35);
    Texture2D PauseIcon= LoadIcon("icons\\pause4.png",35,35);
    bool IsMusicPlay = false;

    Rectangle PlayIconBounds = {
        PlayIconPos.x,
        PlayIconPos.y,
        (float)PlayIcon.width,
        (float)PlayIcon.height
    };
    Rectangle PauseIconBounds = {
        PauseIconPos.x,
        PauseIconPos.y,
        (float)PauseIcon.width,
        (float)PauseIcon.height
    };

    while (!WindowShouldClose())
    {
        UpdateHoveredCell(platform,hexRadius,&hoverX,&hoverY);

        UpdateMusicStream(BackGroundMusic);
        
        PlayPause(&playColor,&pauseColor,IsMusicPlay,PlayIconBounds,PauseIconBounds,BackGroundMusic);

        CheckSelectWaitSlots(waitSlots,activeHexagons,&selectedSlotIndex,thickness);

        BeginDrawing();
            
            ClearBackground(LIGHTGRAY);

            DrawTexture(PlayIcon,5,905,playColor);

            DrawTexture(PauseIcon,42,905,pauseColor);

            CheckGridClick(platform,hoverX,hoverY,&MessageTimer);

            UpdateCellColors(platform,hoverX,hoverY,GridColor);

            TimedMessage("This place is already occupied!",RED,25,50,50,3.0f,&MessageTimer);
            
            DrawGameGrid(platform);

            DrawWaitArea(waitSlots, activeHexagons,&selectedSlotIndex,thickness);

            DrawCircleToSelect(waitSlots,activeHexagons,thickness);
            
            HandleHoverSound(platform, hexRadius, &lastHoveredX, &lastHoveredY, hoverSound);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

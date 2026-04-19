#include "raylib.h"
#include "ourLibrary.h"

int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");
    InitAudioDevice();   
    
    Sound hoverSound = AddSound("audio\\hover.wav.mp3");
    Music BackGroundMusic = AddMusic("audio\\Snowman.mp3");
    
    SetSoundVolume(hoverSound, 0.075f);
    SetMusicVolume(BackGroundMusic, 0.5f);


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

    Vector2 PlayIconPos={5,905};
    Vector2 PauseIconPos={35,905};

    Color playColor = GRAY;
    Color pauseColor =GRAY;

    Texture2D PlayIcon= LoadIcon("icon\\play.png",40,40);
    Texture2D PauseIcon= LoadIcon("icon\\pause.png",40,40);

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

        BeginDrawing();
       
        ClearBackground(LIGHTGRAY);

        DrawTexture(PlayIcon,5,905,playColor);

        DrawTexture(PauseIcon,35,905,pauseColor);

        CheckClicked(platform,&hoverX,&hoverY,hexRadius);
        
        UpdateCellColors(platform,hoverX,hoverY,GridColor);
        
        DrawGameGrid(platform);

        DrawWaitArea(waitSlots, activeHexagons);
        
        HandleHoverSound(platform, hexRadius, &lastHoveredX, &lastHoveredY, hoverSound);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}


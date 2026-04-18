#include "raylib.h"
#include "ourLibrary.h"

int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");

    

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
    
    while (!WindowShouldClose())
    {
        UpdateHoveredCell(platform,hexRadius,&hoverX,&hoverY);

        BeginDrawing();

        ClearBackground(LIGHTGRAY);

        CheckClicked(platform,&hoverX,&hoverY,hexRadius);
        
        UpdateCellColors(platform,hoverX,hoverY,GridColor);
        
        DrawGameGrid(platform);

        DrawWaitArea(waitSlots, activeHexagons);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}



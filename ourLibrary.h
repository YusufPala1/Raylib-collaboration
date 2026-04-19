#ifndef OURLIBRARY_H
#define OURLIBRARY_H

#include "raylib.h"

#define ROWS 6
#define COLS 6

// Struct Tanımlamalarımız
typedef struct {
    Vector2 position;
    float radius;
    Color color;
    bool isSelected;
} GridCell;

typedef struct {
    bool isActive;
    Color color;
    Vector2 offset;
} HexStack;


// Fonksiyon Prototipleri (Sadece isimleri ve parametreleri, süslü parantez yok!)
void InitGameGrid(GridCell platform[ROWS][COLS], float startX, float startY, float hexSpacingX, float hexSpacingY, float hexRadius);
void InitWaitArea(GridCell waitSlots[], HexStack activeHexagons[], float screenWidth, float screenHeight, float hexRadius);
void DrawGameGrid(GridCell platform[ROWS][COLS]);
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[]);
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY);
void UpdateCellColors(GridCell platform[ROWS][COLS], int hoverX, int hoverY, Color defaultColor);
void CheckClicked(GridCell platform[ROWS][COLS], int *outHoverX, int *outHoverY,float radius);
void HandleHoverSound(GridCell platform[ROWS][COLS], float radius, int *lastX, int *lastY, Sound hoverSound);
Texture2D LoadIcon(const char* FileName, int width, int height);
Music AddMusic(const char* FileName);
Sound AddSound(const char* FileName);
void PlayPause(Color *playColor,Color *pauseColor,bool IsMusicPlay,Rectangle PlayIconBounds,Rectangle PauseIconBounds,Music music);

#endif

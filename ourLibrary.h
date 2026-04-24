#ifndef OURLIBRARY_H
#define OURLIBRARY_H

#include "raylib.h"

#define SLOTS 3
#define ROWS 5
#define COLS 5

// Struct Tanımlamalarımız
typedef struct {
    Vector2 position;
    float radius;
    Color color;
    bool isSelected;
    bool isActive; 
    int stackSize;
} GridCell;

typedef struct {
    bool isActive;
    Color color;
    Vector2 offset;
    bool isSelected;
    int stackSize;
} HexStack;


// Fonksiyon Prototipleri (Sadece isimleri ve parametreleri, süslü parantez yok!)
void InitGameGrid(GridCell platform[ROWS][COLS], float startX, float startY, float hexSpacingX, float hexSpacingY, float hexRadius);
void InitWaitArea(GridCell waitSlots[], HexStack activeHexagons[], float screenWidth, float screenHeight, float hexRadius);
void RefillWaitSlots(HexStack activeHexagons[],float hexRadius);
void DrawGameGrid(GridCell platform[ROWS][COLS],  Texture2D hexIcon,float thickness,bool* IsHGNIconSelected);
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[],Texture2D hexIcon,int *selectedSlotIndex,float thickness,bool* IsHGNIconSelected);
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY);
void UpdateCellColors(GridCell platform[ROWS][COLS], int hoverX, int hoverY, Color defaultColor,float thickness);
void HandleHoverSound(GridCell platform[ROWS][COLS], float radius, int *lastX, int *lastY, Sound hoverSound);
void PlayPause(Color *playColor,Color *pauseColor,bool IsMusicPlay,Rectangle PlayIconBounds,Rectangle PauseIconBounds,Music music);
void TimedMessage(const char *Message,Color MessageColor,int FontSize,int PosX,int PosY,float Time,float *MessageTimer);
void CheckGridClick(GridCell platform[ROWS][COLS], int outHoverX, int outHoverY, float *MessageTimer, HexStack activeHexagons[], int *selectedSlotIndex);
void CheckSelectWaitSlots(GridCell waitSlots[],HexStack activeHexagons[],int* selectedSlotIndex,float thickness);
void DrawCircleToSelect(GridCell waitSlots[],HexStack activeHexagons[],float thickness);
void HandleDragAndDrop(GridCell waitSlots[], HexStack activeHexagons[], GridCell platform[ROWS][COLS], int *selectedSlotIndex, float thickness, int hoverX, int hoverY, float *MessageTimer);
void CheckIconClickUI(Rectangle iconRec,bool *IsUIMenuOpen,bool *IsIconSelected);
void refreshGame(GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* IsREFIconSelected);
void VolumeOnOff(Rectangle RefreshIcon,bool* IsSNDIconSelected,Music music,float *MusicVolume);
bool CheckMenuStatus(Rectangle settingsBtnBounds,bool *isMenuOpen);
Texture2D LoadIcon(const char* FileName, int width, int height);
Music AddMusic(const char* FileName);

#endif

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
void DrawGameGrid(GridCell platform[ROWS][COLS],  Texture2D hexIcon,float thickness,bool* isHGNIconSelected);
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[],Texture2D hexIcon,int *selectedSlotIndex,float thickness,bool* isHGNIconSelected);
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY);
void UpdateCellColors(GridCell platform[ROWS][COLS], int hoverX, int hoverY, Color defaultColor);
void HandleHoverSound(GridCell platform[ROWS][COLS], float radius, int *lastX, int *lastY, Sound hoverSound);
void PlayPause(Color *playColor,Color *pauseColor,bool* isMusicPlay,Rectangle PlayIconBounds,Rectangle PauseIconBounds);
void TimedMessage(const char *Message,Color MessageColor,int FontSize,int PosX,int PosY,float Time,float *MessageTimer);
void CheckGridClick(GridCell platform[ROWS][COLS], int outHoverX, int outHoverY, float *MessageTimer, HexStack activeHexagons[], int *selectedSlotIndex);
void CheckSelectWaitSlots(GridCell waitSlots[],HexStack activeHexagons[],int* selectedSlotIndex,float thickness);
void DrawCircleToSelect(GridCell waitSlots[],HexStack activeHexagons[],float thickness);
void HandleDragAndDrop(GridCell waitSlots[], HexStack activeHexagons[], GridCell platform[ROWS][COLS], int *selectedSlotIndex, float thickness, int hoverX, int hoverY, float *MessageTimer,Sound holdSound,Sound releaseSound);
void CheckIconClickUI(Rectangle iconRec,bool *isUIMenuOpen,bool *IsIconSelected);
void refreshGame(GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* isREFIconSelected,Sound refreshGameSound);
void VolumeOnOff(Rectangle RefreshIcon,bool* isSNDIconSelected,Music music,float *MusicVolume);
void DrawDayCycle(bool isMorning,Texture2D MoonIcon,Texture2D SunIcon,Rectangle dayCycleBtnBounds);
void PlayDayCycle(bool isMorning,bool prevState,Sound morningSound,Sound nightSound);
bool DayCycle(bool* isMorning,Rectangle moonBtnBounds,float* MessageTimerD);
bool CheckMenuStatus(Rectangle settingsBtnBounds,bool *isMenuOpen,Sound settingsOpenSound,Sound settingsCloseSound);
Texture2D LoadIcon(const char* FileName, int width, int height);
Music AddMusic(const char* FileName);

#endif

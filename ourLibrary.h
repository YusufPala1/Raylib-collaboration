#ifndef OURLIBRARY_H
#define OURLIBRARY_H

#include "raylib.h"

#define SLOTS 3
#define ROWS 5
#define COLS 5

#define MAX_FLYING_HEX 50
#define MAX_FLOATING_TEXT 50

#define SCORES_PER_PAGE 10
#define MAX_TOTAL_SCORES 100

// Struct Tanımlamalarımız
typedef enum {
    STATE_NAME_INPUT, // Oyun artık isim girme ekranıyla başlayacak
    STATE_MAIN_MENU,
    STATE_GAME,
    STATE_HIGHSCORE, // Yüksek Skor ekranı
    STATE_LEVEL_SELECTION,
    STATE_GAME_OVER  
} GameState;
typedef struct {
    bool levelJustSelected,isGameOver,isGameOverRetry,isMusicPlay,isHGNIconSelected,isPREIconSelected,isSNDIconSelected,isREFIconSelected,isMorning,PrevDayState,pageSwitch,isMenuOpen,prevDayState; 
}GameFlags;
typedef struct
{
    Color GridColor,ScoreColor,barColor,playColor,pauseColor;
}GameColors;

typedef struct{
    Texture2D refreshIcon,nightBG,morningBG,settingsIcon,SoundIcon,previousIcon,hexagonnumberIcon,falsehexagonnumberIcon,MuteIcon,SunIcon,MoonIcon,diamondIcon,swordIcon,heartIcon,lightningIcon,skullIcon,fireIcon,levelMapIcon,gameOverIcon,homeIcon,retryIcon, LevelSelectionPage,level1,level2,level3,level4,level5,hexLock,ScoreListIcon,ScoreList_1_st,ScoreList_2_nd,ScoreList_3_rd,MusicOff,MusicOn,MenuExitIcon,hexaIcon,PlayIcon,PauseIcon;
    Sound mergeSound,hoverSound,holdSound,releaseSound,settingsOpenSound, settingsCloseSound,refreshGameSound,morningSound,nightSound,errorSound,RIPSound;
    Music BackGroundMusic;
    Shader blurShader;
    RenderTexture2D target;
    GameFlags flags;
    GameColors _Colors;
    
}GameAssets;

// --- YENİ: İSİM VE SKOR YAPISI ---
typedef struct {
    char name[16]; // 15 Karakter + 1 bitiş (\0) karakteri için!
    int score;
} PlayerScore;

typedef struct {
    Vector2 position;
    int value;
    float lifetime;
    float maxLifetime;
    bool isActive;
} FloatingText;

typedef struct {
    Vector2 startPos;
    Vector2 targetPos;
    Vector2 currentPos;
    Color color;
    float progress;   
    float delay;     
    bool isActive;
    int targetY;
    int targetX;
} FlyingHex;

typedef struct {
    Vector2 position;
    Vector2 basePosition;
    float radius;
    Color color[50];
    bool isSelected;
    bool isActive; 
    bool isAvailable;
    int stackSize;
    bool isLocked;
    int lockCounter;
} GridCell;

typedef struct {
    bool isActive;
    Color color[50];
    Vector2 offset;
    bool isSelected;
    int stackSize;
} HexStack;
// Fonksiyon Prototipleri (Sadece isimleri ve parametreleri, süslü parantez yok!)
void LoadGameAssets(GameAssets *ast);
void UnloadGameAssets(GameAssets *ast);
void DrawMainMenu(GameAssets *ast,GameState *currentState,GridCell platform[ROWS][COLS],HexStack activeHexagons[],int *score);
void InitGameGrid(GameAssets* ast,GridCell platform[ROWS][COLS],float startX, float startY, float hexSpacingX, float hexSpacingY, float hexRadius);
void InitWaitArea(GridCell waitSlots[], HexStack activeHexagons[], float screenWidth, float screenHeight, float hexRadius);
void RefillWaitSlots(HexStack activeHexagons[],float hexRadius);
void DrawGameGrid(GameAssets *ast,GridCell platform[ROWS][COLS], float thickness);
void DrawWaitArea(GameAssets* ast,GridCell waitSlots[], HexStack activeHexagons[], int *selectedSlotIndex, float thickness);
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY);
void UpdateCellColors(GameAssets* ast,GridCell platform[ROWS][COLS], int hoverX, int hoverY);
void HandleHoverSound(GameAssets* ast,GridCell platform[ROWS][COLS],int hoverX,int hoverY, int *lastX, int *lastY);
void SetColorAccDayCycle(GameAssets* ast,Rectangle PlayIconBounds,Rectangle PauseIconBounds);
void TimedMessage(GameAssets *ast,const char *Message,int FontSize,int PosX,int PosY,float Time,float *MessageTimer);
void CheckGridClick(GridCell platform[ROWS][COLS], int outHoverX, int outHoverY, float *MessageTimer, HexStack activeHexagons[], int *selectedSlotIndex);
void CheckSelectWaitSlots(GridCell waitSlots[],HexStack activeHexagons[],int* selectedSlotIndex,float thickness);
void DrawCircleToSelect(GridCell waitSlots[],HexStack activeHexagons[],float thickness);
void HandleDragAndDrop(GameAssets* ast,GridCell waitSlots[], HexStack activeHexagons[], GridCell platform[ROWS][COLS], int *selectedSlotIndex, float thickness, int hoverX, int hoverY, float *MessageTimer,FlyingHex flyingHexes[],int* score);
void CheckIconClickUI(GameAssets* ast,Rectangle iconRec,bool* isIconSelected);
void refreshGame(GameAssets* ast,GridCell platform[ROWS][COLS],HexStack activeHexagons[],int* score);
void SetTheme(GameAssets* ast,GridCell platform[ROWS][COLS]);
void DrawDayCycle(GameAssets* ast,Rectangle dayCycleBtnBounds);
void PlayDayCycle(GameAssets* ast);
bool DayCycle(GameAssets *ast,Rectangle moonBtnBounds,float* timer);
bool CheckMenuStatus(GameAssets* ast,Rectangle WholeMenuBounds,Rectangle settingsBtnBounds);
bool isGridFull(GridCell platform[ROWS][COLS]);
int GetBalancedStackSize();
void UpdateGameMusic(GameAssets* ast);
void HandleMenuButtonClicks(GameAssets *ast,Rectangle previousBtnBounds, Rectangle soundBtnBounds, Rectangle refreshBtnBounds, Rectangle hexagonnumberBtnBounds,Rectangle MusicOnOffbtnBounds);
void DrawMenuUI(GameAssets* ast,Rectangle MusicOnOffBtnBounds, Rectangle settingsBtnBounds, Rectangle previousBtnBounds, Rectangle refreshBtnBounds, Rectangle soundBtnBounds, Rectangle hexagonnumberBtnBounds);
void UpdateWaitSlotsCell(GridCell waitSlots[]);
Texture2D LoadIcon(const char* FileName, int width, int height);
Music AddMusic(const char* FileName);
Color GetRandomColor();
void GetHexNeighbors(int y, int x, int neighbors[6][2]);
void MergeBlocks(GridCell platform[ROWS][COLS], int y, int x,FlyingHex flyingHexes[],float thickness);
void UpdateAndDrawFlyingHexes(GameAssets* ast,FlyingHex flyingHexes[], GridCell platform[ROWS][COLS], float thickness, int* score);
void TriggerMergeAnimation(GridCell platform[ROWS][COLS], int sourceY, int sourceX, int targetY, int targetX, FlyingHex flyingHexes[], float thickness);
void ReturnMenu(GameAssets* ast,Rectangle previousIcon,GameState* currentState);
void SetSoundsVolume(GameAssets* ast);
void SetMusicsVolume(GameAssets* ast);
void GameOverScreen(GameAssets* ast,GameState *currentState, FlyingHex flyingHexes[], int score);
void StartGameAgainGO(GameAssets* ast,GameState *currentState,GridCell platform[ROWS][COLS],HexStack activeHexagons[],int* score,float *scoreBarValue, float *targetScoreValue);
void ResetGame(GameAssets* ast,GridCell platform[ROWS][COLS], HexStack activeHexagons[], int *score,float *scoreBarValue, float *targetScoreValue);
void LevelSelection(GameAssets* ast,GridCell platform[ROWS][COLS],GameState *currentState, int *selectedLevel);
void SaveScore(const char* name, int score);
void LoadHighScores(PlayerScore highScores[], int maxScores);
void DrawNameInputScreen(GameState *currentState, char *playerName, int *letterCount);
void DrawHighScoreScreen(GameAssets* ast,GameState *currentState, PlayerScore highScores[], int maxScores);
void LoadLevelFromFile(GridCell platform[ROWS][COLS], const char* filename);
void DrawScoreBar(GameAssets *ast,float value, float maxValue, int x, int y, int width, int height);
void IncreaseScoreBar(GameAssets *ast,float* scoreBarValue,float maxScoreBar,float speed,int score);
#endif

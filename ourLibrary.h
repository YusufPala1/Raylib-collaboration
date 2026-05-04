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

void DrawMainMenu(GameState *currentState,Texture2D MenuExitIcon,Texture2D levelMapIcon,Texture2D ScoreListIcon ,GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* PageSwitch,int *score,bool *isGameOver,Music* BackGroundMusic);
void InitGameGrid(GridCell platform[ROWS][COLS],bool* isMorning, float startX, float startY, float hexSpacingX, float hexSpacingY, float hexRadius);
void InitWaitArea(GridCell waitSlots[], HexStack activeHexagons[], float screenWidth, float screenHeight, float hexRadius);
void RefillWaitSlots(HexStack activeHexagons[],float hexRadius);
void DrawGameGrid(GridCell platform[ROWS][COLS],  Texture2D hexIcon,float thickness,bool isMorning,bool* isHGNIconSelected,Texture2D swordIcon,Texture2D heartIcon,Texture2D lightningIcon,Texture2D fireIcon,Texture2D diamondIcon,Texture2D skullIcon,Texture2D hexLock);
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[],Texture2D hexIcon,int *selectedSlotIndex,float thickness,bool* isHGNIconSelected, Texture2D swordIcon,Texture2D heartIcon,Texture2D lightningIcon,Texture2D fireIcon,Texture2D diamondIcon,Texture2D skullIcon);
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY);
void UpdateCellColors(GridCell platform[ROWS][COLS], int hoverX, int hoverY, Color defaultColor,bool isMorning);
void HandleHoverSound(GridCell platform[ROWS][COLS],int hoverX, int hoverY,int *lastX, int *lastY,Sound hoverSound);
void SetColorAccDayCycle(Color *playColor,Color *pauseColor,Color *ScoreColor,bool* isMusicPlay,Rectangle PlayIconBounds,Rectangle PauseIconBounds,bool isMorning,Color* GridColor);
void TimedMessage(const char *Message,Color MessageColor,int FontSize,int PosX,int PosY,float Time,float *MessageTimer);
void CheckGridClick(GridCell platform[ROWS][COLS], int outHoverX, int outHoverY, float *MessageTimer, HexStack activeHexagons[], int *selectedSlotIndex);
void CheckSelectWaitSlots(GridCell waitSlots[],HexStack activeHexagons[],int* selectedSlotIndex,float thickness);
void DrawCircleToSelect(GridCell waitSlots[],HexStack activeHexagons[],float thickness);
void HandleDragAndDrop(GridCell waitSlots[], HexStack activeHexagons[], GridCell platform[ROWS][COLS], int *selectedSlotIndex, float thickness, int hoverX, int hoverY, float *MessageTimer,Sound holdSound,Sound releaseSound,Sound errorSound,FlyingHex flyingHexes[],int* score);
void CheckIconClickUI(Rectangle iconRec,bool *isUIMenuOpen,bool *IsIconSelected);
void refreshGame(GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* isREFIconSelected,Sound refreshGameSound,int* score);
void SetTheme(GridCell platform[ROWS][COLS],bool isMorning,Texture2D morningBG,Texture2D nightBG);
void DrawDayCycle(bool isMorning,Texture2D MoonIcon,Texture2D SunIcon,Rectangle dayCycleBtnBounds);
void PlayDayCycle(bool isMorning,bool prevState,Sound morningSound,Sound nightSound);
bool DayCycle(bool* isMorning,Rectangle moonBtnBounds,float* timer);
bool CheckMenuStatus(Rectangle WholeMenuBounds,Rectangle settingsBtnBounds,bool *isMenuOpen,Sound settingsOpenSound,Sound settingsCloseSound,bool isGameOver);
bool isGridFull(GridCell platform[ROWS][COLS]);
int GetBalancedStackSize();
void UpdateGameMusic(Music BackGroundMusic, bool MenuOpen, bool MusicPlay);
void HandleMenuButtonClicks(bool *MenuOpen, Rectangle previousBtnBounds, bool *isPREIconSelected, Rectangle soundBtnBounds, bool *isSNDIconSelected, Rectangle refreshBtnBounds, bool *isREFIconSelected, Rectangle hexagonnumberBtnBounds, bool *isHGNIconSelected,Rectangle MusicOnOffbtnBounds,bool *isMusicPlay);
void DrawMenuUI(bool MenuOpen,bool isMusicPlay,Texture2D MusicOn,Texture2D MusicOff, Texture2D settingsIcon,Rectangle MusicOnOffBtnBounds, Rectangle settingsBtnBounds, Texture2D previousIcon, Rectangle previousBtnBounds, Texture2D refreshIcon, Rectangle refreshBtnBounds, Texture2D SoundIcon, Texture2D MuteIcon, Rectangle soundBtnBounds, bool isSNDIconSelected, Texture2D hexagonnumberIcon, Texture2D falsehexagonnumberIcon, Rectangle hexagonnumberBtnBounds, bool isHGNIconSelected);
void UpdateWaitSlotsCell(GridCell waitSlots[]);
Texture2D LoadIcon(const char* FileName, int width, int height);
Music AddMusic(const char* FileName);
Color GetRandomColor();
void GetHexNeighbors(int y, int x, int neighbors[6][2]);
void MergeBlocks(GridCell platform[ROWS][COLS], int y, int x,FlyingHex flyingHexes[],float thickness);
void UpdateAndDrawFlyingHexes(FlyingHex flyingHexes[], GridCell platform[ROWS][COLS], Texture2D hexIcon, Sound mergeSound, float thickness,int* score, float timeSinceLastMove);
void TriggerMergeAnimation(GridCell platform[ROWS][COLS], int sourceY, int sourceX, int targetY, int targetX, FlyingHex flyingHexes[], float thickness);
void ReturnMenu(Rectangle previousIcon,GameState* currentState);
void SetSoundsVolume(bool isSNDIconSelected,Sound RIPSound,Sound mergeSound,Sound hoverSound,Sound holdSound,Sound releaseSound,Sound settingsCloseSound,Sound settingsOpenSound,Sound refreshGameSound,Sound morningSound,Sound nightSound,Sound errorSound);
void SetMusicsVolume(bool isMusicPlay,Music BackGroundMusic);


void GameOverScreen(GameState *currentState,FlyingHex flyingHexes[],int score,bool* isGameOverRetry,bool* isMusicPlay,bool isGameOver, Shader blurShader, RenderTexture2D target,Texture2D gameOverIcon,Sound RIPSound, Texture2D homeIcon, Texture2D retryIcon);
void StartGameAgainGO(GameState *currentState,GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* isGameOverRetry,bool* isGameOver,int* score,Music* BackGroundMusic,float *scoreBarValue, float *targetScoreValue);
void ResetGame(GridCell platform[ROWS][COLS], HexStack activeHexagons[], int *score, bool *isGameOver, Music* BackGroundMusic,float *scoreBarValue, float *targetScoreValue);
void LevelSelection(GridCell platform[ROWS][COLS],bool* PageSwitch,Texture2D LevelSelectionPage,Texture2D previousIcon,GameState *currentState, int *selectedLevel, bool *levelJustSelected,Texture2D level1,Texture2D level2,Texture2D level3,Texture2D level4,Texture2D level5);


void SaveScore(const char* name, int score);
void LoadHighScores(PlayerScore highScores[], int maxScores);
void DrawNameInputScreen(GameState *currentState, char *playerName, int *letterCount);
void DrawHighScoreScreen(GameState *currentState, PlayerScore highScores[], int maxScores,Texture2D previousIcon,Texture2D ScoreList_1_st,Texture2D ScoreList_2_nd,Texture2D ScoreList_3_rd);
void LoadLevelFromFile(GridCell platform[ROWS][COLS], const char* filename);
void DrawScoreBar(float value, float maxValue, int x, int y, int width, int height, Color color);
void IncreaseScoreBar(float* scoreBarValue,float maxScoreBar,float speed,Color* barColor,int score);
#endif

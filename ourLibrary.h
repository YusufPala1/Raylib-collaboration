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
typedef struct 
{
    float MessageTimer,MessageTimerD,gameAreaHeight,padding,scoreBarValue,targetScoreValue,maxScoreBar,speed,usableWidth,usableHeight,hexRadiusX,hexRadiusY,hexRadius,hexSpacingX,hexSpacingY,gridWidth,gridHeight,startX,startY,thickness,timeSinceLastMove,TotalPlayTime,displayScoreCoin,displayTotalCoin,displayTimeCoin;
}GameFloats;
typedef struct 
{
    int screenWidth,screenHeight,selectedLevel,score,hoverX,hoverY,lastHoveredX,lastHoveredY,selectedSlotIndex,ScoreCoin,TimeCoin,TotalCoin,displayScoreCoin;
}GameIntegers;

typedef struct {
    bool levelJustSelected,isGameOver,isGameOverRetry,isMusicPlay,isHGNIconSelected,isPREIconSelected,isSNDIconSelected,isREFIconSelected,isMorning,PrevDayState,pageSwitch,isMenuOpen,prevDayState,firstEnter; 
}GameFlags;
typedef struct
{
    Color GridColor,ScoreColor,barColor,playColor,pauseColor;
}GameColors;
typedef struct
{
    Font Font1,Font2,Font3,Font4,Font5;
}GameFonts;

typedef struct{
    Texture2D CoinIcon,PanelPlayIcon,refreshIcon,nightBG,morningBG,settingsIcon,SoundIcon,previousIcon,hexagonnumberIcon,falsehexagonnumberIcon,MuteIcon,SunIcon,MoonIcon,diamondIcon,swordIcon,heartIcon,lightningIcon,skullIcon,fireIcon,levelMapIcon,gameOverIcon,homeIcon,retryIcon, LevelSelectionPage,level1,level2,level3,level4,level5,hexLock,ScoreListIcon,ScoreList_1_st,ScoreList_2_nd,ScoreList_3_rd,MusicOff,MusicOn,MenuExitIcon,hexaIcon,PlayIcon,PauseIcon;
    Sound coinSound,mergeSound,hoverSound,holdSound,releaseSound,settingsOpenSound, settingsCloseSound,refreshGameSound,morningSound,nightSound,errorSound,RIPSound;
    Music BackGroundMusic;
    Shader blurShader;
    RenderTexture2D target;
    GameFlags flags;
    GameColors _Colors;
    GameFloats _floats;
    GameIntegers _integers;
    GameFonts _Fonts;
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
void DrawMainMenu(GameAssets *ast,GameState *currentState,GridCell platform[ROWS][COLS],HexStack activeHexagons[]);
void InitGameGrid(GameAssets* ast,GridCell platform[ROWS][COLS]);
void InitWaitArea(GameAssets* ast,GridCell waitSlots[], HexStack activeHexagons[]);
void RefillWaitSlots(GameAssets* ast,HexStack activeHexagons[]);
void DrawGameGrid(GameAssets *ast,GridCell platform[ROWS][COLS]);
void DrawWaitArea(GameAssets* ast,GridCell waitSlots[], HexStack activeHexagons[]);
void UpdateHoveredCell(GameAssets* ast,GridCell platform[ROWS][COLS]);
void UpdateCellColors(GameAssets* ast,GridCell platform[ROWS][COLS]);
void HandleHoverSound(GameAssets* ast,GridCell platform[ROWS][COLS]);
void SetColorAccDayCycle(GameAssets* ast,Rectangle PlayIconBounds,Rectangle PauseIconBounds);
void TimedMessage(GameAssets *ast, int PosX, int PosY, int FontSize, float Time, const char *Message);
void CheckGridClick(GameAssets* ast,GridCell platform[ROWS][COLS], HexStack activeHexagons[]);
void CheckSelectWaitSlots(GameAssets* ast, GridCell waitSlots[],HexStack activeHexagons[]); // ast eklendi
void DrawCircleToSelect(GameAssets* ast,GridCell waitSlots[], HexStack activeHexagons[]);
void HandleDragAndDrop(GameAssets* ast,GridCell waitSlots[], HexStack activeHexagons[], GridCell platform[ROWS][COLS],FlyingHex flyingHexes[]);
void CheckIconClickUI(GameAssets* ast,Rectangle iconRec,bool* isIconSelected);
void refreshGame(GameAssets* ast,GridCell platform[ROWS][COLS],HexStack activeHexagons[]);
void SetTheme(GameAssets* ast,GridCell platform[ROWS][COLS]);
void DrawDayCycle(GameAssets* ast,Rectangle dayCycleBtnBounds);
void PlayDayCycle(GameAssets* ast);
bool DayCycle(GameAssets *ast,Rectangle moonBtnBounds);
bool CheckMenuStatus(GameAssets* ast,Rectangle WholeMenuBounds,Rectangle settingsBtnBounds);
bool isGridFull(GridCell platform[ROWS][COLS]);
int GetBalancedStackSize();
void UpdateGameMusic(GameAssets* ast);
void HandleMenuButtonClicks(GameAssets *ast,Rectangle previousBtnBounds, Rectangle soundBtnBounds, Rectangle refreshBtnBounds, Rectangle hexagonnumberBtnBounds,Rectangle MusicOnOffbtnBounds);
void DrawMenuUI(GameAssets* ast,Rectangle MusicOnOffBtnBounds, Rectangle settingsBtnBounds, Rectangle previousBtnBounds, Rectangle refreshBtnBounds, Rectangle soundBtnBounds, Rectangle hexagonnumberBtnBounds);
void UpdateWaitSlotsCell(GridCell waitSlots[]);
Texture2D LoadIcon(const char* FileName,int Width,int Height);
Music AddMusic(const char* FileName);
Color GetRandomColor();

// KRİTİK DÜZELTMELER: Patlama ve Komşu bulma işlemleri X ve Y bilmek ZORUNDA
void GetHexNeighbors(int y, int x, int neighbors[6][2]); 
void MergeBlocks(GridCell platform[ROWS][COLS], int y, int x, FlyingHex flyingHexes[], float thickness);
void TriggerMergeAnimation(GridCell platform[ROWS][COLS], int sourceY, int sourceX, int targetY, int targetX, FlyingHex flyingHexes[], float thickness);
void UpdateAndDrawFlyingHexes(GameAssets* ast,FlyingHex flyingHexes[], GridCell platform[ROWS][COLS]);

void ReturnMenu(GameAssets* ast,Rectangle previousIcon,GameState* currentState);
void SetSoundsVolume(GameAssets* ast);
void SetMusicsVolume(GameAssets* ast);
void GameOverScreen(GameAssets* ast,GameState *currentState, FlyingHex flyingHexes[]);
void StartGameAgainGO(GameAssets* ast,GameState *currentState,GridCell platform[ROWS][COLS],HexStack activeHexagons[]);
void ResetGame(GameAssets* ast, HexStack activeHexagons[]);
void ReLoadGame(GameAssets* ast,GridCell platform[ROWS][COLS]);
void LevelSelection(GameAssets* ast,GridCell platform[ROWS][COLS],GameState *currentState);
void SaveScore(GameAssets* ast,const char* name);
void LoadHighScores(PlayerScore highScores[],int maxScores); // Parametreler düzeltildi
void DrawNameInputScreen(GameState *currentState, char *playerName,int* letterCount);
void DrawHighScoreScreen(GameAssets* ast,GameState *currentState, PlayerScore highScores[],int maxScores);
void LoadLevelFromFile(GridCell platform[ROWS][COLS], const char* filename);

// Bar parametreleri geri getirildi
// ourLibrary.h içine bunu yapıştır:
void DrawScoreBar(GameAssets *ast, float value, float maxValue, int x, int y, int width, int height);
void IncreaseScoreBar(GameAssets *ast);
#endif

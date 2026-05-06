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
    int screenWidth,screenHeight,selectedLevel,score,hoverX,hoverY,lastHoveredX,lastHoveredY,selectedSlotIndex,ScoreCoin,TimeCoin,TotalCoin,displayScoreCoin,letterCount;
}GameIntegers;

typedef struct {
    bool levelJustSelected,isGameOver,isGameOverRetry,isMusicPlay,isHGNIconSelected,isPREIconSelected,isSNDIconSelected,isREFIconSelected,isMorning,PrevDayState,pageSwitch,isMenuOpen,prevDayState,firstEnter; 
}GameFlags;
typedef struct
{
    Color GridColor,ScoreColor,barColor,playColor,pauseColor,homeBtnColor,retryBtnColor;
}GameColors;
typedef struct
{
    Font Font1,Font2,Font3,Font4,Font5;
}GameFonts;
typedef struct{
Rectangle settingsBtnBounds,MusicOnOffBtnBounds,soundBtnBounds,previousBtnBounds,refreshBtnBounds,hexagonnumberBtnBounds,WholeMenuBounds,dayCylceBtnBounds,PlayIconBounds,PauseIconBounds,Panel,homeBtn,retryBtn;
}GameRectangles;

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

typedef struct {
    char name[16]; // 15 Karakter + 1 bitiş (\0) karakteri için!
    int score;
} PlayerScore;

typedef struct {
    GridCell platform[ROWS][COLS];
    GridCell waitSlots[3];
    HexStack activeHexagons[3];
    FlyingHex flyingHexes[MAX_FLYING_HEX];
    char playerName[17];
    PlayerScore highScores[MAX_TOTAL_SCORES];
    GameState currentState;
} GameWorld;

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
    GameRectangles _rectangles;
    GameWorld world;
}GameAssets;

typedef struct {
    Vector2 position;
    int value;
    float lifetime;
    float maxLifetime;
    bool isActive;
} FloatingText;


// Fonksiyon Prototipleri (Sadece isimleri ve parametreleri, süslü parantez yok!)
void LoadGameAssets(GameAssets *ast);
void UnloadGameAssets(GameAssets *ast);
void DrawMainMenu(GameAssets *ast,GameState *currentState);
void InitGameGrid(GameAssets* ast);
void InitWaitArea(GameAssets* ast);
void RefillWaitSlots(GameAssets* ast);
void DrawGameGrid(GameAssets *ast);
void DrawWaitArea(GameAssets* ast);
void UpdateHoveredCell(GameAssets* ast);
void UpdateCellColors(GameAssets* ast);
void HandleHoverSound(GameAssets* ast);
void SetColorAccDayCycle(GameAssets* ast);
void TimedMessage(GameAssets *ast, int PosX, int PosY, int FontSize, float Time, const char *Message);
void CheckGridClick(GameAssets* ast,GridCell platform[ROWS][COLS], HexStack activeHexagons[]);
void CheckSelectWaitSlots(GameAssets* ast, GridCell waitSlots[],HexStack activeHexagons[]); // ast eklendi
void DrawCircleToSelect(GameAssets* ast);
void HandleDragAndDrop(GameAssets* ast);
void CheckIconClickUI(GameAssets* ast,Rectangle iconRec,bool* isIconSelected);
void refreshGame(GameAssets* ast);
void SetTheme(GameAssets* ast);
void DrawDayCycle(GameAssets* ast);
void PlayDayCycle(GameAssets* ast);
bool DayCycle(GameAssets *ast);
bool CheckMenuStatus(GameAssets* ast);
bool isGridFull(GameAssets* ast);
int GetBalancedStackSize();
void UpdateGameMusic(GameAssets* ast);
void HandleMenuButtonClicks(GameAssets *ast);
void DrawMenuUI(GameAssets* ast);
void UpdateWaitSlotsCell(GameAssets* ast);
Texture2D LoadIcon(const char* FileName,int Width,int Height);
Music AddMusic(const char* FileName);
Color GetRandomColor();

// KRİTİK DÜZELTMELER: Patlama ve Komşu bulma işlemleri X ve Y bilmek ZORUNDA
void GetHexNeighbors(int y, int x, int neighbors[6][2]); 
void MergeBlocks(GridCell platform[ROWS][COLS], int y, int x, FlyingHex flyingHexes[], float thickness);
void TriggerMergeAnimation(GridCell platform[ROWS][COLS], int sourceY, int sourceX, int targetY, int targetX, FlyingHex flyingHexes[], float thickness);
void UpdateAndDrawFlyingHexes(GameAssets* ast);

void ReturnMenu(GameAssets* ast,GameState* currentState);
void SetSoundsVolume(GameAssets* ast);
void SetMusicsVolume(GameAssets* ast);
void GameOverScreen(GameAssets* ast,GameState* currentState);
void StartGameAgainGO(GameAssets* ast,GameState *currentState);
void ResetGame(GameAssets* ast);
void ReLoadGame(GameAssets* ast);
void LevelSelection(GameAssets* ast,GameState *currentState);
void SaveScore(GameAssets* ast);
void LoadHighScores(PlayerScore highScores[],int maxScores); // Parametreler düzeltildi
void DrawNameInputScreen(GameAssets* ast,GameState *currentState);
void DrawHighScoreScreen(GameAssets* ast,GameState *currentState,int maxScores);
void LoadLevelFromFile(GridCell platform[ROWS][COLS], const char* filename);

// Bar parametreleri geri getirildi
// ourLibrary.h içine bunu yapıştır:
void DrawScoreBar(GameAssets *ast, float value, float maxValue, int x, int y, int width, int height);
void IncreaseScoreBar(GameAssets *ast);
void CoinPanel(GameAssets* ast,int PanelPosX,int PanelPosY);


void UpdateGameState(GameAssets* ast);
void DrawGameState(GameAssets* ast);

#endif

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
    STATE_START_SCREEN,
    STATE_NAME_INPUT,
    STATE_MAIN_MENU,
    STATE_GAME,
    STATE_HIGHSCORE,
    STATE_LEVEL_SELECTION,
    STATE_GAME_OVER,
    STATE_GAME_WIN
} GameState;

typedef struct 
{
    float comboTimer,virtualScreenHeight,virtualScreenWidth,circleColorRadius,MessageTimer,MessageTimerD,gameAreaHeight,padding,scoreBarValue,
    targetScoreValue,maxScoreBar,speed,usableWidth,usableHeight,hexRadiusX,hexRadiusY,hexRadius,hexSpacingX,hexSpacingY,gridWidth,gridHeight,startX,
    startY,thickness,timeSinceLastMove,TotalPlayTime,displayScoreCoin,displayTotalCoin,displayTimeCoin,reviveAlpha,progress;
}GameFloats;
typedef struct 
{
    int lastComboX,lastComboY ,value,comboCount,previousState,spentCoins,unlockedLevel,CCJPrice,MJPrice,DJPrice,totalStack,savedCoins,targetHexCount,targetLockCount,brokenHexCount,
    brokenLockCount,moveSourceY,moveSourceX,CoinWidth,CoinHeight,screenWidth,screenHeight,selectedLevel,score,hoverX,hoverY,lastHoveredX,
    lastHoveredY,selectedSlotIndex,ScoreCoin,TimeCoin,TotalCoin,displayScoreCoin,letterCount,reviveEffectState;
}GameIntegers;

typedef struct {
    bool isComboActionGoingOn,isMoveSourceSelected,isCCJSelected,isMJSelected,isDJSelected,panelReady,levelJustSelected,isGameOver,isGameOverRetry,
    isMusicPlay,isHGNIconSelected,isPREIconSelected,isSNDIconSelected,isREFIconSelected,isMorning,PrevDayState,pageSwitch,isMenuOpen,prevDayState,
    firstEnter; 
}GameFlags;
typedef struct
{
    Color MoneyLockPriceColor,CCJCoinTextColor,MJCoinTextColor,DJCoinTextColor,JokerSelection,GridColor,ScoreColor,barColor,playColor,pauseColor;
}GameColors;
typedef struct
{
    Font Font4;
}GameFonts;
typedef struct{
Rectangle renderRec,WholeScreenBounds,MoveJokerBounds,ChangeColorJokerBounds,DestroyJokerBounds,settingsBtnBounds,MusicOnOffBtnBounds,soundBtnBounds,
previousBtnBounds,refreshBtnBounds,hexagonnumberBtnBounds,WholeMenuBounds,dayCylceBtnBounds,PlayIconBounds,PauseIconBounds,Panel,homeBtn,retryBtn,
MenuExitIconBounds,ScoreListBounds,MenuLevelIconBounds;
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
    bool isMoneyLocked;
    int LockPrice;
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
    int coins;
    int unlockedLevel; //  Oyuncunun açtığı son level
} PlayerScore;


typedef struct {
    Vector2 position;
    int value;
    float lifetime;
    float maxLifetime;
    bool isActive;
    Color color; // (Yazının/İkonun Rengi)
    bool isCoin; // (Altın mı yoksa Altıgen mi olduğunu ayırt eder)
    char text[32];
    bool isText;
} FloatingText;


typedef struct {
    GridCell platform[ROWS][COLS];
    GridCell waitSlots[3];
    HexStack activeHexagons[3];
    FlyingHex flyingHexes[MAX_FLYING_HEX];
    FloatingText floatingTexts[MAX_FLOATING_TEXT]; // <--- BUNU YENİ EKLEDİK
    char playerName[17];
    PlayerScore highScores[MAX_TOTAL_SCORES];
    GameState currentState;
} GameWorld;

typedef struct{ 
    Texture2D ScoreBarHexagon,Owlet,character,bee,WinIcon,hexLockUI,brush,blankBrush,yellowBrush,grayBrush,redBrush,magentaBrush,blueBrush,greenBrush,DestroyJoker,
    ChangeColorJoker,MoveJoker,CoinIcon,PanelPlayIcon,refreshIcon,nightBG,morningBG,settingsIcon,SoundIcon,previousIcon,hexagonnumberIcon,
    falsehexagonnumberIcon,MuteIcon,SunIcon,MoonIcon,diamondIcon,swordIcon,heartIcon,lightningIcon,skullIcon,fireIcon,levelMapIcon,gameOverIcon,
    homeIcon,retryIcon, LevelSelectionPage,level1,level2,level3,level4,level5,hexLock,ScoreListIcon,ScoreList_1_st,ScoreList_2_nd,ScoreList_3_rd,
    MusicOff,MusicOn,MenuExitIcon,hexaIcon,PlayIcon,PauseIcon;

    Sound paintSound,colorExists,coinSound,mergeSound,hoverSound,holdSound,releaseSound,settingsOpenSound, settingsCloseSound,refreshGameSound,
    morningSound,nightSound,errorSound,RIPSound;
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




// Fonksiyon Prototipleri (Sadece isimleri ve parametreleri, süslü parantez yok!)
void LoadGameAssets(GameAssets *ast);
void UnloadGameAssets(GameAssets *ast);
Vector2 GetVirtualMousePosition(GameAssets* ast);
void DrawMainMenu(GameAssets *ast);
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

//Patlama ve Komşu bulma işlemleri X ve Y bilmek ZORUNDA
void GetHexNeighbors(int y, int x, int neighbors[6][2]); 
void MergeBlocks(GameAssets* ast, int y, int x);
void TriggerMergeAnimation(GameAssets* ast, int sourceY, int sourceX, int targetY, int targetX);
void UpdateAndDrawFlyingHexes(GameAssets* ast);

void Return(GameAssets* ast);
void SetSoundsVolume(GameAssets* ast);
void SetMusicsVolume(GameAssets* ast);
void GameOverScreen(GameAssets* ast);
void StartGameAgainGO(GameAssets* ast);
void ResetGame(GameAssets* ast);
void ReLoadGame(GameAssets* ast);
void LevelSelection(GameAssets* ast);
void SaveScore(GameAssets* ast);
void LoadHighScores(PlayerScore highScores[] ); // Parametreler düzeltildi
void DrawNameInputScreen(GameAssets* ast);
void DrawStartScreen(GameAssets *ast);
void DrawHighScoreScreen(GameAssets* ast);
void LoadLevelFromFile(GameAssets* ast,GridCell platform[ROWS][COLS], const char* filename);

// ourLibrary.h içine bunu yapıştır:
void DrawScoreBar(GameAssets *ast, float value, float maxValue, int x, int y, int width, int height);
void IncreaseScoreBar(GameAssets *ast);
void CoinPanel(GameAssets* ast,int PanelPosX,int PanelPosY);
void DrawJoker(GameAssets* ast);
void ResetJoker(GameAssets* ast);
void DestroyJokerUse(GameAssets* ast);
void UpdateMoveJokerLogic(GameAssets* ast);
void DrawMoveJokerGhost(GameAssets* ast);
void ColorPaletteUse(GameAssets* ast);
void DrawColorPalette(GameAssets* ast);
void UpdateGameState(GameAssets* ast);
void DrawCoinHUD(GameAssets* ast);
void GameWinScreen(GameAssets* ast);
void DrawGameState(GameAssets* ast);
void DrawCoinHUD(GameAssets* ast);
void OpenCellWithMoney(GameAssets* ast);
void JumpIdle(GameAssets* ast,int posX,int posY);
void MoveIdle(GameAssets* ast,int posX,int posY);
void SaveCoinsOnly(GameAssets* ast);
void TriggerFloatingText(GameAssets* ast, Vector2 pos, int amount, Color color, bool isCoin);
void TriggerFloatingMessage(GameAssets* ast,Vector2 pos,const char* message, Color color);
void UpdateAndDrawFloatingTexts(GameAssets* ast);
void ComboMaker(GameAssets* ast);
void DrawFloatingMessages(GameAssets* ast);
void DestroyRandomHexagons(GameAssets *ast,int count);
void DrawPlayerNameHUD(GameAssets* ast);
void UpdateRenderRectangle(GameAssets* ast);
void DrawLoadingScreen(float progress);

#endif

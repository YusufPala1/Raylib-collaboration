#ifndef OURLIBRARY_H
#define OURLIBRARY_H

#include "raylib.h"


//DEFINE
#define SLOTS 3
#define WAIT_SLOT_COUNT 3
#define ROWS 5
#define COLS 5
#define SCORES_PER_PAGE 10
#define MAX_PLAYER_NAME 16
#define MAX_TEXT_LENGTH 32
#define MAX_FLOATING_TEXT 50
#define MAX_STACK_SIZE 50
#define MAX_FLYING_HEX 100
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


//----FLOATS----
typedef struct 
{
    // Ekran & Arayüz
    float virtualScreenHeight, virtualScreenWidth;
    float gameAreaHeight, usableWidth, usableHeight, padding;
    
    // Altıgen Fiziği
    float hexRadiusX, hexRadiusY, hexRadius;
    float hexSpacingX, hexSpacingY, gridWidth, gridHeight;
    float startX, startY, thickness;
    
    // Zamanlayıcılar & Animasyonlar
    float comboTimer, MessageTimer, MessageTimerD, timeSinceLastMove, TotalPlayTime;
    float displayScoreCoin, displayTotalCoin, displayTimeCoin;
    float reviveAlpha, circleColorRadius;
    float scoreBarValue, targetScoreValue, maxScoreBar;
} GameFloats;

//----INTEGERS----
typedef struct 
{
    // Skor & Ekonomi
    int score, savedCoins, unlockedLevel;
    int ScoreCoin, TimeCoin, TotalCoin;
    int CCJPrice, MJPrice, DJPrice;
    
    // Oyun Mantığı
    int lastComboX, lastComboY, comboCount,totalStack;
    int targetHexCount, targetLockCount, brokenHexCount, brokenLockCount;
    int moveSourceY, moveSourceX;
    
    // Arayüz & Durum
    int screenWidth, screenHeight, selectedLevel, previousState;
    int hoverX, hoverY, lastHoveredX, lastHoveredY, selectedSlotIndex;
    int CoinWidth, CoinHeight, letterCount, reviveEffectState;
} GameIntegers;


//----BOOLS----
typedef struct {
    bool isComboActionGoingOn, isMoveSourceSelected;
    bool isCCJSelected, isMJSelected, isDJSelected;
    bool panelReady, levelJustSelected, isGameOver, isGameOverRetry;
    bool isMusicPlay, isHGNIconSelected, isPREIconSelected, isSNDIconSelected, isREFIconSelected;
    bool isMorning, prevDayState, pageSwitch, isMenuOpen, firstEnter;
} GameFlags;


//----COLORS----
typedef struct
{
    Color MoneyLockPriceColor, CCJCoinTextColor, MJCoinTextColor, DJCoinTextColor;
    Color JokerSelection, GridColor, ScoreColor, barColor, playColor, pauseColor;
} GameColors;

//----FONTS----
typedef struct
{
    Font Font4;
} GameFonts;


//----RECTANGLES----
typedef struct{
    Rectangle renderRec, WholeScreenBounds, WholeMenuBounds, Panel;
    Rectangle MoveJokerBounds, ChangeColorJokerBounds, DestroyJokerBounds;
    Rectangle settingsBtnBounds, MusicOnOffBtnBounds, soundBtnBounds, previousBtnBounds, refreshBtnBounds;
    Rectangle hexagonnumberBtnBounds, dayCylceBtnBounds, PlayIconBounds, PauseIconBounds;
    Rectangle homeBtn, retryBtn, MenuExitIconBounds, ScoreListBounds, MenuLevelIconBounds;
} GameRectangles;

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
    Color color[MAX_STACK_SIZE];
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
    Color color[MAX_STACK_SIZE];
    Vector2 offset;
    bool isSelected;
    int stackSize;
} HexStack;

typedef struct {
    char name[MAX_PLAYER_NAME+1]; // 16 Karakter + 1 bitiş (\0) karakteri için!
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
    char text[MAX_TEXT_LENGTH];
    bool isText;
} FloatingText;

//----GAME WORLD----
typedef struct {
    GridCell platform[ROWS][COLS];
    GridCell waitSlots[WAIT_SLOT_COUNT];
    HexStack activeHexagons[WAIT_SLOT_COUNT];
    FlyingHex flyingHexes[MAX_FLYING_HEX];
    FloatingText floatingTexts[MAX_FLOATING_TEXT];
    char playerName[MAX_PLAYER_NAME+1];
    PlayerScore highScores[MAX_TOTAL_SCORES];
    GameState currentState;
} GameWorld;

//---- GAME ASSETS----
typedef struct{ 
    Texture2D ScoreBarHexagon,Owlet,character,bee,WinIcon,hexLockUI,brush,blankBrush,yellowBrush,grayBrush,redBrush,magentaBrush,blueBrush,greenBrush,DestroyJoker,
    ChangeColorJoker,MoveJoker,CoinIcon,PanelPlayIcon,refreshIcon,nightBG,morningBG,settingsIcon,SoundIcon,previousIcon,hexagonnumberIcon,
    falsehexagonnumberIcon,MuteIcon,SunIcon,MoonIcon,diamondIcon,swordIcon,heartIcon,lightningIcon,skullIcon,fireIcon,levelMapIcon,gameOverIcon,
    homeIcon,retryIcon, LevelSelectionPage,level1,level2,level3,level4,level5,hexLock,ScoreListIcon,ScoreList_1_st,ScoreList_2_nd,ScoreList_3_rd,
    MusicOff,MusicOn,MenuExitIcon,hexaIcon,PlayIcon,PauseIcon;
    Sound  paintSound,colorExists,coinSound,mergeSound,hoverSound,holdSound,releaseSound,settingsOpenSound, settingsCloseSound,refreshGameSound,
    morningSound,nightSound,errorSound,RIPSound,sis;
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

//-------(Core & Memory)-------(Oyunun motorunu çalıştıran, RAM'e veri yükleyip silen ve ekranı ayarlayan temel sistemler.)
void InitializeGameSystem(void);
void LoadGameAssets(GameAssets *ast);
void UnloadGameAssets(GameAssets *ast);
void UpdateRenderRectangle(GameAssets* ast);

//-------(Game Loop & State)-------(Ekranlar arası geçişi sağlayan ve oyunun genel kurallarını sıfırlayan/güncelleyen ana şalterler.)
void UpdateGameState(GameAssets* ast);
void DrawGameState(GameAssets* ast);
void ResetGame(GameAssets* ast);
void ReLoadGame(GameAssets* ast);
void Return(GameAssets* ast);
void refreshGame(GameAssets* ast);

//-------(Screens & Views)-------(Oyuncunun gördüğü menüler, son ekranlar ve kullanıcı arayüzleri.)
void DrawLoadingScreen(float progress);
void DrawStartScreen(GameAssets *ast);
void DrawNameInputScreen(GameAssets* ast);
void DrawMainMenu(GameAssets *ast);
void LevelSelection(GameAssets* ast);
void DrawHighScoreScreen(GameAssets* ast);
void GameOverScreen(GameAssets* ast);
void StartGameAgainGO(GameAssets* ast);
void GameWinScreen(GameAssets* ast);

//-------(Grid & Board Mechanics)-------(Oyun alanının (5x5 Grid) oluşturulması, kilitlerin yönetimi ve dosya üzerinden harita yüklenmesi.)
void InitGameGrid(GameAssets* ast);
void DrawGameGrid(GameAssets *ast);
void LoadLevelFromFile(GameAssets* ast, GridCell platform[ROWS][COLS], const char* filename);
void UpdateCellColors(GameAssets* ast);
bool isGridFull(GameAssets* ast);
void OpenCellWithMoney(GameAssets* ast);

//-------(Interaction & Drag-Drop)-------(Farenin konumu, bekleyen taşların alınması ve grid'e yerleştirilmesi işlemleri.)
Vector2 GetVirtualMousePosition(GameAssets* ast);
void UpdateHoveredCell(GameAssets* ast);
void HandleDragAndDrop(GameAssets* ast);
void InitWaitArea(GameAssets* ast);
void DrawWaitArea(GameAssets* ast);
void RefillWaitSlots(GameAssets* ast);
void UpdateWaitSlotsCell(GameAssets* ast);
int GetBalancedStackSize();

//-------(Merge, Physics & Combo)-------(Altıgenlerin birbiriyle eşleşmesi, havaya fırlaması ve kombo çarpanlarının hesaplanması.)
void GetHexNeighbors(int y, int x, int neighbors[6][2]);
void MergeBlocks(GameAssets* ast, int y, int x);
void TriggerMergeAnimation(GameAssets* ast, int sourceY, int sourceX, int targetY, int targetX);
void UpdateAndDrawFlyingHexes(GameAssets* ast);
void ComboMaker(GameAssets* ast);
void DestroyRandomHexagons(GameAssets *ast, int count);

//-------(Jokers & Power-ups)-------(Oyuncunun satın alabildiği Z, X, C joker yetenekleri ve renk paleti mekanikleri.)
void DrawJoker(GameAssets* ast);
void ResetJoker(GameAssets* ast);
void DestroyJokerUse(GameAssets* ast);
void UpdateMoveJokerLogic(GameAssets* ast);
void DrawMoveJokerGhost(GameAssets* ast);
void ColorPaletteUse(GameAssets* ast);
void DrawColorPalette(GameAssets* ast);

//-------(UI & HUD)-------(Oyun içi paneller, barlar, butonlar ve canlı göstergeler.)
void DrawScoreBar(GameAssets *ast, float value, float maxValue, int x, int y, int width, int height);
void IncreaseScoreBar(GameAssets *ast);
void CoinPanel(GameAssets* ast, int PanelPosX, int PanelPosY);
void DrawCoinHUD(GameAssets* ast);
void DrawPlayerNameHUD(GameAssets* ast);
void DrawMenuUI(GameAssets* ast);
void HandleMenuButtonClicks(GameAssets *ast);
void CheckIconClickUI(GameAssets* ast, Rectangle iconRec, bool* isIconSelected);
bool CheckMenuStatus(GameAssets* ast);
void DrawCircleToSelect(GameAssets* ast);


//-------(VFX & Animations)-------(Karakter animasyonları, uçuşan puan yazıları, sabah/gece geçişleri ve uyarı mesajları.)
void TriggerFloatingText(GameAssets* ast, Vector2 pos, int amount, Color color, bool isCoin);
void TriggerFloatingMessage(GameAssets* ast, Vector2 pos, const char* message, Color color);
void UpdateAndDrawFloatingTexts(GameAssets* ast);
void TimedMessage(GameAssets *ast, int PosX, int PosY, int FontSize, float Time, const char *Message);
void JumpIdle(GameAssets* ast, int posX, int posY);
void MoveIdle(GameAssets* ast, int posX, int posY);
void SetColorAccDayCycle(GameAssets* ast);
void SetTheme(GameAssets* ast);
void DrawDayCycle(GameAssets* ast);
void PlayDayCycle(GameAssets* ast);
bool DayCycle(GameAssets *ast);

//-------(Audio & File Data)-------(Müzik yönetimi, ses efektleri ve skorların txt dosyasına şifrelenmesi/okunması.)
void SetSoundsVolume(GameAssets* ast);
void SetMusicsVolume(GameAssets* ast);
void UpdateGameMusic(GameAssets* ast);
void HandleHoverSound(GameAssets* ast);
Music AddMusic(const char* FileName);
void SaveScore(GameAssets* ast);
void LoadHighScores(PlayerScore highScores[]);
void SaveCoinsOnly(GameAssets* ast);
Texture2D LoadIcon(const char* FileName, int Width, int Height);
Color GetRandomColor();

#endif

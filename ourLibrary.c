#include "ourLibrary.h"
#include<math.h>
#include <string.h> // İsim kopyalamak için gerekli
#include <stdio.h>

void LoadGameAssets(GameAssets *ast){
    //-----------------------------WORLD-----------------------------
    ast->world.currentState=STATE_MAIN_MENU;
    ast->world.playerName[0] = '\0'; // Kullanıcının ismini tutacak dizi
    //-----------------------------INTEGERS-----------------------------
    ast->_integers.screenWidth = 1700;
    ast->_integers.screenHeight = 950;
    ast->_integers.selectedLevel = -1;
    ast->_integers.score = 0;
    ast->_integers.hoverX = -1;
    ast->_integers.hoverY = -1;    
    ast->_integers.lastHoveredX = -1;
    ast->_integers.lastHoveredY = -1;
    ast->_integers.selectedSlotIndex = -1;
    ast->_integers.ScoreCoin = 0;
    ast->_integers.TimeCoin = 0;
    ast->_integers.TotalCoin = ast->_integers.TimeCoin+ast->_integers.ScoreCoin;
    ast->_integers.letterCount = 0;


    //-----------------------------FLOATS-----------------------------
    ast->_floats.MessageTimer = 10.0f;
    ast->_floats.MessageTimerD = 10.0f;
    ast->_floats.gameAreaHeight = ast->_integers.screenHeight * 0.65f;
    ast->_floats.padding = 0.15f;
    ast->_floats.scoreBarValue = 0.0f;
    ast->_floats.targetScoreValue = 0.0f;
    ast->_floats.maxScoreBar = 100.0f;
    ast->_floats.speed = 5.0f;
    ast->_floats.usableWidth = ast->_integers.screenWidth * (1.0f - ast->_floats.padding);
    ast->_floats.usableHeight = ast->_floats.gameAreaHeight * (1.0f - ast->_floats.padding);
    ast->_floats.hexRadiusX = ast->_floats.usableWidth / (COLS * 2.5f);
    ast->_floats.hexRadiusY = ast->_floats.usableHeight / (ROWS * 2.2f);
    ast->_floats.hexRadius = (ast->_floats.hexRadiusX < ast->_floats.hexRadiusY ? ast->_floats.hexRadiusX : ast->_floats.hexRadiusY)*1.2; 
    ast->_floats.hexSpacingX = ast->_floats.hexRadius * 1.51f;
    ast->_floats.hexSpacingY = ast->_floats.hexRadius * 1.795f;
    ast->_floats.gridWidth = (COLS - 1) * ast->_floats.hexSpacingX;
    ast->_floats.gridHeight = (ROWS - 1) * ast->_floats.hexSpacingY + ast->_floats.hexSpacingY / 2.0f;
    ast->_floats.startX = (ast->_integers.screenWidth - ast->_floats.gridWidth) / 2.0f;
    ast->_floats.startY = (ast->_integers.screenHeight * 0.40f) - (ast->_floats.gridHeight / 2.0f);
    ast->_floats.thickness = 5.0f;
    ast->_floats.timeSinceLastMove = 0.0f;
    ast->_floats.TotalPlayTime = 0.0f;
    ast->_floats.displayScoreCoin = 0.0f;
    ast->_floats.displayTimeCoin = 0.0f;
    ast->_floats.displayTotalCoin = 0.0f;
    //-----------------------------TEXTURE2D-----------------------------
    ast-> MusicOff = LoadIcon("icon\\MusicOff.png",50,50);
    ast-> MusicOn = LoadIcon("icon\\MusicOn.png",50,50);
    ast-> MenuExitIcon = LoadIcon("icon\\ExitButton.png",130,130);
    ast-> nightBG = LoadTexture("icon\\nightBG.jpg");
    ast-> morningBG = LoadTexture("icon\\morningBG.jpg");
    ast-> settingsIcon = LoadIcon("icon\\SettingIcon.png",60,60);
    ast-> SoundIcon = LoadIcon("icon\\VolumeIcon.png",50,50);
    ast-> previousIcon = LoadIcon("icon\\previousIcon.png",50,50);
    ast-> refreshIcon = LoadIcon("icon\\refreshIcon.png",50,50);
    ast-> hexagonnumberIcon = LoadIcon("icon\\hexagonnumberIcon.png",50,50);
    ast-> falsehexagonnumberIcon = LoadIcon("icon\\falsehexagonnumberIcon.png",50,50);
    ast-> MuteIcon = LoadIcon("icon\\mute.png",50,50);
    ast-> SunIcon = LoadIcon("icon\\sun.png",50,50);
    ast-> MoonIcon = LoadIcon("icon\\half-moon.png",50,50);
    ast-> diamondIcon = LoadIcon("icon\\diamond.png",50,50);
    ast-> swordIcon = LoadIcon("icon\\sword.png",50,50);
    ast-> heartIcon = LoadIcon("icon\\heart.png",50,50);
    ast-> lightningIcon = LoadIcon("icon\\flash.png",50,50);
    ast-> skullIcon = LoadIcon("icon\\skull.png",50,50);
    ast-> fireIcon = LoadIcon("icon\\fire.png",50,50);
    ast-> levelMapIcon = LoadIcon("icon\\old-map.png",130,130);
    ast-> gameOverIcon = LoadIcon("icon\\grave.png",250,250);
    ast-> homeIcon = LoadIcon("icon\\home.png",75,75);
    ast-> retryIcon = LoadIcon("icon\\retry.png",75,75);
    ast-> LevelSelectionPage = LoadTexture("icon\\LevelSelectionPage2.png");
    ast-> level1 = LoadIcon("icon\\level1.png",130,130);
    ast-> level2 = LoadIcon("icon\\level2.png",130,130);
    ast-> level3 = LoadIcon("icon\\level3.png",130,130);
    ast-> level4 = LoadIcon("icon\\level4.png",130,130);
    ast-> level5 = LoadIcon("icon\\level5.png",130,130);
    ast-> hexLock = LoadIcon("icon\\hexlock.png",36,36);
    ast-> ScoreListIcon = LoadIcon("icon\\ScoreListIcon.png",130,130);
    ast-> ScoreList_1_st=LoadIcon("icon\\rank1.png",36,36);
    ast-> ScoreList_2_nd=LoadIcon("icon\\rank2.png",36,36);
    ast-> ScoreList_3_rd=LoadIcon("icon\\rank3.png",36,36);
    ast-> hexaIcon  = LoadIcon("icon\\3dhexagon.png", (int)(ast->_floats.hexRadius * 2.0f), (int)(ast->_floats.hexRadius * 1.8f));
    ast-> PlayIcon  = LoadIcon("icon\\play.png",36,36);
    ast-> PauseIcon = LoadIcon("icon\\pause.png",36,36);
    ast-> PanelPlayIcon = LoadIcon("icon\\PanelPlay.png",23,23);
    ast-> CoinIcon = LoadIcon("icon\\Coin.png",30,30);

    //-----------------------------SOUNDS-----------------------------
    ast-> mergeSound = LoadSound("SoundEffects\\mergeSound.mp3");
    ast-> hoverSound = LoadSound("SoundEffects\\HoverSound.mp3");
    ast-> holdSound = LoadSound("SoundEffects\\hold.wav");
    ast-> releaseSound = LoadSound("SoundEffects\\release.wav");
    ast-> settingsOpenSound = LoadSound("SoundEffects\\settingsOpen.wav");
    ast-> settingsCloseSound = LoadSound("SoundEffects\\settingsClose.wav");
    ast-> refreshGameSound = LoadSound("SoundEffects\\refreshGame.wav");
    ast-> morningSound = LoadSound("SoundEffects\\SunSoundEffect.mp3");
    ast-> nightSound = LoadSound("SoundEffects\\NightSoundEffect.wav");
    ast-> errorSound = LoadSound("SoundEffects\\Error.mp3");
    ast-> RIPSound = LoadSound("SoundEffects\\RIPSound.mp3");
    ast-> coinSound = LoadSound("SoundEffects\\CoinSound.wav");
    //-----------------------------MUSICS-----------------------------
    ast-> BackGroundMusic = AddMusic("Music\\Snowman.mp3");

    //-----------------------------RenderTexture2D-----------------------------
    ast-> target = LoadRenderTexture(ast->_integers.screenWidth,ast->_integers.screenHeight); 

    //-----------------------------SHADER-----------------------------
    ast-> blurShader = LoadShader(0, "resources\\blur.fs.txt");

    //-----------------------------BOOLEANS-----------------------------
    ast->flags.levelJustSelected = false;
    ast->flags.pageSwitch        = false;
    ast->flags.isGameOver        = false;
    ast->flags.isGameOverRetry   = false;
    ast->flags.isMenuOpen        = false;
    ast->flags.isMusicPlay       = true;
    ast->flags.isHGNIconSelected = false;
    ast->flags.isPREIconSelected = false;
    ast->flags.isSNDIconSelected = false;
    ast->flags.isREFIconSelected = false;
    ast->flags.isMorning         = true;
    ast->flags.prevDayState      = true;
    ast->flags.firstEnter        = true;
    //-----------------------------COLORS-----------------------------
    ast->_Colors.GridColor  = (Color){235, 235, 235, 255}; // Varsayılan açık gri
    ast->_Colors.ScoreColor = DARKBLUE;
    ast->_Colors.barColor   = RED;
    ast->_Colors.playColor  = ColorAlpha(DARKBLUE, 0.7f);
    ast->_Colors.pauseColor = GRAY;
    ast->_Colors.retryBtnColor = WHITE;
    ast->_Colors.homeBtnColor = WHITE;
    //-----------------------------FONTS-----------------------------
    ast->_Fonts.Font1 = LoadFont("Fonts\\Arcade Quest.ttf");
    ast->_Fonts.Font2 = LoadFont("Fonts\\Retroforge.ttf");
    ast->_Fonts.Font3 = LoadFont("Fonts\\Retrochips.otf");
    ast->_Fonts.Font4 = LoadFont("Fonts\\Russo_One.ttf");
    ast->_Fonts.Font5 = LoadFont("Fonts\\Ethnocentric-Regular.otf");

    //-----------------------------RECTANGLES-----------------------------
    Vector2 PlayIconPos = {5,905};
    Vector2 PauseIconPos= {45,905};
    ast->_rectangles.settingsBtnBounds = (Rectangle){ ast->_integers.screenWidth - 80, 30, 60, 60 };
    ast->_rectangles.MusicOnOffBtnBounds = (Rectangle){ast->_integers.screenWidth - 75, 100, 50, 50};
    ast->_rectangles.soundBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 160, 50, 50 }; 
    ast->_rectangles.previousBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 220, 50, 50 };  
    ast->_rectangles.refreshBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 280, 50, 50 };
    ast->_rectangles.hexagonnumberBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 340, 50, 50 };     
    ast->_rectangles.WholeMenuBounds = (Rectangle){ast->_integers.screenWidth-80, 100, 80, 300};
    ast->_rectangles.dayCylceBtnBounds = (Rectangle){ ast->_integers.screenWidth - 1670, 30, ast->MoonIcon.width,ast->MoonIcon.height };
    ast->_rectangles.PlayIconBounds =(Rectangle) {PlayIconPos.x,PlayIconPos.y,(float)ast->PlayIcon.width,(float)ast->PlayIcon.height};
    ast->_rectangles.PauseIconBounds = (Rectangle){PauseIconPos.x,PauseIconPos.y,(float)ast->PauseIcon.width,(float)ast->PauseIcon.height};
    ast->_rectangles.Panel = (Rectangle){GetScreenWidth()/2-300,GetScreenHeight()/2-75,600,350};
    ast->_rectangles.homeBtn = (Rectangle){ GetScreenWidth()/2 - 125, GetScreenHeight()-80, (float)ast->homeIcon.width, (float)ast->homeIcon.height };
    ast->_rectangles.retryBtn = (Rectangle){ GetScreenWidth()/2 + 105, GetScreenHeight()-78, (float)ast->retryIcon.width, (float)ast->retryIcon.height };
}
void UnloadGameAssets(GameAssets *ast){
    //ICON
    UnloadTexture(ast->PlayIcon);
    UnloadTexture(ast->PauseIcon);
    UnloadTexture(ast->settingsIcon);
    UnloadTexture(ast->previousIcon);
    UnloadTexture(ast->SoundIcon);
    UnloadTexture(ast->hexagonnumberIcon);
    UnloadTexture(ast->hexaIcon);
    UnloadTexture(ast->refreshIcon);
    UnloadTexture(ast->falsehexagonnumberIcon);
    UnloadTexture(ast->SunIcon);
    UnloadTexture(ast->MoonIcon);
    UnloadTexture(ast->swordIcon);
    UnloadTexture(ast->diamondIcon);
    UnloadTexture(ast->fireIcon);
    UnloadTexture(ast->skullIcon);
    UnloadTexture(ast->lightningIcon);
    UnloadTexture(ast->heartIcon);
    UnloadTexture(ast->MenuExitIcon);
    UnloadTexture(ast->levelMapIcon);
    UnloadTexture(ast->MusicOff);
    UnloadTexture(ast->MusicOn);
    UnloadTexture(ast->morningBG);    
    UnloadTexture(ast->nightBG);      
    UnloadTexture(ast->gameOverIcon); 
    UnloadTexture(ast->homeIcon); 
    UnloadTexture(ast->retryIcon); 
    UnloadTexture(ast->level1); 
    UnloadTexture(ast->level2); 
    UnloadTexture(ast->level3); 
    UnloadTexture(ast->level4); 
    UnloadTexture(ast->level5); 
    UnloadTexture(ast->LevelSelectionPage);
    UnloadTexture(ast->ScoreListIcon);
    UnloadTexture(ast->ScoreList_1_st);
    UnloadTexture(ast->ScoreList_2_nd);
    UnloadTexture(ast->ScoreList_3_rd);
    UnloadTexture(ast->hexLock);
    UnloadTexture(ast->CoinIcon);
    UnloadTexture(ast->PanelPlayIcon);
    //SOUND
    UnloadSound(ast->hoverSound);
    UnloadSound(ast->holdSound);
    UnloadSound(ast->releaseSound);
    UnloadSound(ast->settingsCloseSound);
    UnloadSound(ast->settingsOpenSound);
    UnloadSound(ast->refreshGameSound);
    UnloadSound(ast->morningSound);
    UnloadSound(ast->nightSound);
    UnloadSound(ast->errorSound);
    UnloadSound(ast->mergeSound);
    UnloadSound(ast->RIPSound);
    UnloadSound(ast->coinSound);
    //MUSIC
    UnloadMusicStream(ast->BackGroundMusic);
    //BLUR
    UnloadShader(ast->blurShader);
    UnloadRenderTexture(ast->target);
}
void DrawMainMenu(GameAssets *ast,GameState *currentState){
    int MenuScreenWidth=GetScreenWidth();
    int MenuScreenHeight=GetScreenHeight();
    Vector2 Mouse = GetMousePosition();
    const char* title = "HEXA SORT";
    int titleFont = 135;
    Color titleColor = RED;
    Rectangle MenuExitIconBounds = {MenuScreenWidth-700,MenuScreenHeight-575,130,130};
    Rectangle ScoreListBounds = {MenuScreenWidth-900,MenuScreenHeight-575,130,130};
    Rectangle MenuLevelIconBounds = {MenuScreenWidth-1100,MenuScreenHeight-575,130,130};
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText(title,MenuScreenWidth-1225,MenuScreenHeight-750,titleFont,titleColor);
        DrawTexture(ast->MenuExitIcon,MenuExitIconBounds.x,MenuExitIconBounds.y,WHITE);
        DrawTextEx(ast->_Fonts.Font4,"Exit",(Vector2){MenuExitIconBounds.x+MenuExitIconBounds.width-100,MenuExitIconBounds.y+MenuExitIconBounds.height+15},30,1.0f,BLACK);
        DrawTexture(ast->levelMapIcon,MenuLevelIconBounds.x,MenuLevelIconBounds.y,WHITE);
        DrawTextEx(ast->_Fonts.Font4,"Level Map",(Vector2){MenuExitIconBounds.x+MenuExitIconBounds.width-545,MenuExitIconBounds.y+MenuExitIconBounds.height+15},30,1.0f,BLACK);
        DrawTexture(ast->ScoreListIcon,ScoreListBounds.x,ScoreListBounds.y,WHITE);
        DrawTextEx(ast->_Fonts.Font4,"Score List",(Vector2){MenuExitIconBounds.x+MenuExitIconBounds.width-330,MenuExitIconBounds.y+MenuExitIconBounds.height+15},30,1.0f,BLACK);
    EndDrawing();
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(Mouse,MenuExitIconBounds)){
            CloseWindow();
        }
        else if(CheckCollisionPointRec(Mouse,MenuLevelIconBounds)){
            *currentState = STATE_LEVEL_SELECTION;
            ast->flags.pageSwitch = true;
        }
        else if(CheckCollisionPointRec(Mouse, ScoreListBounds)){
            *currentState = STATE_HIGHSCORE;
        }
    }
}
}
void TimedMessage(GameAssets *ast, int PosX, int PosY, int FontSize, float Time, const char *Message) {  
    if (ast->_floats.MessageTimer < Time) {
        DrawText(Message, PosX, PosY, FontSize, RED);
        ast->_floats.MessageTimer += GetFrameTime();
    }
}
void InitGameGrid(GameAssets* ast){
// GRID oluşturma
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            ast->world.platform[y][x].isAvailable = true;
            float xOffset = x * ast->_floats.hexSpacingX;
            float yOffset = y * ast->_floats.hexSpacingY;

             if (x % 2 != 0) {
                yOffset += ast->_floats.hexSpacingY / 2.0f;
            }
            

            ast->world.platform[y][x].position = (Vector2){ ast->_floats.startX + xOffset, ast->_floats.startY + yOffset };
            ast->world.platform[y][x].radius = ast->_floats.hexRadius;
            for (int i = 0; i < 10; i++){
                ast->world.platform[y][x].color[i] = (Color){235, 235, 235, 255};
            } 
            ast->world.platform[y][x].isSelected=false;
            // --- KRİTİK EKSİKLERİ BURAYA EKLİYORUZ ---
            ast->world.platform[y][x].isActive = false;   // 1. Başlangıçta tüm petekler BOŞ olmalı!
            ast->world.platform[y][x].stackSize = 0;      // 2. Başlangıçta hiçbir petekte katman (yığın) olmamalı!
           
            
           
        }
    }
}
void InitWaitArea(GameAssets* ast) {
    
    // WAIT SLOTS (Sabit kalıyor)
    float waitSlotGap = ast->_floats.hexRadius * 3.0f;
    float totalWidth = 2 * waitSlotGap;
    float waitSlotStartX = (ast->_integers.screenWidth - totalWidth) / 2.0f;
    float waitSlotY = ast->_integers.screenHeight * 0.82f;

    for (int i = 0; i < 3; i++) {
        ast->world.waitSlots[i].position = (Vector2){ waitSlotStartX + (i * waitSlotGap), waitSlotY };
        ast->world.waitSlots[i].radius = ast->_floats.hexRadius * 1.1f;
        ast->world.waitSlots[i].color[0] = DARKGRAY; // Dizi yapısına uygun hale getirildi
        ast->world.waitSlots[i].basePosition = ast->world.waitSlots[i].position;
    }   

    // HEXAGONS (Dizisel yapıya uygun güncelleme)
    for (int i = 0; i < 3; i++) {
        ast->world.activeHexagons[i].isActive = true;
        ast->world.activeHexagons[i].offset = (Vector2){ 0, -ast->_floats.hexRadius * 0.2f };
        ast->world.activeHexagons[i].stackSize = GetBalancedStackSize();
        ast->world.activeHexagons[i].isSelected = false;

        // DİZİSEL RENK ATAMASI
        if (ast->world.activeHexagons[i].stackSize >= 5) {
            int split = GetRandomValue(1, ast->world.activeHexagons[i].stackSize - 1);
            Color c1 = GetRandomColor();
            Color c2 = GetRandomColor();
            while (ColorIsEqual(c1, c2)) c2 = GetRandomColor();

            for (int j = 0; j < ast->world.activeHexagons[i].stackSize; j++) {
                ast->world.activeHexagons[i].color[j] = (j < split) ? c1 : c2;
            }
        } else {
            Color c = GetRandomColor();
            for (int j = 0; j < ast->world.activeHexagons[i].stackSize; j++) {
                ast->world.activeHexagons[i].color[j] = c;
            }
        }
    }
}
int GetBalancedStackSize() {
    int r = GetRandomValue(0, 99);

    if (r < 50) return 3;      // %50
    else if (r < 75) return 4; // %25
    else if (r < 90) return 5; // %15
    else if (r < 98) return 6; // %8
    else return 7;             // %2

}
void RefillWaitSlots(GameAssets* ast) {
    Color usedTopColors[3];
int usedCount = 0;
    int counter = 0;
    for (int k = 0; k < 3; k++) {
        if (!ast->world.activeHexagons[k].isActive) counter++;
    }

    if (counter == 3) {
                for (int i = 0; i < 3; i++) {
                
            ast->world.activeHexagons[i].isActive = true;
            ast->world.activeHexagons[i].offset = (Vector2){ 0, -ast->_floats.hexRadius * 0.2f };
            ast->world.activeHexagons[i].stackSize = GetBalancedStackSize();
            ast->world.activeHexagons[i].isSelected = false;
                
            if (ast->world.activeHexagons[i].stackSize > 10) 
                ast->world.activeHexagons[i].stackSize = 10;
                
            Color topColor;
                
            do {
                if (ast->world.activeHexagons[i].stackSize >= 3) {
                
                    int split = GetRandomValue(1, ast->world.activeHexagons[i].stackSize - 1);
                
                    Color c1 = GetRandomColor();
                    Color c2 = GetRandomColor();
                
                    while (ColorIsEqual(c1, c2)) 
                        c2 = GetRandomColor();
                
                    for (int j = 0; j < ast->world.activeHexagons[i].stackSize; j++) {
                        ast->world.activeHexagons[i].color[j] = (j < split) ? c1 : c2;
                    }
                
                } else {
                    Color c = GetRandomColor();
                
                    for (int j = 0; j < ast->world.activeHexagons[i].stackSize; j++) {
                        ast->world.activeHexagons[i].color[j] = c;
                    }
                }
            
                // üst rengi al
                topColor = ast->world.activeHexagons[i].color[ast->world.activeHexagons[i].stackSize - 1];
            
            } while (
                (usedCount > 0 && ColorIsEqual(topColor, usedTopColors[0])) ||
                (usedCount > 1 && ColorIsEqual(topColor, usedTopColors[1]))
            );
        
            // bu rengi kaydet
            usedTopColors[usedCount++] = topColor;
        }
    }
}
void DrawGameGrid(GameAssets *ast) {
    for (int y = 0; y < ROWS; y++) {
        for (int pass = 0; pass < 2; pass++) {
            for (int x = pass; x < COLS; x += 2) {
                if (!ast->world.platform[y][x].isAvailable) continue;
                Vector2 p = ast->world.platform[y][x].position;
                int iconX = (int)(p.x - (ast->hexaIcon.width / 2.0f));
                int iconY = (int)(p.y - (ast->hexaIcon.height / 2.0f));

                // 1. ZEMİNİ ÇİZME
                // Düzeltme: Artık dizi olduğu için, boş peteğin zemin rengini [0] indisinden alıyoruz
                Color baseColor = ast->world.platform[y][x].color[0];
                if(ast->flags.isMorning){
                    DrawTexture(ast->hexaIcon, iconX, iconY,  ColorAlpha(baseColor,0.85f));
                    
                }
                else{
                    DrawTexture(ast->hexaIcon, iconX, iconY, ColorAlpha(baseColor,0.83f));
                }
                if(ast->world.platform[y][x].isLocked){
                    int lockX =ast->world.platform[y][x].position.x - (ast->hexLock.width/2);
                    int lockY =ast->world.platform[y][x].position.y - (ast->hexLock.height/2);

                    DrawTexture(ast->hexLock,lockX,lockY,WHITE);

                    int remaining = ast->world.platform[y][x].lockCounter;
                    if(remaining<0)remaining=0;

                    const char* text = TextFormat("%d",remaining);
                    int textWidth = MeasureText(text,25);

                    DrawText(text,(int)(ast->world.platform[y][x].position.x - (textWidth / 2.0f)),lockY+ast->hexLock.height+5,25,MAROON);
                    ast->world.platform[y][x].isActive = true;
                }

                // 2. YIĞINI (STACK) ÇİZME
                if (ast->world.platform[y][x].isActive) {
                    int currentStackSize = ast->world.platform[y][x].stackSize;

                    for (int s = 0; s < currentStackSize; s++) {
                        Vector2 currentPos = { p.x, p.y - (s * ast->_floats.thickness) };
                        int currentIconX = (int)(currentPos.x - (ast->hexaIcon.width / 2.0f));
                        int currentIconY = (int)(currentPos.y - (ast->hexaIcon.height / 2.0f));

                        // Düzeltme: Doğru katmanın rengini alıyoruz
                        Color layerColor = ast->world.platform[y][x].color[s];

                        if (s < currentStackSize - 1) {
                            // Düzeltme: Gölgelendirme artık o anki katman rengine uygulanıyor
                            layerColor = ColorBrightness(layerColor, -0.4f); 
                        }

                        DrawTexture(ast->hexaIcon, currentIconX, currentIconY, layerColor);

                        // En üst katmana parlama

                        if (s == currentStackSize - 1) {
                            DrawTexture(ast->hexaIcon, currentIconX, currentIconY, Fade(RAYWHITE, 0.2f));

                            if(ast->flags.isHGNIconSelected == false) {
                            DrawText(TextFormat("%d", currentStackSize),
                            currentIconX + ast->hexaIcon.width/2 - 5,
                            currentIconY + ast->hexaIcon.height/2 - 10,
                            23.6f, BLACK);
                            }
                            else{
                                if(ColorIsEqual(ast->world.platform[y][x].color[s],RED)){
                                    DrawTexture(ast->heartIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(ast->world.platform[y][x].color[s],ColorBrightness(DARKGRAY,0.3f))){
                                    DrawTexture(ast->skullIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(ast->world.platform[y][x].color[s],BLUE)){
                                    DrawTexture(ast->diamondIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(ast->world.platform[y][x].color[s],YELLOW)){
                                    DrawTexture(ast->fireIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(ast->world.platform[y][x].color[s],MAGENTA)){
                                    DrawTexture(ast->lightningIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(ast->world.platform[y][x].color[s],GREEN)){
                                    DrawTexture(ast->swordIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
void DrawWaitArea(GameAssets* ast) {        
    for (int i = 0; i < 3; i++) {
        Vector2 slotPos = ast->world.waitSlots[i].position;
        // YUVAYI ÇİZ (Her zaman sabit yerinde çizilir)
        int iconX = (int)(slotPos.x - (ast->hexaIcon.width / 2.0f));
        int iconY = (int)(slotPos.y - (ast->hexaIcon.height / 2.0f));
        DrawTexture(ast->hexaIcon, iconX, iconY, ast->world.waitSlots[i].color[0]);

        // EĞER ÜZERİNDE BİR YIĞIN VARSA ONU ÇİZ
        if (ast->world.activeHexagons[i].isActive) {
            
            // --- SÜREKLE BIRAK MANTIĞI BURADA ---
            // Varsayılan pozisyon yuvanın pozisyonudur.
            Vector2 p = slotPos; 
            
            // Eğer bu yığın şu an fareyle SÜRÜKLENİYORSA, pozisyonu farenin konumu yap!
            if (ast->world.activeHexagons[i].isSelected) {
                p = GetMousePosition();
                // Fare imlecinin yığının en altına değil, ortasına gelmesi için ufak bir düzeltme:
                p.y += (ast->world.activeHexagons[i].stackSize * ast->_floats.thickness) / 2.0f; 
            }

            // Yığını çizme döngüsü (Senin eski kodunla tamamen aynı)
            for (int s = 0; s < ast->world.activeHexagons[i].stackSize; s++) {
                float yOffset = s * 2.5f;   
                Vector2 currentPos = { p.x,  -yOffset + p.y - (s * ast->_floats.thickness) };
                
                int currentIconX = (int)(currentPos.x - (ast->hexaIcon.width / 2.0f));
                int currentIconY = (int)(currentPos.y - (ast->hexaIcon.height / 2.0f));

                Color layerColor = ast->world.activeHexagons[i].color[s]; 
                
                if (s < ast->world.activeHexagons[i].stackSize - 1) {
                    layerColor = ColorBrightness(layerColor, -0.1f); 
                }

                DrawTexture(ast->hexaIcon, currentIconX, currentIconY, layerColor);
                
                if (s == ast->world.activeHexagons[i].stackSize - 1) {
                   DrawTexture(ast->hexaIcon, currentIconX, currentIconY, Fade(RAYWHITE, 0.2f));
                   if(ast->flags.isHGNIconSelected==false)
                {
                    DrawText(TextFormat("%d", ast->world.activeHexagons[i].stackSize),
                    currentIconX + ast->hexaIcon.width/2 - 5,
                    currentIconY + ast->hexaIcon.height/2 - 10,
                    23.6f,
                    BLACK
                    );
                }
                else{
                    if(ColorIsEqual(ast->world.activeHexagons[i].color[s],RED)){
                        DrawTexture(ast->heartIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(ast->world.activeHexagons[i].color[s],ColorBrightness(DARKGRAY,0.3f))){
                        DrawTexture(ast->skullIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(ast->world.activeHexagons[i].color[s],BLUE)){
                        DrawTexture(ast->diamondIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(ast->world.activeHexagons[i].color[s],YELLOW)){
                        DrawTexture(ast->fireIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(ast->world.activeHexagons[i].color[s],MAGENTA)){
                        DrawTexture(ast->lightningIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(ast->world.activeHexagons[i].color[s],GREEN)){
                        DrawTexture(ast->swordIcon, currentIconX + ast->hexaIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + ast->hexaIcon.height/2 - 25, WHITE);
                    }
                }
                } 
            }
        }
    }
}
void UpdateCellColors(GameAssets *ast) {
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            
            // 1. DURUM: Petek doluysa (yığın varsa), rengine dokunma
            if (ast->world.platform[y][x].isActive) {
                continue; 
            }

            // 2. DURUM: Petek boşsa, zemin rengini güncelle
            // Boş peteklerde stackSize 0 olduğu için döngüye gerek yok, 
            // sadece 0. indeksi (zemin) güncellememiz yeterli.
            if (x == ast->_integers.hoverX && y == ast->_integers.hoverY) {
                // Fare üzerindeyse
                ast->world.platform[y][x].color[0] = ast->flags.isMorning ? LIGHTGRAY : ColorBrightness(DARKBLUE, 0.35f);
            } else {
                // Fare üzerinde değilse varsayılan renk
                ast->world.platform[y][x].color[0] = ast->_Colors.GridColor;
            }
        }
    }
}
void UpdateHoveredCell(GameAssets* ast) {
    ast->_integers.hoverX = -1;
    ast->_integers.hoverY = -1;
    
    Vector2 mousePos = GetMousePosition();

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            // İstersen burada CheckCollisionPointPoly kullanabilirsin
            if (!ast->world.platform[y][x].isAvailable) continue;
            if (CheckCollisionPointCircle(mousePos,ast->world. platform[y][x].position, ast->_floats.hexRadius)) {
                ast->_integers.hoverX = x;
                ast->_integers.hoverY = y;
            }
        }
    }
}
void CheckGridClick(GameAssets* ast,GridCell platform[ROWS][COLS], HexStack activeHexagons[]) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (ast->_integers.hoverX != -1 && ast->_integers.hoverY != -1) {
            if (!platform[ast->_integers.hoverX][ast->_integers.hoverY].isAvailable) {
                return;
            }
            // DURUM 1: Tıklanan grid peteği zaten dolu mu?
            if (platform[ast->_integers.hoverY][ast->_integers.hoverX].isActive == true) {
                // Zaten dolu, uyarı mesajını tetikle
                ast->_floats.MessageTimer = 0.0f; 
            }
            
            // DURUM 2: Petek boş. Peki bekleme alanından bir yığın seçilmiş mi?
            else if (ast->_integers.selectedSlotIndex != -1) { 
                int idx = ast->_integers.selectedSlotIndex;

                // 1. Bekleme alanındaki veriyi Grid'e kopyala
                platform[ast->_integers.hoverY][ast->_integers.hoverX].isActive = true;
                for (int s = 0; s < activeHexagons[idx].stackSize; s++){
                    platform[ast->_integers.hoverY][ast->_integers.hoverX].color[s] = activeHexagons[idx].color[s];
                }
                // Eğer bekleme alanında stackSize ataması yaptıysan onu al, yoksa varsayılan katman sayısını (örn: 5) ver
                platform[ast->_integers.hoverY][ast->_integers.hoverX].stackSize = activeHexagons[idx].stackSize;

                // 2. Bekleme alanındaki o yığını (stack) tamamen boşalt
                activeHexagons[idx].isActive = false; 
                activeHexagons[idx].isSelected = false;
                
                // 3. Seçim değişkenini sıfırla (Artık elimizde altıgen yok)
                ast->_integers.selectedSlotIndex = -1;
            }
        }
    }
}
void HandleHoverSound(GameAssets* ast)
{
    if (ast->_integers.hoverX != -1 && ast->_integers.hoverY != -1)
    {
        if ((ast->_integers.hoverX != ast->_integers.lastHoveredX || ast->_integers.hoverY != ast->_integers.lastHoveredY) &&
            ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isActive != true)
        {
            PlaySound(ast->hoverSound);

            ast->_integers.lastHoveredX = ast->_integers.hoverX;
            ast->_integers.lastHoveredY = ast->_integers.hoverY;
        }
    }
    else
    {
        ast->_integers.lastHoveredX = -1;
        ast->_integers.lastHoveredY = -1;
    }
}
void SetColorAccDayCycle(GameAssets* ast){
    Color NightClicked = ColorBrightness(GOLD,0.25f);
    Color MorningClicked = ColorBrightness(DARKGREEN,0.2f);
    Color Unclicked = GRAY;
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if(CheckCollisionPointRec(GetMousePosition(),ast->_rectangles.PlayIconBounds)){
            ast->flags.isMusicPlay = true;
        }
        else if(CheckCollisionPointRec(GetMousePosition(),ast->_rectangles.PauseIconBounds)){
            ast->flags.isMusicPlay = false;
        }
    }
    if(ast->flags.isMorning&&ast->flags.isMusicPlay){
        ast->_Colors.playColor = MorningClicked;
        ast->_Colors.pauseColor = Unclicked;
    }
    else if(ast->flags.isMorning&&!ast->flags.isMusicPlay){
        ast->_Colors.playColor = Unclicked;
        ast->_Colors.pauseColor = MorningClicked;
    }
    else if(!ast->flags.isMorning&&ast->flags.isMusicPlay){
        ast->_Colors.playColor = NightClicked;
        ast->_Colors.pauseColor = GRAY;
    }
    else if(!ast->flags.isMorning&&!ast->flags.isMusicPlay){
        ast->_Colors.playColor = GRAY;
        ast->_Colors.pauseColor = NightClicked;
    }
    if(!ast->flags.isMorning){
        ast->_Colors.ScoreColor = NightClicked;
        ast->_Colors.GridColor = (Color){140, 200, 255, 120};
    }
    else{
        ast->_Colors.ScoreColor = DARKBLUE;
        ast->_Colors.GridColor = (Color){235, 235, 235, 255};
    }
}
Texture2D LoadIcon(const char* FileName,int Width,int Height){
    Image image= LoadImage(FileName);
    ImageResize(&image,Width,Height);
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    return texture;
}
Music AddMusic(const char* FileName){
    Music music = LoadMusicStream(FileName);
    PlayMusicStream(music);
    return music;
}
Color GetRandomColor(){
    
    static int lastColor = -1;
    int newColor;

    do {
        newColor = GetRandomValue(0,5);
    } while(newColor == lastColor);

    lastColor = newColor;

    Color colors[]={RED,BLUE,GREEN,YELLOW,ColorBrightness(DARKGRAY,0.3f),MAGENTA};
    return colors[newColor];
}
void HandleDragAndDrop(GameAssets* ast) {
    
    Vector2 mousePos = GetMousePosition();

    //  (TUTMA İŞLEMİ)
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (ast->_integers.selectedSlotIndex == -1) { 
            for (int i = 0; i < 3; i++) {
                if (ast->world.activeHexagons[i].isActive) {
                    float topStackY = ast->world.waitSlots[i].position.y - ((ast->world.activeHexagons[i].stackSize - 1) *ast->_floats.thickness);
                    Vector2 hitboxCenter = { ast->world.waitSlots[i].position.x, topStackY };
                    
                    if (CheckCollisionPointCircle(mousePos, hitboxCenter,ast->world. waitSlots[i].radius * 1.5f)) {
                        ast->_integers.selectedSlotIndex = i; 
                        ast->world.activeHexagons[i].isSelected = true;
                        PlaySound(ast->holdSound);
                        break; 
                    }
                }
            }
        }
    }

    // (BIRAKMA İŞLEMİ)
    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        if (ast->_integers.selectedSlotIndex != -1) { 
            int idx = ast->_integers.selectedSlotIndex;

            
            if (ast->_integers.hoverX != -1 && ast->_integers.hoverY != -1 && !ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isLocked &&ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isAvailable) {
                
                
                if (ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isActive == true) {
                    
                    ast->_floats.MessageTimer = 0.0f; 
                    PlaySound(ast->errorSound);
                } 
                else {
                    
                    ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isActive = true;
                    for(int s = 0; s < ast->world.activeHexagons[idx].stackSize; s++) {
                        ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].color[s] = ast->world.activeHexagons[idx].color[s];
                    }
                    ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].stackSize = ast->world.activeHexagons[idx].stackSize;
                    PlaySound(ast->releaseSound);
                    MergeBlocks(ast->world.platform, ast->_integers.hoverY, ast->_integers.hoverX, ast->world.flyingHexes, ast->_floats.thickness);
                    
                    ast->world.activeHexagons[idx].isActive = false; 
                }
            }

            
            ast->world.activeHexagons[idx].isSelected = false;
            ast->_integers.selectedSlotIndex = -1;
        }
    }
    

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        if (ast->_integers.selectedSlotIndex != -1) {
            ast->world.activeHexagons[ast->_integers.selectedSlotIndex].isSelected = false;
            ast->_integers.selectedSlotIndex = -1;
        }
    }
}
void DrawCircleToSelect(GameAssets* ast)
{
    for (int i = 0; i < 3; i++)
    {
        if (ast->world.activeHexagons[i].isSelected)
        {
            float topStackY = ast->world.waitSlots[i].position.y - ((ast->world.activeHexagons[i].stackSize - 1) * ast->_floats.thickness);
            Vector2 hitboxCenter = {ast->world. waitSlots[i].position.x, topStackY };

            float dotRadius = ast->world.waitSlots[i].radius * 0.25f;
            DrawCircleV(hitboxCenter, dotRadius, ColorAlpha(WHITE,0.3f));
        }
    }
}
void CheckIconClickUI(GameAssets *ast,Rectangle iconRec,bool* isIconSelected){
    if(ast->flags.isMenuOpen && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(GetMousePosition(),iconRec)){
            *isIconSelected=!*isIconSelected;
        }
    }
}
bool CheckMenuStatus(GameAssets* ast){
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(GetMousePosition(), ast->_rectangles.settingsBtnBounds) && !ast->flags.isMenuOpen && !ast->flags.isGameOver) {
            ast->flags.isMenuOpen = true;
            if(ast->flags.isMenuOpen)PlaySound(ast->settingsOpenSound);
            if(!ast->flags.isMenuOpen)PlaySound(ast->settingsCloseSound);
        }
        else if(!CheckCollisionPointRec(GetMousePosition(), ast->_rectangles.WholeMenuBounds)&&ast->flags.isMenuOpen){
            ast->flags.isMenuOpen=false;
        }
        
    }
    return ast->flags.isMenuOpen;
}
void refreshGame(GameAssets* ast){
    if(ast->flags.isREFIconSelected == true){
        PlaySound(ast->refreshGameSound);
        //çöp verileri temizle
        ResetGame(ast); 
        //haritayı en baştan diz
        ReLoadGame(ast);
        ast->flags.isREFIconSelected = false;
    }
}
bool DayCycle(GameAssets *ast){
    ast->_floats.MessageTimerD+=GetFrameTime();
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&CheckCollisionPointRec(GetMousePosition(),ast->_rectangles.dayCylceBtnBounds)&&ast->_floats.MessageTimerD>=3.0f){  
            ast->flags.isMorning =! ast->flags.isMorning;// becomes night or morning
            
            ast->_floats.MessageTimerD = 0.0f;
            return true;
    }
    return false;
}
void DrawDayCycle(GameAssets* ast){
    if(ast->flags.isMorning){
        DrawTexture(ast->SunIcon,ast->_rectangles.dayCylceBtnBounds.x,ast->_rectangles.dayCylceBtnBounds.y,WHITE);
    }
    else{
        DrawTexture(ast->MoonIcon,ast->_rectangles.dayCylceBtnBounds.x,ast->_rectangles.dayCylceBtnBounds.y,WHITE);
    }
}
void PlayDayCycle(GameAssets* ast){
        if (ast->flags.isMorning != ast->flags.prevDayState)
        {
            if (ast->flags.isMorning){
                PlaySound(ast->morningSound);
            } 
            else{
                PlaySound(ast->nightSound);
            } 
        }
}
void UpdateGameMusic(GameAssets* ast) {   
    UpdateMusicStream(ast->BackGroundMusic);
    if(ast->flags.isMenuOpen){
       
        PauseMusicStream(ast->BackGroundMusic);  
    }
    else{
        if(ast->flags.isMusicPlay == true){
            ResumeMusicStream(ast->BackGroundMusic);
        }
        else{
            PauseMusicStream(ast->BackGroundMusic);
        }
    }   
}
void HandleMenuButtonClicks(GameAssets *ast){
    // Menü altındaki tüm ikonların tıklama kontrolleri burada toplandı
    CheckIconClickUI(ast,ast->_rectangles.previousBtnBounds,&ast->flags.isPREIconSelected);
    CheckIconClickUI(ast,ast->_rectangles.soundBtnBounds,&ast->flags.isSNDIconSelected);
    CheckIconClickUI(ast,ast->_rectangles.refreshBtnBounds,&ast->flags.isREFIconSelected);
    CheckIconClickUI(ast,ast->_rectangles.hexagonnumberBtnBounds,&ast->flags.isHGNIconSelected);
    CheckIconClickUI(ast,ast->_rectangles.MusicOnOffBtnBounds,&ast->flags.isMusicPlay);
}
void DrawMenuUI(GameAssets* ast){
            
        // 1. Ayarlar ikonu her zaman çizilir
    DrawTexture(ast->settingsIcon, ast->_rectangles.settingsBtnBounds.x, ast->_rectangles.settingsBtnBounds.y, WHITE);

    // 2. Eğer menü açıksa alt ikonları durumlarına göre çiz
    if (ast->flags.isMenuOpen) {
        DrawTexture(ast->previousIcon, ast->_rectangles.previousBtnBounds.x, ast->_rectangles.previousBtnBounds.y, WHITE);
        DrawTexture(ast->refreshIcon, ast->_rectangles.refreshBtnBounds.x, ast->_rectangles.refreshBtnBounds.y, WHITE);
        
        // Ses açık/kapalı durumu
        if (ast->flags.isSNDIconSelected == false) {
            DrawTexture(ast->SoundIcon, ast->_rectangles.soundBtnBounds.x, ast->_rectangles.soundBtnBounds.y, WHITE);
        } else {
            DrawTexture(ast->MuteIcon, ast->_rectangles.soundBtnBounds.x, ast->_rectangles.soundBtnBounds.y, WHITE);
        }
        
        // Altıgen numaraları açık/kapalı durumu
        if (ast->flags.isHGNIconSelected == false) {
            DrawTexture(ast->hexagonnumberIcon, ast->_rectangles.hexagonnumberBtnBounds.x, ast->_rectangles.hexagonnumberBtnBounds.y, WHITE);
        } else {
            DrawTexture(ast->falsehexagonnumberIcon, ast->_rectangles.hexagonnumberBtnBounds.x, ast->_rectangles.hexagonnumberBtnBounds.y, WHITE);
        }

        //Muzikler acik kapali
        if(ast->flags.isMusicPlay == false){
            DrawTexture(ast->MusicOff,ast->_rectangles.MusicOnOffBtnBounds.x,ast->_rectangles.MusicOnOffBtnBounds.y,WHITE);
        }
        else{
            DrawTexture(ast->MusicOn,ast->_rectangles.MusicOnOffBtnBounds.x,ast->_rectangles.MusicOnOffBtnBounds.y,WHITE);
        }
    }
}
void UpdateWaitSlotsCell(GameAssets* ast) {
    float speed = 150.0f; 
    float hoverOffset = 15.0f;

    for (int i = 0; i < 3; i++) {
        bool isMouseOn = CheckCollisionPointCircle(GetMousePosition(), ast->world.waitSlots[i].position, ast->world.waitSlots[i].radius * 1.5f);
        float targetY = isMouseOn ? (ast->world.waitSlots[i].basePosition.y - hoverOffset) : ast->world.waitSlots[i].basePosition.y;
        
        if (ast->world.waitSlots[i].position.y > targetY) {
            ast->world.waitSlots[i].position.y -= speed * GetFrameTime();
            if (ast->world.waitSlots[i].position.y < targetY) ast->world.waitSlots[i].position.y = targetY;
        } 
        else if (ast->world.waitSlots[i].position.y < targetY) {
            ast->world.waitSlots[i].position.y += speed * GetFrameTime(); 
            if (ast->world.waitSlots[i].position.y > targetY) ast->world.waitSlots[i].position.y = targetY;
        }
    }
}
void GetHexNeighbors(int y,int x,int neighbors[6][2]) {
    // 0: Satır (y), 1: Sütun (x)
    
    // Üst ve Alt (Sütun değişmez)
    neighbors[0][0] = y - 1; neighbors[0][1] = x;     // Üst
    neighbors[1][0] = y + 1; neighbors[1][1] = x;     // Alt

    if (x % 2 == 0) { // ÇİFT SÜTUN
        neighbors[2][0] = y - 1; neighbors[2][1] = x - 1; // Sol Üst Çapraz
        neighbors[3][0] = y - 1; neighbors[3][1] = x + 1; // Sağ Üst Çapraz
        neighbors[4][0] = y;     neighbors[4][1] = x - 1; // Sol Alt Çapraz
        neighbors[5][0] = y;     neighbors[5][1] = x + 1; // Sağ Alt Çapraz
    } else { // TEK SÜTUN
        neighbors[2][0] = y;     neighbors[2][1] = x - 1; // Sol Üst
        neighbors[3][0] = y;     neighbors[3][1] = x + 1; // Sağ Üst
        neighbors[4][0] = y + 1; neighbors[4][1] = x - 1; // Sol Alt
        neighbors[5][0] = y + 1; neighbors[5][1] = x + 1; // Sağ Alt
    }
}
void MergeBlocks(GridCell platform[ROWS][COLS], int y, int x, FlyingHex flyingHexes[], float thickness) {
    if (!platform[y][x].isActive || platform[y][x].stackSize <= 0) return;

    int topIdx = platform[y][x].stackSize - 1;
    Color topColor = platform[y][x].color[topIdx];

    int neighbors[6][2];
    GetHexNeighbors(y, x, neighbors);

    for (int i = 0; i < 6; i++) {
        // C Dili için güvenli Matris okuması
        int ny = neighbors[i][0];
        int nx = neighbors[i][1];

        if (ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS) {
            if (platform[ny][nx].isActive && platform[ny][nx].stackSize > 0 && platform[ny][nx].isAvailable) {
                
                int neighborTopIdx = platform[ny][nx].stackSize - 1;
                Color neighborTopColor = platform[ny][nx].color[neighborTopIdx];

                if (ColorIsEqual(neighborTopColor, topColor)) {     
                    TriggerMergeAnimation(platform, ny, nx, y, x, flyingHexes, thickness);
                }
            }
        }
    }
}
void TriggerMergeAnimation(GridCell platform[ROWS][COLS], int sourceY, int sourceX, int targetY, int targetX, FlyingHex flyingHexes[], float thickness) {
    if (!platform[sourceY][sourceX].isActive || platform[sourceY][sourceX].stackSize <= 0) return;


    // --- YENİ BUG ÇÖZÜMÜ: KARGO KİLİDİ (DELIVERY LOCK) ---
    // Eğer bu peteğe (source) doğru havada uçan BAŞKA altıgenler varsa,
    // teslimat bitene kadar bu peteğin yerinden kalkmasına (bölünmesine) izin verme!
    for (int k = 0; k < MAX_FLYING_HEX; k++) {
        if (flyingHexes[k].isActive && flyingHexes[k].targetY == sourceY && flyingHexes[k].targetX == sourceX) {
            return; // Kargo bekliyor, kilitli kal ve uçma!
        }
    }

    int topIdx = platform[sourceY][sourceX].stackSize - 1;
    Color topColor = platform[sourceY][sourceX].color[topIdx];
    int moveCount = 1;

    // Sadece üstteki aynı renkleri say
    for(int i = topIdx - 1; i >= 0; i--) {
        if(ColorIsEqual(platform[sourceY][sourceX].color[i], topColor)) moveCount++;
        else break;
    }

    // --- Havadaki Kuyruk (Queue) Sistemi ---
    int incoming = 0;
    for (int k = 0; k < MAX_FLYING_HEX; k++) {
        if (flyingHexes[k].isActive && flyingHexes[k].targetY == targetY && flyingHexes[k].targetX == targetX) {
            incoming++;
        }
    }

    // Füzeleri havaya kaldır (Tek Tek!)
    for (int s = 0; s < moveCount; s++) {
        for (int i = 0; i < MAX_FLYING_HEX; i++) {
            if (!flyingHexes[i].isActive) {
                flyingHexes[i].isActive = true;
                flyingHexes[i].color = topColor;

                int sourceStackIndex = topIdx - s;
                flyingHexes[i].startPos = (Vector2){ platform[sourceY][sourceX].position.x, platform[sourceY][sourceX].position.y - (sourceStackIndex * thickness) };

                // Hedefte üst üste binsinler diye yüksekliği ayarla
                int targetStackIndex = platform[targetY][targetX].stackSize + incoming + s;
                flyingHexes[i].targetPos = (Vector2){ platform[targetY][targetX].position.x, platform[targetY][targetX].position.y - (targetStackIndex * thickness) };

                flyingHexes[i].progress = 0.0f;
                
                // BUG ÇÖZÜMÜ: Uçuşlar aynı anda değil, 'incoming' sayısına göre sırayla tek tek olacak!
                flyingHexes[i].delay = (incoming + s) * 0.12f; 
                
                flyingHexes[i].targetY = targetY;
                flyingHexes[i].targetX = targetX;
                break;
            }
        }
    }

    // Kaynaktan eksilt
    platform[sourceY][sourceX].stackSize -= moveCount;

    if (platform[sourceY][sourceX].stackSize <= 0) {
        platform[sourceY][sourceX].stackSize = 0;
        platform[sourceY][sourceX].isActive = false;
    } else {
        // Kaynakta yeni renk açığa çıktıysa komboları başlat!
        MergeBlocks(platform, sourceY, sourceX, flyingHexes, thickness);
    }
}
void UpdateAndDrawFlyingHexes(GameAssets* ast) {
    float dt = GetFrameTime();

    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (!ast->world.flyingHexes[i].isActive) continue;

        // --- DELAY (QUEUE EFFECT) ---
        if (ast->world.flyingHexes[i].delay > 0.0f) {
            ast->world.flyingHexes[i].delay -= dt;

            int iconX = (int)(ast->world.flyingHexes[i].startPos.x - (ast->hexaIcon.width / 2.0f));
            int iconY = (int)(ast->world.flyingHexes[i].startPos.y - (ast->hexaIcon.height / 2.0f));
            DrawTexture(ast->hexaIcon, iconX, iconY, ast->world.flyingHexes[i].color);

            continue;
        }

        // --- MOVE ---
        ast->world.flyingHexes[i].progress += dt * 3.5f;

        if (ast->world.flyingHexes[i].progress >= 1.0f) {
            ast->world.flyingHexes[i].isActive = false;

            int ty = ast->world.flyingHexes[i].targetY;
            int tx = ast->world.flyingHexes[i].targetX;

            if (!ast->world.platform[ty][tx].isActive)
                ast->world.platform[ty][tx].isActive = true;

            // --- ADD TO STACK ---
            if (ast->world.platform[ty][tx].stackSize < 50) {
                ast->world.platform[ty][tx].color[ast->world.platform[ty][tx].stackSize] = ast->world.flyingHexes[i].color;
                ast->world.platform[ty][tx].stackSize++;
            }

            // --- SOUND ---
            float pitch = 1.0f + (ast->world.platform[ty][tx].stackSize * 0.05f);
            SetSoundPitch(ast->mergeSound, pitch);
            PlaySound(ast->mergeSound);

            // --- WAIT ALL INCOMING ---
            bool stillIncoming = false;
            for (int k = 0; k < MAX_FLYING_HEX; k++) {
                if (ast->world.flyingHexes[k].isActive &&
                    ast->world.flyingHexes[k].targetY == ty &&
                    ast->world.flyingHexes[k].targetX == tx) {
                    stillIncoming = true;
                    break;
                }
            }

            if (!stillIncoming) {

                // --- MERGE ---
                if (ast->world.platform[ty][tx].stackSize > 0) {
                    MergeBlocks(ast->world.platform, ty, tx, ast->world.flyingHexes, ast->_floats.thickness);
                }

                // --- CHECK AGAIN ---
                bool newIncoming = false;
                for (int k = 0; k < MAX_FLYING_HEX; k++) {
                    if (ast->world.flyingHexes[k].isActive &&
                        ast->world.flyingHexes[k].targetY == ty &&
                        ast->world.flyingHexes[k].targetX == tx) {
                        newIncoming = true;
                        break;
                    }
                }

                if (!newIncoming) {

                    int top = ast->world.platform[ty][tx].stackSize - 1;
                    if (top < 0) continue;

                    Color topColor =ast->world. platform[ty][tx].color[top];
                    int count = 1;

                    for (int k = top - 1; k >= 0; k--) {
                        if (ColorIsEqual(ast->world.platform[ty][tx].color[k], topColor)) count++;
                        else break;
                    }

                    // --- EXPLOSION ---
                    if (count >= 10) {

                        
                    int neighbors[6][2];
                    GetHexNeighbors(ty, tx, neighbors);

                     int connectedCount = 0;


                        for (int n = 0; n < 6; n++) {
                            int ny = neighbors[n][0];
                            int nx = neighbors[n][1];
                            if(ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS){
                                if(ast->world.platform[ny][nx].isLocked){
                                    ast->world.platform[ny][nx].lockCounter-=count;
                                    if(ast->world.platform[ny][nx].lockCounter<0)ast->world.platform[ny][nx].lockCounter=0;
                                    if(ast->world.platform[ny][nx].lockCounter<=0){
                                        ast->world.platform[ny][nx].isLocked = false;
                                        ast->world.platform[ny][nx].isActive = false;
                                    } 
                                }
                            }                            

                            if (ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS) {
                                if (ast->world.platform[ny][nx].isActive && ast->world.platform[ny][nx].stackSize > 0) {
                                
                                    int neighborTop = ast->world.platform[ny][nx].stackSize - 1;
                                
                                    if (ColorIsEqual(ast->world.platform[ny][nx].color[neighborTop],topColor)) {
                                        connectedCount++;
                                    }
                                }
                            }
                        }
                                       //  2. BASE SCORE
                        int baseScore = 10 + (count - 10) * 2;
                        //  4. TOPLAM
                         ast->_integers.score +=baseScore;
                         int speedBonus=0;
                         if(ast->_floats.timeSinceLastMove< 1.0f) speedBonus = 2;
                         else if(ast->_floats.timeSinceLastMove < 2.0f) speedBonus = 1;
                         ast->_integers.score+=speedBonus;
                        ast->world.platform[ty][tx].stackSize -= count;
                        // --- CLEAN STACK ---
                        if (ast->world.platform[ty][tx].stackSize <= 0) {
                            ast->world.platform[ty][tx].stackSize = 0;
                            ast->world.platform[ty][tx].isActive = false;
                        } else {
                            MergeBlocks(ast->world.platform, ty, tx, ast->world.flyingHexes, ast->_floats.thickness);
                        }
                    }
                }
            }

        } else {
            // --- ARC MOVE ---
            float p = ast->world.flyingHexes[i].progress;

            ast->world.flyingHexes[i].currentPos.x =
                ast->world.flyingHexes[i].startPos.x +
                (ast->world.flyingHexes[i].targetPos.x - ast->world.flyingHexes[i].startPos.x) * p;

            float linearY =
                ast->world.flyingHexes[i].startPos.y +
                (ast->world.flyingHexes[i].targetPos.y - ast->world.flyingHexes[i].startPos.y) * p;

            float arcY = sinf(p * PI) * 60.0f;
            ast->world.flyingHexes[i].currentPos.y = linearY - arcY;

            int iconX = (int)(ast->world.flyingHexes[i].currentPos.x - (ast->hexaIcon.width / 2.0f));
            int iconY = (int)(ast->world.flyingHexes[i].currentPos.y - (ast->hexaIcon.height / 2.0f));

            DrawTexture(ast->hexaIcon, iconX, iconY, ast->world.flyingHexes[i].color);
        }
    }
}
void SetTheme(GameAssets* ast){
    if(ast->flags.isMorning){  
        DrawTexturePro(ast->morningBG, 
                       (Rectangle){ 0, 0, (float)ast->morningBG.width, (float)ast->morningBG.height }, 
                       (Rectangle){ 0, 0, 1700, 950 }, 
                       (Vector2){ 0, 0 }, 0.0f, WHITE);   
    }
    else{
        DrawTexturePro(ast->nightBG, 
                       (Rectangle){ 0, 0, (float)ast->nightBG.width, (float)ast->nightBG.height }, 
                       (Rectangle){ 0, 0, 1700, 950 }, 
                       (Vector2){ 0, 0 }, 0.0f, WHITE);   
    }
    
}
void ReturnMenu(GameAssets* ast,GameState* currentState){
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(GetMousePosition(),ast->_rectangles.previousBtnBounds)){
            *currentState = STATE_LEVEL_SELECTION;
            ast->flags.isMenuOpen = false;

        }
    }
}
void SetSoundsVolume(GameAssets* ast){
    if(ast->flags.isSNDIconSelected){
        SetSoundVolume(ast->mergeSound,0);
        SetSoundVolume(ast->hoverSound,0);
        SetSoundVolume(ast->holdSound,0);
        SetSoundVolume(ast->releaseSound,0);
        SetSoundVolume(ast->settingsCloseSound,0);
        SetSoundVolume(ast->settingsOpenSound,0);
        SetSoundVolume(ast->errorSound,0);
        SetSoundVolume(ast->morningSound,0);
        SetSoundVolume(ast->nightSound,0);
        SetSoundVolume(ast->refreshGameSound,0);
        SetSoundVolume(ast->RIPSound,0);
    }
    else{
        SetSoundVolume(ast->morningSound,0.6f);
        SetSoundVolume(ast->nightSound,0.35f);
        SetSoundVolume(ast->settingsCloseSound,0.55f);
        SetSoundVolume(ast->settingsOpenSound,0.55f);
        SetSoundVolume(ast->releaseSound, 0.2f);
        SetSoundVolume(ast->holdSound, 0.2f);
        SetSoundVolume(ast->hoverSound, 0.1f);
        SetSoundVolume(ast->refreshGameSound, 0.6f);
        SetSoundVolume(ast->errorSound, 0.8f);
        SetSoundVolume(ast->mergeSound, 0.6f);
        SetSoundVolume(ast->RIPSound,0.8f);
    }
}
void SetMusicsVolume(GameAssets* ast){
    if(ast->flags.isMusicPlay){
        SetMusicVolume(ast->BackGroundMusic,0.7f);
    }
    else{
        SetMusicVolume(ast->BackGroundMusic,0.0f);
    }
}
bool isGridFull(GameAssets* ast){
    
    // --- 1. GÜVENLİK: UÇAN ALTIGEN KONTROLÜ ---
    // Eğer ekranda hala uçan veya birleşmeyi bekleyen (animasyonda olan) bir altıgen varsa,
    // oyun motoru "Game Over" kararı vermek için o animasyonların bitmesini beklemeli
    for(int i = 0; i < MAX_FLYING_HEX; i++){
        if(ast->world.flyingHexes[i].isActive){
            return false; // Animasyon bitene kadar ızgara "dolu" sayılamaz
        }
    }

    // --- 2. GÜVENLİK: PATLAMAYI BEKLEYEN AYNI RENKLİ KULE KONTROLÜ ---
    // Toplam yüksekliğe değil, sadece EN ÜSTTEKİ aynı renklerin 10'a ulaşıp ulaşmadığına bak
    for(int y = 0; y < ROWS; y++){
        for(int x = 0; x < COLS; x++){
            if(ast->world.platform[y][x].isActive && ast->world.platform[y][x].stackSize >= 10){
                
                int size = ast->world.platform[y][x].stackSize;
                Color topColor = ast->world.platform[y][x].color[size - 1]; // En üstteki rengi al
                int sameColorCount = 0;
                
                // En üstten başlayarak aşağı doğru aynı renkleri say
                for(int c = size - 1; c >= 0; c--){
                    // Eğer renkler (R, G, B, A değerleri) eşleşiyorsa sayacı artır
                    if(ast->world.platform[y][x].color[c].r == topColor.r &&
                       ast->world.platform[y][x].color[c].g == topColor.g &&
                       ast->world.platform[y][x].color[c].b == topColor.b &&
                       ast->world.platform[y][x].color[c].a == topColor.a) {
                        sameColorCount++;
                    } else {
                        break; // Renk değiştiği an saymayı bırak!
                    }
                }
                
                // Sadece ve sadece aynı renk üst üste 10 veya fazlaysa patlamayı bekle
                if(sameColorCount >= 10){
                    return false; 
                }
            }
        }
    }

    // --- 3. BOŞ YER KONTROLÜ ---
    for(int y = 0; y < ROWS; y++){
        for(int x = 0; x < COLS; x++){
            
            // Sadece erişilebilir olan VE KİLİTLİ OLMAYAN petekleri kontrol et
            if (ast->world.platform[y][x].isAvailable && !ast->world.platform[y][x].isLocked) {
                
                // Eğer kilidi açık ve oynanabilir bir petek BOŞSA, oyun henüz bitmemiştir
                if (!ast->world.platform[y][x].isActive || ast->world.platform[y][x].stackSize == 0) {
                    return false; // Hala hamle yapılabilir yer var
                }
            }
            
        }
    }
    
    return true; // Boş yer yok, uçan altıgen yok ve patlayacak aynı renkli 10'lu kalmadı: GAME OVER!
}
void GameOverScreen(GameAssets* ast,GameState* currentState) {
    static bool soundPlayed = false;
    static float startHeight = -300.0f;
    static int baseHomeX;
    static int baseHomeY;
    static int baseRetryX;
    static int baseRetryY;
    // --- RESET ---
    if (!ast->flags.isGameOver) {
        soundPlayed = false;
        startHeight = -300.0f;
        ast->flags.firstEnter = true; // tekrar girince reset
        return;
    }

    // --- ANİMASYON BEKLE ---
    bool animationsOngoing = false;
    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (ast->world.flyingHexes[i].isActive) {
            animationsOngoing = true;
            break;
        }
    }
    if (animationsOngoing) return;
    if (ast->flags.firstEnter) {
        baseHomeX = ast->_rectangles.homeBtn.x;
        baseHomeY = ast->_rectangles.homeBtn.y;

        baseRetryX = ast->_rectangles.retryBtn.x;
        baseRetryY = ast->_rectangles.retryBtn.y;

        ast->flags.firstEnter = false;
    }
    // --- DRAW ---
    BeginShaderMode(ast->blurShader);
    DrawTextureRec(ast->target.texture,
        (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
        (Vector2){ 0, 0 }, WHITE);
    EndShaderMode();

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));

    int finalHeight = GetScreenHeight() / 2 - 300;

    if (startHeight < (float)finalHeight) {
        startHeight += 2500.0f * GetFrameTime();
        if (startHeight >= (float)finalHeight) {
            startHeight = (float)finalHeight;
            if (!soundPlayed) {
                PlaySound(ast->RIPSound);
                soundPlayed = true;
            }
        }
    }

    DrawTexture(ast->gameOverIcon, GetScreenWidth()/2 - 125, (int)startHeight, WHITE);

    if (startHeight >= (float)finalHeight) {
        
        DrawTextEx(ast->_Fonts.Font4,
            TextFormat("YOUR SCORE:%d", ast->_integers.score),
            (Vector2){GetScreenWidth()/2 - 200, 50}, 60,1.0f, BLUE);

        DrawTexture(ast->homeIcon, ast->_rectangles.homeBtn.x,ast->_rectangles.homeBtn.y, ast->_Colors.homeBtnColor);
        DrawTexture(ast->retryIcon, ast->_rectangles.retryBtn.x, ast->_rectangles.retryBtn.y, ast->_Colors.retryBtnColor);
        if(CheckCollisionPointRec(GetMousePosition(), ast->_rectangles.homeBtn)){
            ast->_rectangles.homeBtn.x = baseHomeX + 6;
            ast->_rectangles.homeBtn.y = baseHomeY - 12;
        } else {
            ast->_rectangles.homeBtn.x = baseHomeX;
            ast->_rectangles.homeBtn.y = baseHomeY;
        }
        if(CheckCollisionPointRec(GetMousePosition(), ast->_rectangles.retryBtn)){
            ast->_rectangles.retryBtn.x = baseRetryX + 6;
            ast->_rectangles.retryBtn.y = baseRetryY - 12;
        } else {
            ast->_rectangles.retryBtn.x = baseRetryX;
            ast->_rectangles.retryBtn.y = baseRetryY;
        }
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(GetMousePosition(), ast->_rectangles.homeBtn)) {
                ast->_floats.displayScoreCoin = 0.0f;
                ast->_floats.displayTimeCoin = 0.0f;
                ast->_floats.displayTotalCoin = 0.0f;
                *currentState = STATE_MAIN_MENU;
            }
            if (CheckCollisionPointRec(GetMousePosition(), ast->_rectangles.retryBtn)) {
                ast->_floats.displayScoreCoin = 0;
                ast->_floats.displayTimeCoin = 0;
                ast->_floats.displayTotalCoin = 0.0f;
                ast->flags.isGameOverRetry = true;
            }
        }
    }

    // --- COIN HESAPLAMA ---
   CoinPanel(ast,GetScreenWidth()/2-300,GetScreenHeight()/2-45);

}
void StartGameAgainGO(GameAssets* ast,GameState *currentState){ // start game again after game over
    if(ast->flags.isGameOverRetry){
        ResetGame(ast);
        ReLoadGame(ast);
        ast->flags.isGameOverRetry = false;
        
        *currentState = STATE_GAME;
    }
    
}
void ResetGame(GameAssets* ast)
{
    // 1. Sadece bekleme alanını (aşağıdaki 3'lü yuva) sıfırla
    for(int i = 0; i < 3; i++){
        ast->world.activeHexagons[i].isActive = false;
        ast->world.activeHexagons[i].isSelected = false;
        ast->world.activeHexagons[i].stackSize = 0;
    }
    // 2. Skorları, barı ve oyun bitiş durumunu sıfırla
    ast->_floats.scoreBarValue = 0.0f;
    ast->_floats.targetScoreValue = 0.0f;
    ast->_integers.score = 0;
    ast->flags.isGameOver = false;
    ast->flags.isGameOverRetry = false; // Garanti olması için bunu da ekledik
    ast->_floats.TotalPlayTime= 0.0f;
    // 3. Müziği baştan başlat
    StopMusicStream(ast->BackGroundMusic);
    PlayMusicStream(ast->BackGroundMusic);
}
void ReLoadGame(GameAssets* ast){
    if(ast->_integers.selectedLevel==1){
            LoadLevelFromFile(ast->world.platform,"levels\\level1.txt");
        }
        else if(ast->_integers.selectedLevel==2){
            LoadLevelFromFile(ast->world.platform,"levels\\level2.txt");
        }
        else if(ast->_integers.selectedLevel==3){
            LoadLevelFromFile(ast->world.platform,"levels\\level3.txt");
        }
        else if(ast->_integers.selectedLevel==4){
            LoadLevelFromFile(ast->world.platform,"levels\\level4.txt");
        }
        else if(ast->_integers.selectedLevel==5){
            LoadLevelFromFile(ast->world.platform,"levels\\level5.txt");
        }
        
}
void LevelSelection(GameAssets* ast,GameState *currentState){
    Rectangle previousIconLvlSectionBtnBounds = {10,10,ast->previousIcon.width,ast->previousIcon.height};
    Rectangle level1Bounds = {GetScreenWidth()/2-235,5*GetScreenHeight()/5-290,200,200};
    Rectangle level2Bounds = {GetScreenWidth()/2+70,3*GetScreenHeight()/5-90,200,200};
    Rectangle level3Bounds = {GetScreenWidth()/2-190,2*GetScreenHeight()/4-175,200,200};
    Rectangle level4Bounds = {GetScreenWidth()/2+105,1*GetScreenHeight()/4-45,200,200};
    Rectangle level5Bounds = {GetScreenWidth()/2-17,GetScreenHeight()/4-235,200,200};
    DrawTexturePro(ast->LevelSelectionPage, 
                     (Rectangle){ 0, 0, (float)ast->LevelSelectionPage.width, (float)ast->LevelSelectionPage.height }, 
                     (Rectangle){ 0, 0, 1700, 950 }, 
                     (Vector2){ 0, 0 }, 0.0f, WHITE);
    DrawTexture(ast->previousIcon,previousIconLvlSectionBtnBounds.x,previousIconLvlSectionBtnBounds.y,WHITE);
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)&&!ast->flags.pageSwitch){
        if(CheckCollisionPointRec(GetMousePosition(),previousIconLvlSectionBtnBounds)){
            *currentState = STATE_MAIN_MENU;
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level1Bounds)) {
            ast->_integers.selectedLevel = 1;
            ast->flags.levelJustSelected = true;
            *currentState = STATE_GAME;      
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level2Bounds)) {
            ast->_integers.selectedLevel = 2;
            ast->flags.levelJustSelected = true;            
            *currentState = STATE_GAME;  
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level3Bounds)) {
            ast->_integers.selectedLevel = 3;
            ast->flags.levelJustSelected = true;           
            *currentState = STATE_GAME; 
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level4Bounds)) {
            ast->_integers.selectedLevel = 4;
            ast->flags.levelJustSelected = true;           
            *currentState = STATE_GAME; 
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level5Bounds)) {
            ast->_integers.selectedLevel = 5;
            ast->flags.levelJustSelected = true;           
            *currentState = STATE_GAME;
        }
        
    }
    ast->flags.pageSwitch=false;
    DrawTexture(ast->level1,GetScreenWidth()/2-235,5*GetScreenHeight()/5-290,WHITE);
    DrawTexture(ast->level2,GetScreenWidth()/2+70,3*GetScreenHeight()/5-90,WHITE);
    DrawTexture(ast->level3,GetScreenWidth()/2-190,2*GetScreenHeight()/4-175,WHITE);
    DrawTexture(ast->level4,GetScreenWidth()/2+105,1*GetScreenHeight()/4-45,WHITE);
    DrawTexture(ast->level5,GetScreenWidth()/2-17,GetScreenHeight()/4-235,WHITE);

}
// 1. SKORLARI DOSYADAN OKUMA (Load)
void LoadHighScores(PlayerScore highScores[],int maxScores) {
    // Başlangıçta hepsini temizle (Eğer dosya boşsa listede çöp değer görünmesin)
    for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
        strcpy(highScores[i].name, "---");
        highScores[i].score = 0;
    }

    FILE *file = fopen("highscores.txt", "r");
    if (file != NULL) {
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            // İsim ve skoru boşlukla ayırarak dosyadan oku
            if (fscanf(file, "%s %d", highScores[i].name, &highScores[i].score) == EOF) break;
        }
        fclose(file);
    }
}
// 2. SKORU DOSYAYA KAYDETME (Save & Sort)
void SaveScore(GameAssets* ast) {
    if (ast->_integers.score <= 0) return; // 0 veya daha düşük puanı kaydetmeye gerek yok
    if (strlen(ast->world.playerName) == 0) return;

    int totalElements = MAX_TOTAL_SCORES + 1;
    PlayerScore scores[totalElements]; 
    
    // Eski skorları dosyadan yükle
    LoadHighScores(scores, MAX_TOTAL_SCORES);

    int foundIndex = -1;

    // Bu kullanıcı adı daha önce var mı diye tüm listeyi tara
    for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
        // Eğer dosyadan okunan isim, oyuncunun girdiği isimle tamamen eşleşiyorsa:
        if (strcmp(scores[i].name, ast->world.playerName) == 0) {
            foundIndex = i; // Kullanıcı bulundu Sırasını aklında tut.
            break;
        }
    }

    // --- Varsa üzerine ekle, yoksa yeni kayıt oluştur ---
    if (foundIndex != -1) {
        // KULLANICI ZATEN VAR: Eski skorunun üzerine yeni skoru ekle (Yarı-Hesap Sistemi)
        scores[foundIndex].score += ast->_integers.score;
    } else {
        // YENİ KULLANICI: Dizinin en sonuna yepyeni bir hesap/kayıt olarak ekle
        strcpy(scores[MAX_TOTAL_SCORES].name, ast->world.playerName);
        scores[MAX_TOTAL_SCORES].score = ast->_integers.score;
    }

    // --- Puanlara göre BÜYÜKTEN KÜÇÜĞE SIRALA (Bubble Sort) ---
    for (int i = 0; i < totalElements - 1; i++) {
        for (int j = 0; j < totalElements - i - 1; j++) {
            if (scores[j].score < scores[j + 1].score) {
                PlayerScore temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }

    // --- Sıralanmış listenin ilk 100'ünü dosyaya yazdır ---
    FILE *file = fopen("highscores.txt", "w");
    if (file != NULL) {
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            // Boş olmayan ("---") ve 0'dan büyük skorları txt dosyasına işle
            if (scores[i].score > 0 && strcmp(scores[i].name, "---") != 0) {
                fprintf(file, "%s %d\n", scores[i].name, scores[i].score);
            }
        }
        fclose(file);
    }
}
// 3. KULLANICI ADI GİRİŞ EKRANI
void DrawNameInputScreen(GameAssets* ast,GameState *currentState) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText("ENTER YOUR USERNAME", GetScreenWidth()/2 - 250, GetScreenHeight()/2 - 100, 40, DARKBLUE);
    
    // Metin Kutusu
    DrawRectangle(GetScreenWidth()/2 - 200, GetScreenHeight()/2 - 20, 400, 60, LIGHTGRAY);
    DrawText(ast->world.playerName, GetScreenWidth()/2 - 180, GetScreenHeight()/2, 40, MAROON);

    // --- Karakter Sınırı Arayüzü (Örn: 5/15) ---
    DrawText(TextFormat("%d/15", ast->_integers.letterCount), GetScreenWidth()/2 + 130, GetScreenHeight()/2 + 15, 20, GRAY);

    DrawText("Press ENTER to begin...", GetScreenWidth()/2 - 120, GetScreenHeight()/2 + 80, 20, DARKGRAY);
    EndDrawing();

    // Klavyeden harf alma 555
    int key = GetCharPressed();
    while (key > 0) {
        // Sadece harf ve rakam, boşluk (ASCII 32) engellendi!
        if ((key >= 48 && key <= 57) || (key >= 65 && key <= 90) || (key >= 97 && key <= 122)) {
            
            // --- Eğer harf sayısı 15'ten küçükse eklemeye izin ver! ---
            if (ast->_integers.letterCount < 15) {
                ast->world.playerName[ast->_integers.letterCount] = (char)key;
                ast->world.playerName[ast->_integers.letterCount + 1] = '\0';
                (ast->_integers.letterCount)++;
            }
        }
        key = GetCharPressed(); // Sonraki tuşu kontrol et
    }

    // Silme (Backspace) işlemi
    if (IsKeyPressed(KEY_BACKSPACE)) {
        (ast->_integers.letterCount)--;
        if (ast->_integers.letterCount < 0) ast->_integers.letterCount = 0;
        ast->world.playerName[ast->_integers.letterCount] = '\0';
    }

    // İsim yazıldıysa ENTER ile ana menüye geç
    if (IsKeyPressed(KEY_ENTER) && ast->_integers.letterCount > 0) {
        *currentState = STATE_MAIN_MENU; 
    }
}

// 4. LİDERLİK TABLOSU (HIGH SCORE) EKRANI
void DrawHighScoreScreen(GameAssets* ast,GameState *currentState,int maxScores) {

    static int currentPage = 0;
    
    
    
    BeginDrawing();
    ClearBackground(DARKBLUE);  

    Vector2 Mouse = GetMousePosition();

    Rectangle previousIconBounds = {20, 20, 80, 40};
    DrawTexture(ast->previousIcon ,20,20, WHITE);

    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(Mouse,previousIconBounds)){
            *currentState = STATE_MAIN_MENU;
        }
    }

    DrawText("HIGHEST SCORES", GetScreenWidth()/2 - 200, 100, 40, GOLD);

    //SAYFALAMA HESABI
    int start = currentPage * SCORES_PER_PAGE;
    int end = start + SCORES_PER_PAGE;
    if (end > maxScores) end =maxScores;

    //SKORLARI ÇİZ
    int drawIndex = 0;

for(int i = start; i < end; i++) {

    if(ast->world.highScores[i].score <= 0) continue;

    int yPos = 200 + (drawIndex * 45);

     // --- İLK 3 İÇİN KUPA/MADALYA İKONLARI ---
        // Sadece ilk sayfada ve ilk 3'te iseler ikonları çiz.
        // X koordinatını isimlerden (-150) biraz daha sola (-200) kaydırdım.
        // Y koordinatını (yPos - 5) yaparak yazıyla aynı hizaya getirdim. (İkon boyutuna göre -5'i değiştirebilirsin)
        if (i == 0) {
            DrawTexture(ast->ScoreList_1_st, GetScreenWidth()/2 - 200, yPos - 5, WHITE);
        } 
        else if (i == 1) {
            DrawTexture(ast->ScoreList_2_nd, GetScreenWidth()/2 - 200, yPos - 5, WHITE);
        } 
        else if (i == 2) {
            DrawTexture(ast->ScoreList_3_rd, GetScreenWidth()/2 - 200, yPos - 5, WHITE);
        }

    DrawText(TextFormat("%d. %s", i+1, ast->world.highScores[i].name),
             GetScreenWidth()/2 - 150,
             yPos,
             30, RAYWHITE);

    DrawText(TextFormat("%d", ast->world.highScores[i].score),
             GetScreenWidth()/2 + 100,
             yPos,
             30, GREEN);

    drawIndex++;
}

    //BUTONLAR
    int lastY = 200 + (drawIndex * 45);

    Rectangle nextBtn = {GetScreenWidth()/2 + 60, lastY + 30, 120, 50};
    Rectangle prevBtn = {GetScreenWidth()/2 - 180, lastY + 30, 120, 50};

    DrawRectangleRec(nextBtn, GRAY);
    DrawText("NEXT", nextBtn.x + 25, nextBtn.y + 15, 20, WHITE);

    DrawRectangleRec(prevBtn, GRAY);
    DrawText("PREV", prevBtn.x + 25, prevBtn.y + 15, 20, WHITE);

    //SAYFA
    int maxPage = (maxScores - 1) / SCORES_PER_PAGE;

    //CLICK
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {

        if (CheckCollisionPointRec(Mouse, nextBtn)) {
            if (currentPage < maxPage)
                currentPage++;
        }

        if (CheckCollisionPointRec(Mouse, prevBtn)) {
            if (currentPage > 0)
                currentPage--;
        }
    }

    //SAYFA NUMARASI
    DrawText(TextFormat("Page %d / %d", currentPage + 1, maxPage + 1),
         GetScreenWidth()/2 - 60, lastY + 100, 25, YELLOW);

    EndDrawing();
}

void LoadLevelFromFile(GridCell platform[ROWS][COLS], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Level file not found: %s\n", filename);
        return;  // Dosya yoksa hiçbir şeye dokunma, grid olduğu gibi kalsın
    }

    // Dosya bulunduysa şimdi temizle
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            platform[y][x].isAvailable = false;
            platform[y][x].isActive = false;
            platform[y][x].isLocked = false; // Kilidi kaldır
            platform[y][x].lockCounter = 0;
            platform[y][x].stackSize = 0;
            for(int s = 0; s < 50; s++) {
                platform[y][x].color[s] = (Color){0,0,0,0};
            }
        }
    }

    int value;
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            if (fscanf(file, "%d", &value) == 1) {
                if (value == 1) {
                    platform[y][x].isAvailable = true;
                    platform[y][x].color[0] = RED;
                }
                else if(value==2){
                    platform[y][x].isAvailable = true;
                    platform[y][x].lockCounter = 10;
                    platform[y][x].isLocked = true;
                    platform[y][x].isActive = true;
                    platform[y][x].color[0] = (Color){200, 200, 200, 255};
                }
                else if(value==3){
                    platform[y][x].isAvailable = true;
                    platform[y][x].lockCounter = 35;
                    platform[y][x].isLocked = true;
                    platform[y][x].isActive = true;
                    platform[y][x].color[0] = (Color){200, 200, 200, 255};
                }
                else if(value==4){
                    platform[y][x].isActive = true;
                    platform[y][x].isAvailable = true;
                    platform[y][x].stackSize = 5 ;
                    for(int i=0;i<platform[y][x].stackSize;i++){
                        if(i<(int)platform[y][x].stackSize/2){
                            platform[y][x].color[i]=RED;
                        }
                        else{
                            platform[y][x].color[i]=GREEN;
                        }
                    }

                }
                else if(value==5){
                    platform[y][x].isActive = true;
                    platform[y][x].isAvailable = true;
                    platform[y][x].stackSize = 6 ;
                    for(int i=0;i<platform[y][x].stackSize;i++){
                        if(i<platform[y][x].stackSize/2){
                            platform[y][x].color[i] = ColorBrightness(DARKGRAY,0.3f);
                        }
                        else{
                            platform[y][x].color[i] = MAGENTA;
                        }
                    }
                }
                else if(value==6){
                    platform[y][x].isActive = true;
                    platform[y][x].isAvailable = true;
                    platform[y][x].stackSize = 6 ;
                    for(int i=0;i<platform[y][x].stackSize;i++){
                        if(i<platform[y][x].stackSize/2){
                            platform[y][x].color[i] = ColorBrightness(DARKGRAY,0.3f);
                        }
                        else{
                            platform[y][x].color[i] = YELLOW;
                        }
                    }
                }
                else if(value==7){
                    platform[y][x].isActive = true;
                    platform[y][x].isAvailable = true;
                    platform[y][x].stackSize = 12 ;
                    for(int i=0;i<platform[y][x].stackSize;i++){
                        if(i<platform[y][x].stackSize/6){
                            platform[y][x].color[i] = ColorBrightness(DARKGRAY,0.3f);
                        }
                        else if(i<2*platform[y][x].stackSize/6){
                            platform[y][x].color[i] = MAGENTA;
                        }
                        else if(i<=3*platform[y][x].stackSize/6){
                            platform[y][x].color[i] = GREEN;
                        }
                        else if(i<=4*platform[y][x].stackSize/6){
                            platform[y][x].color[i] = YELLOW;
                        }
                        else if(i<=5*platform[y][x].stackSize/6){
                            platform[y][x].color[i] = RED;
                        }
                        else if(i<=platform[y][x].stackSize){
                            platform[y][x].color[i] = BLUE;
                        }
                    }
                }
            }
        }
    }

    fclose(file);
}
// ourLibrary.c içine bunu yapıştır:
void DrawScoreBar(GameAssets *ast, float value, float maxValue, int x, int y, int width, int height)
{
    // 0'a bölünme hatasını önlemek için güvenlik kontrolü
    if (maxValue <= 0.0f) maxValue = 1.0f; 

    float ratio = value / maxValue;
    if (ratio > 1.0f) ratio = 1.0f;
    if (ratio < 0.0f) ratio = 0.0f;

    DrawRectangle(x, y, width, height, GRAY);
    DrawRectangle(x, y, (int)(width * ratio), height, ast->_Colors.barColor);
    DrawRectangleLines(x, y, width, height, BLACK);
}
void IncreaseScoreBar(GameAssets *ast){
    ast->_Colors.barColor = RED;
    
    // Pointer değil, doğrudan değer kullanılıyor
    ast->_floats.scoreBarValue += (ast->_integers.score - ast->_floats.scoreBarValue) * ast->_floats.speed * GetFrameTime(); 
    
    // score == 0 yerine struct içindeki score kontrol ediliyor
    if(ast->_integers.score == 0) { 
        ast->_floats.scoreBarValue = 0.0f;
    }
    
    if(ast->_floats.scoreBarValue > ast->_floats.maxScoreBar * 0.6f) ast->_Colors.barColor = ORANGE;
    if(ast->_floats.scoreBarValue >= ast->_floats.maxScoreBar * 0.8f){
        ast->_Colors.barColor = GREEN;
    }
    if(ast->_floats.scoreBarValue > ast->_floats.maxScoreBar) ast->_floats.scoreBarValue = ast->_floats.maxScoreBar;
}

void CoinPanel(GameAssets* ast,int PanelPosX,int PanelPosY){
    ast->_rectangles.Panel.x=PanelPosX;
    ast->_rectangles.Panel.y=PanelPosY;
    // --- COIN HESAPLAMA ---
    SetSoundVolume(ast->coinSound,0.5f);
    ast->_integers.ScoreCoin = ast->_integers.score * 5.0f;
    ast->_integers.TimeCoin = ast->_floats.TotalPlayTime/2.0f;
    ast->_integers.TotalCoin = ast->_integers.ScoreCoin+ast->_integers.TimeCoin;
    if (ast->_floats.displayScoreCoin < ast->_integers.ScoreCoin) {
        if(!IsSoundPlaying(ast->coinSound))PlaySound(ast->coinSound);
        if(ast->_integers.ScoreCoin>=0){
            ast->_floats.displayScoreCoin += GetFrameTime() * 150;
        }
        else if(ast->_integers.ScoreCoin>=500){
            ast->_floats.displayScoreCoin += GetFrameTime() * 225;
        }
        else if(ast->_integers.ScoreCoin>=1000){
            ast->_floats.displayScoreCoin += GetFrameTime() * 350;
        }
        if (ast->_floats.displayScoreCoin > ast->_integers.ScoreCoin)
            ast->_floats.displayScoreCoin = ast->_integers.ScoreCoin;
    }
    if (ast->_floats.displayTimeCoin < ast->_integers.TimeCoin&&ast->_floats.displayScoreCoin==ast->_integers.ScoreCoin) {
        if(!IsSoundPlaying(ast->coinSound))PlaySound(ast->coinSound);
        ast->_floats.displayTimeCoin += GetFrameTime() * 85;
        if (ast->_floats.displayTimeCoin > ast->_integers.TimeCoin)
            ast->_floats.displayTimeCoin = ast->_integers.TimeCoin;
    }
    if (ast->_floats.displayTotalCoin < ast->_integers.TotalCoin&&ast->_floats.displayTimeCoin==ast->_integers.TimeCoin) {
        ast->_floats.displayTotalCoin += GetFrameTime() * 400;
        if (ast->_floats.displayTotalCoin > ast->_integers.TotalCoin)
            ast->_floats.displayTotalCoin = ast->_integers.TotalCoin;
    }
    DrawRectangleRounded(ast->_rectangles.Panel,0.2f,10,(Color){20, 20, 30, 175});
    DrawRectangleRoundedLines(ast->_rectangles.Panel, 0.2f, 10, (Color){20, 20, 30, 175});
    DrawTexture(ast->PanelPlayIcon,ast->_rectangles.Panel.x+275.0f,ast->_rectangles.Panel.y+35.0f,WHITE);
    DrawTexture(ast->PanelPlayIcon,ast->_rectangles.Panel.x+250.0f,ast->_rectangles.Panel.y+95.0f,WHITE);
    DrawTexture(ast->CoinIcon,ast->_rectangles.Panel.x+375,ast->_rectangles.Panel.y+32,WHITE);
    DrawTexture(ast->CoinIcon,ast->_rectangles.Panel.x+340,ast->_rectangles.Panel.y+92,WHITE);
    DrawTextureEx(ast->CoinIcon,(Vector2){ast->_rectangles.Panel.x+250,ast->_rectangles.Panel.y+210},0,1.05f,WHITE);
    

    DrawTextEx(ast->_Fonts.Font4,TextFormat("TOTAL SCORE : %d ",ast->_integers.score),(Vector2){ast->_rectangles.Panel.x+10.0f,ast->_rectangles.Panel.y+35},28,1.0f,YELLOW);
    
    DrawTextEx(ast->_Fonts.Font4,TextFormat("TOTAL TIME : %d ",(int)ast->_floats.TotalPlayTime),(Vector2){ast->_rectangles.Panel.x+10.0f,ast->_rectangles.Panel.y+95},28,1.0f,YELLOW);

    DrawTextEx(ast->_Fonts.Font4,TextFormat("   %d",(int)ast->_floats.displayScoreCoin),(Vector2){ast->_rectangles.Panel.x+290.0f,ast->_rectangles.Panel.y+35},28,1.0f,YELLOW);

    DrawTextEx(ast->_Fonts.Font4,TextFormat("   %d",(int)ast->_floats.displayTimeCoin),(Vector2){ast->_rectangles.Panel.x+265.0f,ast->_rectangles.Panel.y+95},28,1.0f,YELLOW);

    DrawTextEx(ast->_Fonts.Font4,TextFormat("%d",(int)ast->_floats.displayTotalCoin),(Vector2){ast->_rectangles.Panel.x+299.0f,ast->_rectangles.Panel.y+200},52,1.0f,YELLOW);
}


// --- 1. OYUN MANTIĞI (Fizik, Tıklamalar, Süreler, Müzik) ---
void UpdateGameState(GameAssets* ast) {
    if(!ast->flags.isMenuOpen && !ast->flags.isGameOver){
        ast->_floats.TotalPlayTime += GetFrameTime();
    }
    
    if(ast->flags.levelJustSelected){
        ResetGame(ast);      // 1. Skorları ve eldeki taşları sıfırla
        ReLoadGame(ast);     // 2. Haritayı (Grid'i) baştan diz
        ast->flags.levelJustSelected = false;
    }
    
    if (!ast->flags.isGameOver && !ast->flags.isMenuOpen) {
        UpdateHoveredCell(ast);
        HandleDragAndDrop(ast);
        HandleHoverSound(ast);
        UpdateWaitSlotsCell(ast);
        SetColorAccDayCycle(ast);
        DayCycle(ast);

        // ---Game Over ve Skor Kaydı ---
        if(!ast->flags.isGameOver && isGridFull(ast)){
            SaveScore(ast);
            ast->flags.isGameOver = true;
            ast->world.currentState = STATE_GAME_OVER;
        }
    }
    
    // --- Menü ve Müzik Güncellemeleri ---
    UpdateGameMusic(ast);
    CheckMenuStatus(ast);
    HandleMenuButtonClicks(ast);
    ReturnMenu(ast, &ast->world.currentState);
    SetSoundsVolume(ast);
    SetMusicsVolume(ast);
}

// --- 2. OYUN ÇİZİMİ (Ekrana Basılan Her Şey) ---
void DrawGameState(GameAssets* ast) {
    BeginDrawing();
    IncreaseScoreBar(ast);
    
    // --- Sanal Tuvale Çizim (Blur için) ---
    BeginTextureMode(ast->target);
    SetTheme(ast);
    DrawScoreBar(ast, ast->_floats.scoreBarValue, ast->_floats.maxScoreBar, 30, 200, 400, 30);
    DrawText(TextFormat("%d/%d", (int)ast->_floats.scoreBarValue, (int)ast->_floats.maxScoreBar), 200, 205, 30, BLACK);
    
    DrawTexture(ast->PlayIcon, ast->_rectangles.PlayIconBounds.x, ast->_rectangles.PlayIconBounds.y, ast->_Colors.playColor);
    DrawTexture(ast->PauseIcon, ast->_rectangles.PauseIconBounds.x, ast->_rectangles.PauseIconBounds.y, ast->_Colors.pauseColor);
    
    UpdateCellColors(ast);
    TimedMessage(ast, ast->_integers.screenWidth - 500, ast->_integers.screenHeight - 50, 35, 3.0f, "The place already occupied!");
    DrawGameGrid(ast);
    UpdateAndDrawFlyingHexes(ast);
    DrawWaitArea(ast);
    refreshGame(ast);

    DrawDayCycle(ast);
    PlayDayCycle(ast);
    ast->flags.prevDayState = ast->flags.isMorning;

    if (ast->flags.isMenuOpen) DrawCircleToSelect(ast);
    RefillWaitSlots(ast);
    EndTextureMode();

    // --- Gerçek Ekrana Basım ve Blur ---
    if (ast->flags.isMenuOpen) {
        BeginShaderMode(ast->blurShader);
        DrawTextureRec(ast->target.texture, (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height }, (Vector2){ 0, 0 }, WHITE);
        EndShaderMode();
        
        DrawRectangle(0, 0, 1700, 950, Fade(RAYWHITE, 0.3f));
    } else {
        DrawTextureRec(ast->target.texture, (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height }, (Vector2){ 0, 0 }, WHITE);
    }
    
    // Arayüz en son çizilir
    DrawMenuUI(ast);
    EndDrawing();
}

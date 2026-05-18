#include "ourLibrary.h"
#include<math.h>
#include <time.h>
#include <string.h> 
#include <stdio.h>

void LoadGameAssets(GameAssets *ast){
    float totalItems = 60.0f; // Koddaki toplam DrawLoadingScreen sayısı kadar bir sayı yaz
    float currentItem = 0.0f;
    //-----------------------------WORLD-----------------------------
    ast->world.currentState=STATE_START_SCREEN;

    ast->world.playerName[0] = '\0'; // Kullanıcının ismini tutacak dizi
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.virtualScreenWidth = 1700.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.virtualScreenHeight = 950.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------INTEGERS-----------------------------
    ast->_integers.screenWidth = (int)ast->_floats.virtualScreenWidth;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.screenHeight = (int)ast->_floats.virtualScreenHeight;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.selectedLevel = -1;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.score = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.hoverX = -1;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.hoverY = -1;    
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.lastHoveredX = -1;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.lastHoveredY = -1;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.selectedSlotIndex = -1;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.ScoreCoin = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.TimeCoin = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.TotalCoin = ast->_integers.TimeCoin+ast->_integers.ScoreCoin;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.letterCount = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.CoinWidth = 30;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.CoinHeight =30;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.moveSourceX = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.moveSourceY = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.totalStack = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.CCJPrice =50;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.MJPrice =90;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.DJPrice =150;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    
    ast->_integers.comboCount = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_integers.reviveEffectState = 0;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------FLOATS-----------------------------
    ast->_floats.MessageTimer = 10.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.MessageTimerD = 10.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.padding = 0.15f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.gameAreaHeight = ast->_integers.screenHeight * 0.65f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.usableWidth = ast->_integers.screenWidth * (1.0f - ast->_floats.padding);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.usableHeight = ast->_floats.gameAreaHeight * (1.0f - ast->_floats.padding);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.reviveAlpha = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.scoreBarValue = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.targetScoreValue = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.maxScoreBar = 100.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.hexRadiusX = ast->_floats.usableWidth / (COLS * 2.5f);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.hexRadiusY = ast->_floats.usableHeight / (ROWS * 2.2f);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.hexRadius = (ast->_floats.hexRadiusX < ast->_floats.hexRadiusY ? ast->_floats.hexRadiusX : ast->_floats.hexRadiusY)*1.2; 
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.hexSpacingX = ast->_floats.hexRadius * 1.51f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.hexSpacingY = ast->_floats.hexRadius * 1.795f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.gridWidth = (COLS - 1) * ast->_floats.hexSpacingX;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.gridHeight = (ROWS - 1) * ast->_floats.hexSpacingY + ast->_floats.hexSpacingY / 2.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.startX = (ast->_integers.screenWidth - ast->_floats.gridWidth) / 2.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.startY = (ast->_integers.screenHeight * 0.40f) - (ast->_floats.gridHeight / 2.0f);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.thickness = 5.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.timeSinceLastMove = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.TotalPlayTime = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.displayScoreCoin = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.displayTimeCoin = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.displayTotalCoin = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.circleColorRadius = 13.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_floats.comboTimer = 0.0f;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------TEXTURE2D-----------------------------
    ast-> MusicOff = LoadIcon("icon\\MusicOff.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> MusicOn = LoadIcon("icon\\MusicOn.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> MenuExitIcon = LoadIcon("icon\\ExitButton.png",120,120);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> nightBG = LoadTexture("icon\\nightBG.jpg");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> morningBG = LoadTexture("icon\\morningBG.jpg");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> settingsIcon = LoadIcon("icon\\SettingIcon.png",60,60);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> SoundIcon = LoadIcon("icon\\VolumeIcon.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> previousIcon = LoadIcon("icon\\previousIcon.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> refreshIcon = LoadIcon("icon\\refreshIcon.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> hexagonnumberIcon = LoadIcon("icon\\hexagonnumberIcon.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> falsehexagonnumberIcon = LoadIcon("icon\\falsehexagonnumberIcon.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> MuteIcon = LoadIcon("icon\\mute.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> SunIcon = LoadIcon("icon\\sun.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> MoonIcon = LoadIcon("icon\\half-moon.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> diamondIcon = LoadIcon("icon\\diamond.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> swordIcon = LoadIcon("icon\\sword.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> heartIcon = LoadIcon("icon\\heart.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> lightningIcon = LoadIcon("icon\\flash.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> skullIcon = LoadIcon("icon\\skull.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> fireIcon = LoadIcon("icon\\fire.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> levelMapIcon = LoadIcon("icon\\old-map.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> gameOverIcon = LoadIcon("icon\\grave.png",250,250);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> homeIcon = LoadIcon("icon\\home.png",75,75);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> retryIcon = LoadIcon("icon\\retry.png",75,75);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> LevelSelectionPage = LoadTexture("icon\\LevelSelectionPage2.png");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> level1 = LoadIcon("icon\\level1.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> level2 = LoadIcon("icon\\level2.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> level3 = LoadIcon("icon\\level3.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> level4 = LoadIcon("icon\\level4.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> level5 = LoadIcon("icon\\level5.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> hexLock = LoadIcon("icon\\hexlock.png",36,36);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> ScoreListIcon = LoadIcon("icon\\ScoreListIcon.png",130,130);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> ScoreList_1_st=LoadIcon("icon\\rank1.png",36,36);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> ScoreList_2_nd=LoadIcon("icon\\rank2.png",36,36);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> ScoreList_3_rd=LoadIcon("icon\\rank3.png",36,36);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> hexaIcon  = LoadIcon("icon\\3dhexagon.png", (int)(ast->_floats.hexRadius * 2.0f), (int)(ast->_floats.hexRadius * 1.8f));
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> PlayIcon  = LoadIcon("icon\\play.png",36,36);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> PauseIcon = LoadIcon("icon\\pause.png",36,36);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> PanelPlayIcon = LoadIcon("icon\\PanelPlay.png",23,23);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> CoinIcon = LoadIcon("icon\\Coin.png",ast->_integers.CoinWidth,ast->_integers.CoinHeight);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> DestroyJoker = LoadIcon("icon\\DestroyJoker.png",70,70);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> ChangeColorJoker = LoadIcon("icon\\ChangeColorJoker.png",70,70);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> MoveJoker = LoadIcon("icon\\MoveJoker.png",119,70);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> greenBrush = LoadIcon("icon\\greenBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> blueBrush = LoadIcon("icon\\blueBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> magentaBrush = LoadIcon("icon\\magentaBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> yellowBrush = LoadIcon("icon\\yellowBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> redBrush = LoadIcon("icon\\redBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> grayBrush = LoadIcon("icon\\grayBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> blankBrush = LoadIcon("icon\\blankBrush.png",50,50);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> hexLockUI = LoadIcon("icon\\hexlock.png",60,60);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> WinIcon = LoadIcon("icon\\WinIcon.png",250,250);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> bee = LoadIcon("icon\\bee.png",200,200);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> character = LoadTexture("icon\\Idle_2.png");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> Owlet = LoadTexture("icon\\OwletMonster.png");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> brush = ast->blankBrush;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> ScoreBarHexagon = LoadIcon("icon\\ScoreBarHexagon.png",(int)(ast->_floats.hexRadius * 2.0f), (int)(ast->_floats.hexRadius * 1.8f));
    currentItem++; DrawLoadingScreen(currentItem / totalItems);


    //-----------------------------SOUNDS-----------------------------
    ast-> mergeSound = LoadSound("SoundEffects\\mergeSound.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> hoverSound = LoadSound("SoundEffects\\HoverSound.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> holdSound = LoadSound("SoundEffects\\hold.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> releaseSound = LoadSound("SoundEffects\\release.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> settingsOpenSound = LoadSound("SoundEffects\\settingsOpen.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> settingsCloseSound = LoadSound("SoundEffects\\settingsClose.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> refreshGameSound = LoadSound("SoundEffects\\refreshGame.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> morningSound = LoadSound("SoundEffects\\SunSoundEffect.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> nightSound = LoadSound("SoundEffects\\NightSoundEffect.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> errorSound = LoadSound("SoundEffects\\Error.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> RIPSound = LoadSound("SoundEffects\\RIPSound.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> coinSound = LoadSound("SoundEffects\\CoinSound.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> colorExists = LoadSound("SoundEffects\\ColorExists.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> paintSound = LoadSound("SoundEffects\\paintSound.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast-> sis = LoadSound("SoundEffects\\sis.wav");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------MUSICS-----------------------------
    ast-> BackGroundMusic = AddMusic("Music\\Snowman.mp3");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);

    //-----------------------------RenderTexture2D-----------------------------
    ast-> target = LoadRenderTexture(ast->_floats.virtualScreenWidth,ast->_floats.virtualScreenHeight); 
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------SHADER-----------------------------
    ast-> blurShader = LoadShader(0, "resources\\blur.fs.txt");
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------BOOLEANS-----------------------------
    ast->flags.levelJustSelected = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.pageSwitch        = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isGameOver        = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isGameOverRetry   = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isMenuOpen        = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isMusicPlay       = true;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isHGNIconSelected = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isPREIconSelected = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isSNDIconSelected = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isREFIconSelected = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isMorning         = true;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.firstEnter        = true;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.panelReady        = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isDJSelected      = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isMJSelected      = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isCCJSelected     = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->flags.isMoveSourceSelected = false;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------COLORS-----------------------------
    ast->_Colors.GridColor  = (Color){235, 235, 235, 255}; // Varsayılan açık gri
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_Colors.ScoreColor = DARKBLUE;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_Colors.barColor   = RED;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_Colors.playColor  = ColorAlpha(DARKBLUE, 0.7f);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_Colors.pauseColor = GRAY;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_Colors.JokerSelection = BLANK;
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------FONTS-----------------------------
    // Fontu 150 piksel (Çok Yüksek Çözünürlükte) yüklüyoruz
    ast->_Fonts.Font4 = LoadFontEx("Fonts\\Russo_One.ttf", 150, 0, 0);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    
    // Yazı küçültüldüğünde tırtıklanmasın, cam gibi pürüzsüz dursun diye Bilinear Filtre ekliyoruz!
    SetTextureFilter(ast->_Fonts.Font4.texture, TEXTURE_FILTER_BILINEAR);
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    //-----------------------------RECTANGLES-----------------------------
    Vector2 PlayIconPos = {5,905};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    Vector2 PauseIconPos= {45,905};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.WholeScreenBounds = (Rectangle){0,0,ast->_integers.screenWidth,ast->_integers.screenHeight};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.settingsBtnBounds = (Rectangle){ ast->_integers.screenWidth - 80, 30, 60, 60 };
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.MusicOnOffBtnBounds = (Rectangle){ast->_integers.screenWidth - 75, 100, 50, 50};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.soundBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 160, 50, 50 }; 
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.previousBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 220, 50, 50 };  
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.refreshBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 280, 50, 50 };
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.hexagonnumberBtnBounds = (Rectangle){ ast->_integers.screenWidth - 75, 340, 50, 50 };     
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.WholeMenuBounds = (Rectangle){ast->_integers.screenWidth-80, 100, 80, 300};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.dayCylceBtnBounds = (Rectangle){ ast->_integers.screenWidth - 1670, 30, ast->MoonIcon.width,ast->MoonIcon.height };
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.PlayIconBounds =(Rectangle) {PlayIconPos.x,PlayIconPos.y,(float)ast->PlayIcon.width,(float)ast->PlayIcon.height};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.PauseIconBounds = (Rectangle){PauseIconPos.x,PauseIconPos.y,(float)ast->PauseIcon.width,(float)ast->PauseIcon.height};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.Panel = (Rectangle){ast->_integers.screenWidth/2-300,ast->_integers.screenHeight/2-75,600,350};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.homeBtn = (Rectangle){ ast->_integers.screenWidth/2 - 125,ast->_integers.screenHeight-80, (float)ast->homeIcon.width, (float)ast->homeIcon.height };
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.retryBtn = (Rectangle){ ast->_integers.screenWidth/2 + 105, ast->_integers.screenHeight-78, (float)ast->retryIcon.width, (float)ast->retryIcon.height }; 
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    
    ast->_rectangles.MoveJokerBounds = (Rectangle){ast->_integers.screenWidth-250,ast->_integers.screenHeight-200,80,170};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.ChangeColorJokerBounds = (Rectangle){ast->_rectangles.MoveJokerBounds.x+88,ast->_integers.screenHeight-200,80,170};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.DestroyJokerBounds = (Rectangle){ast->_rectangles.MoveJokerBounds.x-88,ast->_integers.screenHeight-200,80,170};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);

    ast->_rectangles.MenuExitIconBounds = (Rectangle){ast->_integers.screenWidth/2+150,ast->_integers.screenHeight/2-135,130,130};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.ScoreListBounds =(Rectangle) {ast->_integers.screenWidth/2-70,ast->_integers.screenHeight/2-135,130,130};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.MenuLevelIconBounds = (Rectangle){ast->_integers.screenWidth/2-290,ast->_integers.screenHeight/2-135,130,130};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);
    ast->_rectangles.renderRec = (Rectangle){0, 0, 1700, 950};
    currentItem++; DrawLoadingScreen(currentItem / totalItems);

    ast->world.currentState = STATE_START_SCREEN;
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
    UnloadTexture(ast->DestroyJoker);
    UnloadTexture(ast->ChangeColorJoker);
    UnloadTexture(ast->MoveJoker);
    UnloadTexture(ast->greenBrush);
    UnloadTexture(ast->blueBrush);
    UnloadTexture(ast->grayBrush);
    UnloadTexture(ast->redBrush);
    UnloadTexture(ast->yellowBrush);
    UnloadTexture(ast->magentaBrush);
    UnloadTexture(ast->blankBrush);
    UnloadTexture(ast->WinIcon);
    UnloadTexture(ast->hexLockUI);
    UnloadTexture(ast->Owlet);
    UnloadTexture(ast->character);
    UnloadTexture(ast->ScoreBarHexagon);
    UnloadTexture(ast->bee);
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
    UnloadSound(ast->colorExists);
    UnloadSound(ast->paintSound);
    UnloadSound(ast->sis);
    //MUSIC
    UnloadMusicStream(ast->BackGroundMusic);
    //BLUR
    UnloadShader(ast->blurShader);
    UnloadRenderTexture(ast->target);
    //FONT
    UnloadFont(ast->_Fonts.Font4);

    //Bütün sesler RAM'den silindikten sonra cihazın fişini çekiyoruz!
    CloseAudioDevice();
}
void DrawMainMenu(GameAssets *ast) {
    // 1. ADIM: FARE KOORDİNATLARINI SANAL DÜNYAYA DÖNÜŞTÜR
    Vector2 Mouse = GetVirtualMousePosition(ast); 
    ast->_rectangles.ScoreListBounds =(Rectangle) {ast->_integers.screenWidth/2-70,ast->_integers.screenHeight/2-135,130,130};
    // BAŞLIK AYARLARI
    const char* title = "HEXA SORT";
    int titleFont = 135;
    Color titleColor = RED;
    
    // BAŞLIĞI KUSURSUZ ORTALAMAK İÇİN MATEMATİK
    int titleWidth = MeasureText(title, titleFont);
    int titleX = (ast->_integers.screenWidth - titleWidth) / 2; // Tam orta nokta
    int titleY = 200; // Ekranın üstünden 200 piksel aşağıda

    // 2. ADIM: GERÇEK EKRAN ÇİZİMİNİ BAŞLAT
    BeginDrawing();
        ClearBackground(BLACK); // Letterbox boşlukları için

        // 3. ADIM: SANAL DOKUYA (TARGET) ÇİZİM
        BeginTextureMode(ast->target);
            ClearBackground(RAYWHITE); 
            
            // 1. BAŞLIK ÇİZİMİ (Dinamik Ortalanmış)
            DrawText(title, titleX, titleY, titleFont, titleColor);
            
            // 2. İKONLARI ÇİZ
            DrawTexture(ast->MenuExitIcon, ast->_rectangles.MenuExitIconBounds.x, ast->_rectangles.MenuExitIconBounds.y, WHITE);
            DrawTexture(ast->levelMapIcon, ast->_rectangles.MenuLevelIconBounds.x, ast->_rectangles.MenuLevelIconBounds.y, WHITE);
            DrawTexture(ast->ScoreListIcon, ast->_rectangles.ScoreListBounds.x, ast->_rectangles.ScoreListBounds.y, WHITE);
            
            // 3. ALT METİNLERİ İKONLARIN ALTINA KUSURSUZ ORTALA
            float textYOffset = 140.0f; // Yazı ikonun ne kadar aşağısında duracak
            
            // Level Map Yazısı
            const char* levelText = "Level Map";
            Vector2 levelSize = MeasureTextEx(ast->_Fonts.Font4, levelText, 30, 1.0f);
            float levelX = ast->_rectangles.MenuLevelIconBounds.x + (ast->_rectangles.MenuLevelIconBounds.width / 2.0f) - (levelSize.x / 2.0f);
            DrawTextEx(ast->_Fonts.Font4, levelText, (Vector2){ levelX, ast->_rectangles.MenuLevelIconBounds.y + textYOffset }, 35, 1.0f, BLACK);

            // Score List Yazısı
            const char* scoreText = "Score List";
            Vector2 scoreSize = MeasureTextEx(ast->_Fonts.Font4, scoreText, 30, 1.0f);
            float scoreX = ast->_rectangles.ScoreListBounds.x + (ast->_rectangles.ScoreListBounds.width / 2.0f) - (scoreSize.x / 2.0f);
            DrawTextEx(ast->_Fonts.Font4, scoreText, (Vector2){ scoreX, ast->_rectangles.ScoreListBounds.y + textYOffset }, 35, 1.0f, BLACK);

            // Exit Yazısı
            const char* exitText = "Exit";
            Vector2 exitSize = MeasureTextEx(ast->_Fonts.Font4, exitText, 30, 1.0f);
            float exitX = ast->_rectangles.MenuExitIconBounds.x + (ast->_rectangles.MenuExitIconBounds.width / 2.0f) - (exitSize.x / 2.0f);
            DrawTextEx(ast->_Fonts.Font4, exitText, (Vector2){ exitX, ast->_rectangles.MenuExitIconBounds.y + textYOffset }, 35, 1.0f, BLACK);
            
            // COIN GÖSTERGESİ
            DrawCoinHUD(ast);
            
        EndTextureMode(); // Sanal doku çizimi bitti

        // 4. ADIM: SANAL DOKUYU GERÇEK EKRANA YANSIT
        DrawTexturePro(ast->target.texture, 
            (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height }, 
            ast->_rectangles.renderRec, 
            (Vector2){ 0, 0 }, 0.0f, WHITE);
            
    EndDrawing(); 

    // 5. ADIM: TIKLAMA KONTROLLERİ
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(Mouse, ast->_rectangles.MenuExitIconBounds)) {
            CloseWindow();
        }
        else if (CheckCollisionPointRec(Mouse, ast->_rectangles.ScoreListBounds)) {
            ast->_integers.previousState = ast->world.currentState;
            ast->world.currentState = STATE_HIGHSCORE;
        }
        else if (CheckCollisionPointRec(Mouse, ast->_rectangles.MenuLevelIconBounds)) {
            ast->_integers.previousState = ast->world.currentState;
            ast->world.currentState = STATE_LEVEL_SELECTION;
            ast->flags.pageSwitch = true;
        }
    }
}
Vector2 GetVirtualMousePosition(GameAssets* ast) {
    Vector2 realMouse = GetMousePosition();
    Vector2 virtualMouse = { 0 };

    // Gerçek fareyi, sanal ekranın render edildiği alana (renderRec) göre oranla
    virtualMouse.x = (realMouse.x - ast->_rectangles.renderRec.x) * (ast->_floats.virtualScreenWidth / ast->_rectangles.renderRec.width);
    virtualMouse.y = (realMouse.y - ast->_rectangles.renderRec.y) * (ast->_floats.virtualScreenHeight / ast->_rectangles.renderRec.height);

    // Fare sanal ekranın dışına (siyah boşluklara) çıkarsa sınırla
    virtualMouse.x = fmaxf(0, fminf(virtualMouse.x, ast->_floats.virtualScreenWidth));
    virtualMouse.y = fmaxf(0, fminf(virtualMouse.y, ast->_floats.virtualScreenHeight));

    return virtualMouse;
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
    float totalWidth = (WAIT_SLOT_COUNT-1) * waitSlotGap;
    float waitSlotStartX = (ast->_integers.screenWidth - totalWidth) / 2.0f;
    float waitSlotY = ast->_integers.screenHeight * 0.82f;

    for (int i = 0; i < WAIT_SLOT_COUNT; i++) {
        ast->world.waitSlots[i].position = (Vector2){ waitSlotStartX + (i * waitSlotGap), waitSlotY };
        ast->world.waitSlots[i].radius = ast->_floats.hexRadius * 1.1f;
        ast->world.waitSlots[i].color[0] = DARKGRAY; // Dizi yapısına uygun hale getirildi
        ast->world.waitSlots[i].basePosition = ast->world.waitSlots[i].position;
    }   

    // HEXAGONS (Dizisel yapıya uygun güncelleme)
    for (int i = 0; i < WAIT_SLOT_COUNT; i++) {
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
    Color usedTopColors[WAIT_SLOT_COUNT];
    int usedCount = 0;
    int counter = 0;
    for (int k = 0; k < WAIT_SLOT_COUNT; k++) {
        if (!ast->world.activeHexagons[k].isActive) counter++;
    }

    if (counter == WAIT_SLOT_COUNT) {
                for (int i = 0; i < WAIT_SLOT_COUNT; i++) {
                
            ast->world.activeHexagons[i].isActive = true;
            ast->world.activeHexagons[i].offset = (Vector2){ 0, -ast->_floats.hexRadius * 0.2f };
            ast->world.activeHexagons[i].stackSize = GetBalancedStackSize();
            ast->world.activeHexagons[i].isSelected = false;
                
            if (ast->world.activeHexagons[i].stackSize > 10) 
                ast->world.activeHexagons[i].stackSize = 10;
                
            Color topColor;
                
            do {
                if (ast->world.activeHexagons[i].stackSize >= WAIT_SLOT_COUNT) {
                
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
                else if(!ast->flags.isMorning){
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
                //Lock Prices 
                if(ast->world.platform[y][x].isMoneyLocked){
                    int PriceX=ast->world.platform[y][x].position.x;
                    int PriceY=ast->world.platform[y][x].position.y;
                    if(ast->_integers.savedCoins>=ast->world.platform[y][x].LockPrice){
                        ast->_Colors.MoneyLockPriceColor=GOLD;
                    }
                    else{
                        ast->_Colors.MoneyLockPriceColor=RED;
                    }
                    DrawTextureEx(ast->CoinIcon,(Vector2){PriceX-20,PriceY-30},0.0f,1.2f,WHITE);
                    DrawTextEx(ast->_Fonts.Font4,TextFormat("%d",ast->world.platform[y][x].LockPrice),(Vector2){PriceX-16,PriceY+18},28,1.0f,ast->_Colors.MoneyLockPriceColor);
                }

                // 2. YIĞINI (STACK) ÇİZME
                if (ast->world.platform[y][x].isActive) {
                    int currentStackSize = ast->world.platform[y][x].stackSize;
                    int TopColorStack = 1;
                    if(currentStackSize>0){
                        Color topColor=ast->world.platform[y][x].color[currentStackSize-1];
                        for(int p=currentStackSize-2;p>=0;p--){
                            if(ColorIsEqual(topColor,ast->world.platform[y][x].color[p])){
                                TopColorStack++;
                            }
                            else{
                                break;
                            }
                        }
                    }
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
                            if(!ast->flags.isHGNIconSelected) {
                                DrawTextEx(ast->_Fonts.Font4,TextFormat("%d", TopColorStack),
                                (Vector2){currentIconX + ast->hexaIcon.width/2 - 5,
                                currentIconY + ast->hexaIcon.height/2 - 10},
                                23.6f,1.0f, BLACK);
                            }
                            else if(ast->flags.isHGNIconSelected){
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
    for (int i = 0; i < WAIT_SLOT_COUNT; i++) {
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
                p = GetVirtualMousePosition(ast);
                // Fare imlecinin yığının en altına değil, ortasına gelmesi için ufak bir düzeltme:
                p.y += (ast->world.activeHexagons[i].stackSize * ast->_floats.thickness) / 2.0f; 
            }
            int currentStackSize = ast->world.activeHexagons[i].stackSize;
            int TopColorStack = 1;
            if(currentStackSize>0){
                Color topColor = ast->world.activeHexagons[i].color[ast->world.activeHexagons[i].stackSize-1];
                for(int p=currentStackSize-2;p>=0;p--)
                if(ColorIsEqual(topColor,ast->world.activeHexagons[i].color[p])){
                    TopColorStack++;
                }
                else{
                    break;
                }
            }
            // Yığını çizme döngüsü (Senin eski kodunla tamamen aynı)
            for (int s = 0; s < ast->world.activeHexagons[i].stackSize; s++) {
                float yOffset = s * 2.5f;   
                Vector2 currentPos = { p.x,  -yOffset + p.y - (s * ast->_floats.thickness) };
                
                int currentIconX = (int)(currentPos.x - (ast->hexaIcon.width / 2.0f));
                int currentIconY = (int)(currentPos.y - (ast->hexaIcon.height / 2.0f));

                Color layerColor = ast->world.activeHexagons[i].color[s]; 
                
                if (s < ast->world.activeHexagons[i].stackSize - 1) {
                    layerColor = ColorBrightness(layerColor, -0.05f); 
                }

                DrawTexture(ast->hexaIcon, currentIconX, currentIconY, layerColor);
                
                if (s == ast->world.activeHexagons[i].stackSize - 1) {
                   //DrawTexture(ast->hexaIcon, currentIconX, currentIconY, Fade(RAYWHITE, 0.2f));
                   if(!ast->flags.isHGNIconSelected)
                {
                    DrawTextEx(ast->_Fonts.Font4,TextFormat("%d",TopColorStack),
                    (Vector2){currentIconX + ast->hexaIcon.width/2 - 5,
                    currentIconY + ast->hexaIcon.height/2 - 10},
                    23.6f,1.0f,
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
    
    Vector2 mousePos = GetVirtualMousePosition(ast);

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
        if(CheckCollisionPointRec(GetVirtualMousePosition(ast),ast->_rectangles.PlayIconBounds)){
            ast->flags.isMusicPlay = true;
        }
        else if(CheckCollisionPointRec(GetVirtualMousePosition(ast),ast->_rectangles.PauseIconBounds)){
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
Texture2D LoadIcon(const char* FileName, int Width, int Height) {
    Image image = LoadImage(FileName);
    
    // 🚨 KRİTİK GÜVENLİK KONTROLÜ: Resim gerçekten yüklendi mi?
    if (image.data != NULL) {
        ImageResize(&image, Width, Height);
    } else {
        // Eğer resim bulunamazsa konsola kırmızı bir hata yazdır!
        TraceLog(LOG_ERROR, "RESIM BULUNAMADI VEYA YUKLENEMEDI: %s", FileName);
    }
    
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
    
    Vector2 mousePos = GetVirtualMousePosition(ast);

    //  (TUTMA İŞLEMİ)
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (ast->_integers.selectedSlotIndex == -1) { 
            for (int i = 0; i < WAIT_SLOT_COUNT; i++) {
                if (ast->world.activeHexagons[i].isActive) {
                    
                    float topStackY = ast->world.waitSlots[i].position.y - ((ast->world.activeHexagons[i].stackSize - 1) *ast->_floats.thickness);
                    Vector2 hitboxCenter = { ast->world.waitSlots[i].position.x, topStackY };
                    
                    if (CheckCollisionPointCircle(mousePos, hitboxCenter,ast->world. waitSlots[i].radius * 1.3f)) {
                        ast->flags.isCCJSelected=false;
                        ast->flags.isMJSelected=false;
                        ast->flags.isDJSelected=false;
                        ast->flags.isMoveSourceSelected = false;
                        ast->_Colors.JokerSelection = BLANK;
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

            
            if (ast->_integers.hoverX != -1 && ast->_integers.hoverY != -1 && !ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isLocked &&ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isAvailable&&!ast->world.platform[ast->_integers.hoverY][ast->_integers.hoverX].isMoneyLocked) {
                
                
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
                    MergeBlocks(ast,ast->_integers.hoverY, ast->_integers.hoverX);
                    
                    ast->world.activeHexagons[idx].isActive = false; 
                    ast->_integers.comboCount=0;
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
    for (int i = 0; i <WAIT_SLOT_COUNT; i++)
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
        if(CheckCollisionPointRec(GetVirtualMousePosition(ast),iconRec)){
            *isIconSelected=!*isIconSelected;
        }
    }
}
bool CheckMenuStatus(GameAssets* ast){
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(GetVirtualMousePosition(ast), ast->_rectangles.settingsBtnBounds) && !ast->flags.isMenuOpen && !ast->flags.isGameOver) {
            ast->flags.isMenuOpen = true;
            if(ast->flags.isMenuOpen)PlaySound(ast->settingsOpenSound);
            if(!ast->flags.isMenuOpen)PlaySound(ast->settingsCloseSound);
        }
        else if(!CheckCollisionPointRec(GetVirtualMousePosition(ast), ast->_rectangles.WholeMenuBounds)&&ast->flags.isMenuOpen){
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
    ast->_floats.MessageTimerD += GetFrameTime();
    
    // Eğer butona basıldıysa ve süre dolduysa:
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetVirtualMousePosition(ast), ast->_rectangles.dayCylceBtnBounds) && ast->_floats.MessageTimerD >= 3.0f){  
            
            // 1. Durumu Değiştir (Sabahsa gece, geceyse sabah yap)
            ast->flags.isMorning = !ast->flags.isMorning;
            
            // 2. Durum değiştiği saniye sesi patlat!
            if (ast->flags.isMorning) {
                PlaySound(ast->morningSound);
            } else {
                PlaySound(ast->nightSound);
            }
            
            // 3. Sayacı sıfırla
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

    for (int i = 0; i < WAIT_SLOT_COUNT; i++) {
        bool isMouseOn = CheckCollisionPointCircle(GetVirtualMousePosition(ast), ast->world.waitSlots[i].position, ast->world.waitSlots[i].radius * 1.5f);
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
void MergeBlocks(GameAssets* ast, int y, int x) {
    if (!ast->world.platform[y][x].isActive || ast->world.platform[y][x].stackSize <= 0) return;

    int topIdx = ast->world.platform[y][x].stackSize - 1;
    Color topColor = ast->world.platform[y][x].color[topIdx];

    int neighbors[6][2];
    GetHexNeighbors(y, x, neighbors);

    for (int i = 0; i < 6; i++) {
        // C Dili için güvenli Matris okuması
        int ny = neighbors[i][0];
        int nx = neighbors[i][1];

        if (ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS) {
            if (ast->world.platform[ny][nx].isActive && ast->world.platform[ny][nx].stackSize > 0 && ast->world.platform[ny][nx].isAvailable) {
                
                int neighborTopIdx = ast->world.platform[ny][nx].stackSize - 1;
                Color neighborTopColor = ast->world.platform[ny][nx].color[neighborTopIdx];

                if (ColorIsEqual(neighborTopColor, topColor)) {     
                    TriggerMergeAnimation(ast, ny, nx, y, x);
                }
            }
        }
    }
}
void TriggerMergeAnimation(GameAssets* ast, int sourceY, int sourceX, int targetY, int targetX){
    if (!ast->world.platform[sourceY][sourceX].isActive || ast->world.platform[sourceY][sourceX].stackSize <= 0) return;


    // --- YENİ BUG ÇÖZÜMÜ: KARGO KİLİDİ (DELIVERY LOCK) ---
    // Eğer bu peteğe (source) doğru havada uçan BAŞKA altıgenler varsa,
    // teslimat bitene kadar bu peteğin yerinden kalkmasına (bölünmesine) izin verme!
    for (int k = 0; k < MAX_FLYING_HEX; k++) {
        if (ast->world.flyingHexes[k].isActive && ast->world.flyingHexes[k].targetY == sourceY && ast->world.flyingHexes[k].targetX == sourceX) {
            return; // Kargo bekliyor, kilitli kal ve uçma!
        }
    }

    int topIdx = ast->world.platform[sourceY][sourceX].stackSize - 1;
    Color topColor = ast->world.platform[sourceY][sourceX].color[topIdx];
    int moveCount = 1;

    // Sadece üstteki aynı renkleri say
    for(int i = topIdx - 1; i >= 0; i--) {
        if(ColorIsEqual(ast->world.platform[sourceY][sourceX].color[i], topColor)) moveCount++;
        else break;
    }

    // --- Havadaki Kuyruk (Queue) Sistemi ---
    int incoming = 0;
    for (int k = 0; k < MAX_FLYING_HEX; k++) {
        if (ast->world.flyingHexes[k].isActive && ast->world.flyingHexes[k].targetY == targetY && ast->world.flyingHexes[k].targetX == targetX) {
            incoming++;
        }
    }

    // Füzeleri havaya kaldır (Tek Tek!)
    for (int s = 0; s < moveCount; s++) {
        for (int i = 0; i < MAX_FLYING_HEX; i++) {
            if (!ast->world.flyingHexes[i].isActive) {
                ast->world.flyingHexes[i].isActive = true;
                ast->world.flyingHexes[i].color = topColor;

                int sourceStackIndex = topIdx - s;
                ast->world.flyingHexes[i].startPos = (Vector2){ ast->world.platform[sourceY][sourceX].position.x, ast->world.platform[sourceY][sourceX].position.y - (sourceStackIndex * ast->_floats.thickness) };

                // Hedefte üst üste binsinler diye yüksekliği ayarla
                int targetStackIndex = ast->world.platform[targetY][targetX].stackSize + incoming + s;
                ast->world.flyingHexes[i].targetPos = (Vector2){ast->world.platform[targetY][targetX].position.x, ast->world.platform[targetY][targetX].position.y - (targetStackIndex * ast->_floats.thickness) };

                ast->world.flyingHexes[i].progress = 0.0f;
                
                // BUG ÇÖZÜMÜ: Uçuşlar aynı anda değil, 'incoming' sayısına göre sırayla tek tek olacak!
                ast->world.flyingHexes[i].delay = (incoming + s) * 0.12f; 
                
                ast->world.flyingHexes[i].targetY = targetY;
                ast->world.flyingHexes[i].targetX = targetX;
                break;
            }
        }
    }

    // Kaynaktan eksilt
    ast->world.platform[sourceY][sourceX].stackSize -= moveCount;

    if (ast->world.platform[sourceY][sourceX].stackSize <= 0) {
        ast->world.platform[sourceY][sourceX].stackSize = 0;
        ast->world.platform[sourceY][sourceX].isActive = false;
    } else {
        // Kaynakta yeni renk açığa çıktıysa komboları başlat!
        MergeBlocks(ast, sourceY, sourceX);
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
                   MergeBlocks(ast, ty, tx);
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
                        TriggerFloatingText(ast,ast->world.platform[ty][tx].position,count,topColor,false);
                        ast->_integers.comboCount++;
                        ast->_floats.comboTimer = 0.75f;

                        ast->_integers.lastComboY = ty; 
                        ast->_integers.lastComboX = tx;
                        int neighbors[6][2];
                        GetHexNeighbors(ty, tx, neighbors);
                        int connectedCount = 0;


                        for (int n = 0; n < 6; n++) {
                            int ny = neighbors[n][0];
                            int nx = neighbors[n][1];
                            if(ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS){
                                if(ast->world.platform[ny][nx].isLocked){
                                    ast->world.platform[ny][nx].lockCounter-=count;
                                    ast->world.platform[ny][nx].lockCounter-=ast->_integers.totalStack;
                                    if(ast->world.platform[ny][nx].lockCounter<0)ast->world.platform[ny][nx].lockCounter=0;
                                    if(ast->world.platform[ny][nx].lockCounter<=0){
                                        ast->world.platform[ny][nx].isLocked = false;
                                        if (ast->_integers.selectedLevel == 2 && ny == 2 && nx == 2) {
                                            ast->_integers.savedCoins += 50; // Oyuncuya 50 altın ver!
                                            PlaySound(ast->coinSound);       // Havalı bir altın sesi çal!
                                            // ARTIK YENİ FONKSİYONU ÇAĞIRIYORUZ (isCoin = true):
                                            TriggerFloatingText(ast, ast->world.platform[ny][nx].position, 50, GOLD, true);
                                            TriggerFloatingText(ast, ast->world.platform[ny][nx].position, 50, GOLD, true);
                                        }
                                        ast->world.platform[ny][nx].isActive = false;
                                        ast->_integers.brokenLockCount++;
                                        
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
                            MergeBlocks(ast,ty,tx);
                        }
                        ast->_integers.brokenHexCount+=count;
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
void Return(GameAssets* ast){
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(GetVirtualMousePosition(ast),ast->_rectangles.previousBtnBounds)){
            SaveScore(ast);
            ResetGame(ast);
            ast->world.currentState = ast->_integers.previousState;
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
            if (ast->world.platform[y][x].isAvailable && !ast->world.platform[y][x].isLocked &&!ast->world.platform[y][x].isMoneyLocked) {
                
                // Eğer kilidi açık ve oynanabilir bir petek BOŞSA, oyun henüz bitmemiştir
                if (!ast->world.platform[y][x].isActive || ast->world.platform[y][x].stackSize == 0) {
                    return false; // Hala hamle yapılabilir yer var
                }
            }
            
        }
    }
    
    return true; // Boş yer yok, uçan altıgen yok ve patlayacak aynı renkli 10'lu kalmadı: GAME OVER!
}
void GameOverScreen(GameAssets* ast) {
    // --- STATIC STATE ---
    static bool soundPlayed = false;
    static float startHeight = -300.0f;
    static float iconScale = 1.0f;
    static Vector2 iconPos;
    static float timer = 0.0f;
    
    ast->flags.isCCJSelected = false;
    ast->flags.isMJSelected = false;
    ast->flags.isDJSelected = false;
    // 1. SANAL BOYUTLAR VE SANAL FARE
    float sw = ast->_integers.screenWidth;
    float sh = ast->_integers.screenHeight;
    Vector2 mouse = GetVirtualMousePosition(ast);

    // --- FIRST ENTER RESET ---
    if (ast->flags.firstEnter) {
        startHeight = -300.0f;
        iconScale = 1.0f;
        timer = 0.0f;
        soundPlayed = false;

        ast->_integers.reviveEffectState = 0; 
        ast->_floats.reviveAlpha = 0.0f;

        iconPos = (Vector2){ sw/2 - 125, -300.0f };
        ast->flags.panelReady = false;
        ast->flags.firstEnter = false;
    }

    // --- ANIMATION WAIT (Havada taş varsa bekle) ---
    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (ast->world.flyingHexes[i].isActive) return;
    }

    float finalHeight = sh/2 - 300;

    // =====================================================
    // MANTIK VE ANİMASYON HESAPLAMALARI
    // =====================================================
    if (!ast->flags.panelReady) {
        startHeight += 2500.0f * GetFrameTime();
        iconPos.y = startHeight;

        if (startHeight >= finalHeight) {
            startHeight = finalHeight;
            iconPos.y = finalHeight;

            if (!soundPlayed) {
                PlaySound(ast->RIPSound); 
                soundPlayed = true;
            }

            ast->flags.panelReady = true;
            timer = 0.0f; 
        }
    }

    // Buton Sınırları (Sanal boyuta göre)
    Rectangle overHomeBtn = { sw/2 - 160, sh/2 + 325, (float)ast->homeIcon.width, (float)ast->homeIcon.height };
    Rectangle retryBtn = { sw/2 + 20, sh/2 + 325, (float)ast->retryIcon.width, (float)ast->retryIcon.height };
    Rectangle localReviveBtn = {sw/2 - 125, sh - 250, 250, 65};

    if (ast->flags.panelReady) {
        timer += GetFrameTime();
        
        // --- MOVE (Mezar Taşı küçülüp sağ alta gider) ---
        if (timer >= 1.5f) {
            Vector2 targetPos = { sw/2 + 150, sh/2 + 140 };
            float targetScale = 0.31f;
            float speed = 5.0f;
            iconPos.x += (targetPos.x - iconPos.x) * speed * GetFrameTime();
            iconPos.y += (targetPos.y - iconPos.y) * speed * GetFrameTime();
            iconScale += (targetScale - iconScale) * speed * GetFrameTime();
        }
        
        // --- TIKLAMALAR VE HOVER MANTIĞI ---
        if (timer >= 0.8f) {
            // Home Butonu
            if (CheckCollisionPointRec(mouse, overHomeBtn)) {
                overHomeBtn.y -= 5; 
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    ast->flags.firstEnter = true;
                    ResetGame(ast); 
                    ast->world.currentState = STATE_MAIN_MENU; 
                }
            }
            // Retry Butonu
            if (CheckCollisionPointRec(mouse, retryBtn)) {
                retryBtn.y -= 5; 
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    ast->flags.firstEnter = true;
                    ResetGame(ast); 
                    ast->flags.isGameOverRetry = true;
                }
            }
            // Revive Butonu (Yeni eklediğin sistem)
            if (CheckCollisionPointRec(mouse, localReviveBtn)) {
                localReviveBtn.x += 4;
                localReviveBtn.y -= 4;
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    if (ast->_integers.savedCoins >= 400 && ast->_integers.reviveEffectState == 0) {
                        // 1.parayı kesiyoruz
                        ast->_integers.savedCoins -= 400; // Veya direkt -= 400 diyebilirsin
                        SaveCoinsOnly(ast);
                        PlaySound(ast->sis);
                        //2. animasyonu başlatıyoruz
                        ast->_integers.reviveEffectState = 1;
                       

                        
                    } else {
                        PlaySound(ast->errorSound);
                    }
                }
            }
        }
    }

    // =====================================================
    // ÇİZİM AŞAMASI (KAMERA VE BLUR HİLESİ)
    // =====================================================
    BeginDrawing(); 
        ClearBackground(BLACK); // Letterbox boşlukları

        // 1. OYUNUN SON KARESİNİ EKRANA BAS VE BULANIKLAŞTIR
        BeginShaderMode(ast->blurShader);
            DrawTexturePro(ast->target.texture,
                (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
                ast->_rectangles.renderRec, 
                (Vector2){ 0, 0 }, 0.0f, WHITE);
        EndShaderMode();
        
        // 2. ÜZERİNİ HAFİFÇE KARART
        DrawRectangleRec(ast->_rectangles.renderRec, Fade(BLACK, 0.5f));

        
        
        // 3. KAMERA İLE ARAYÜZÜ (UI) SANAL KOORDİNATLARA GÖRE ÇİZ!
        Camera2D uiCamera = { 0 };
        uiCamera.offset = (Vector2){ ast->_rectangles.renderRec.x, ast->_rectangles.renderRec.y };
        uiCamera.target = (Vector2){ 0.0f, 0.0f };
        uiCamera.rotation = 0.0f;
        uiCamera.zoom = ast->_rectangles.renderRec.width / ast->_floats.virtualScreenWidth;
        int RevivePrice = 400;
        BeginMode2D(uiCamera);
            
            DrawText("GAME OVER!", sw/2 - 180, sh/2 - 120, 60, RED);

            if (ast->flags.panelReady && timer >= 0.8f) {
                // Paneli ve Skoru Çiz
                CoinPanel(ast, sw/2 - 300, sh/2 - 45);
                DrawTextEx(ast->_Fonts.Font4, TextFormat("YOUR SCORE:%d", ast->_integers.score), 
                           (Vector2){ sw/2 - 200, 50 }, 60, 1.0f, BLUE);
                
                // Normal Butonları Çiz
                DrawTexture(ast->homeIcon, overHomeBtn.x, overHomeBtn.y, WHITE);
                DrawTexture(ast->retryIcon, retryBtn.x, retryBtn.y, WHITE);
                
                // Revive Butonu Çizimi
                if (ast->_integers.savedCoins >= 400) {
                    DrawRectangleRounded(localReviveBtn, 0.3f, 10, DARKGREEN);
                } else {
                    DrawRectangleRounded(localReviveBtn, 0.3f, 10, RED); 
                }
                DrawRectangleRoundedLines(localReviveBtn, 0.3f, 10, WHITE);
                DrawTextEx(ast->_Fonts.Font4, "REVIVE:", (Vector2){localReviveBtn.x + 30, localReviveBtn.y + 20}, 25, 1.0f, WHITE);
                DrawTextureEx(ast->CoinIcon,(Vector2){localReviveBtn.x + 187.0f, localReviveBtn.y + 16},0.0f,1.0f,WHITE);
                DrawTextEx(ast->_Fonts.Font4,TextFormat("%d",RevivePrice),(Vector2){localReviveBtn.x + 130, localReviveBtn.y + 20},25,1.0f,WHITE);
            }
            
            // MEZAR TAŞI İKONU
            DrawTextureEx(ast->gameOverIcon, iconPos, 0.0f, iconScale, WHITE);

        EndMode2D();
        // --- SİSİ EKRANA ÇİZ ---
        if (ast->_integers.reviveEffectState == 1) {
            DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RAYWHITE, ast->_floats.reviveAlpha));
        }
        // --- FAZ 1: SİS ÇÖKÜYOR FADE IN ---
    if (ast->_integers.reviveEffectState == 1) {
        ast->_floats.reviveAlpha += GetFrameTime() * 0.7f; 
        
        // Sis ekranı tamamen kapladıysa:
        if (ast->_floats.reviveAlpha >= 1.0f) {
            ast->_floats.reviveAlpha = 1.0f;
            
            // Oyuncu körken taşları patlat
            DestroyRandomHexagons(ast, 5);
            
            // Faz 2'ye (Sis dağılmasına) geç ve oyuna yönlendir
            ast->_integers.reviveEffectState = 2; 
            ast->flags.isGameOver = false;
            ast->flags.firstEnter = true; 
            ast->world.currentState = STATE_GAME;
        }
    }
        
     EndDrawing(); 
}
void StartGameAgainGO(GameAssets* ast){ // start game again after game over
    if(ast->flags.isGameOverRetry){
        ResetGame(ast);
        ReLoadGame(ast);
        ast->flags.isGameOverRetry = false;
        
        ast->world.currentState = STATE_GAME;
    }
    
}
void ResetGame(GameAssets* ast)
{
    ast->_integers.comboCount = 0;
    ast->_floats.comboTimer = 0.0f;
    ast->_integers.reviveEffectState = 0;
    ast->_floats.reviveAlpha = 0.0f;
    // 1. Sadece bekleme alanını (aşağıdaki 3'lü yuva) sıfırla
    for(int i = 0; i < WAIT_SLOT_COUNT; i++){
        ast->world.activeHexagons[i].isActive = false;
        ast->world.activeHexagons[i].isSelected = false;
        ast->world.activeHexagons[i].stackSize = 0;
    }
    
    // ========================================================
    // ---HAVADAKİLERİ VE FAREYİ SIFIRLA! ---
    for(int i = 0; i < MAX_FLYING_HEX; i++){
        ast->world.flyingHexes[i].isActive = false;
    }
    //Uçan Yazıları (Floating Texts) Temizle!
    for(int i = 0; i < MAX_FLOATING_TEXT; i++){
        ast->world.floatingTexts[i].isActive = false;
        ast->world.floatingTexts[i].lifetime = 0.0f;
    }
    
    // Oyuncu bir taşı sürüklerken bölüm biterse elinde yapışıp kalmasın diye:
    ast->_integers.selectedSlotIndex = -1;
    // ========================================================

    // 2. Skorları, barı, oyun bitiş durumunu ve en önemlisi SÜRELERİ sıfırla!
    ast->_floats.scoreBarValue = 0.0f;
    ast->_floats.targetScoreValue = 0.0f;
    ast->_integers.score = 0;
    ast->_floats.TotalPlayTime = 0.0f; // SÜRE SIFIRLANDI!
    
    // Altın animasyonlarının da sıfırlanması lazım:
    ast->_floats.displayScoreCoin = 0.0f;
    ast->_floats.displayTimeCoin = 0.0f;
    ast->_floats.displayTotalCoin = 0.0f;
    ast->_integers.ScoreCoin = 0;
    ast->_integers.TimeCoin = 0;
    ast->_integers.TotalCoin = 0;

    ast->flags.isGameOver = false;
    ast->flags.isGameOverRetry = false; 

    // 3. Müziği baştan başlat
    StopMusicStream(ast->BackGroundMusic);
    PlayMusicStream(ast->BackGroundMusic);
}
void ReLoadGame(GameAssets* ast){ 
    // Önce leveli dosyadan platforma yükle
    if(ast->_integers.selectedLevel==1){ LoadLevelFromFile(ast,ast->world.platform,"levels\\level1.txt"); } 
    else if(ast->_integers.selectedLevel==2){ LoadLevelFromFile(ast,ast->world.platform,"levels\\level2.txt"); } 
    else if(ast->_integers.selectedLevel==3){ LoadLevelFromFile(ast,ast->world.platform,"levels\\level3.txt"); } 
    else if(ast->_integers.selectedLevel==4){ LoadLevelFromFile(ast,ast->world.platform,"levels\\level4.txt"); } 
    else if(ast->_integers.selectedLevel==5){ LoadLevelFromFile(ast,ast->world.platform,"levels\\level5.txt"); }
    
    // --- GÖREVLERİ (WIN ŞARTINI) HESAPLAMA ---
    ast->_integers.brokenHexCount   =   0;
    ast->_integers.brokenLockCount  =   0;
    ast->_integers.targetLockCount  =   0;
    ast->_integers.targetHexCount   =   0;
    
    
    // Eğer haritada HİÇ kilit yoksa, görev "Altıgen Kırmak" olsun!df
    // (Örn: Level 1 için 50, Level 2 için 100 altıgen hedefi)
    // Haritayı tara ve kaç tane kilitli petek olduğunu say
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            if (ast->world.platform[y][x].isAvailable && ast->world.platform[y][x].isLocked) {
                ast->_integers.targetLockCount++;
            }
        }
    }
    
    // --- GÖREV SEÇİMİ---
    // Eğer haritada HİÇ kilit yoksa VEYA SADECE 1 KİLİT varsa ( )
    // Level 1 ve Level 2'de Görev SADECE Altıgen Kırmaktır!
    if (ast->_integers.selectedLevel <= 2) {
        
        ast->_integers.targetHexCount = ast->_integers.selectedLevel * 75; 
        
        // Haritada kilit olsa bile, oyun bunu "Görev" sanmasın diye zorla 0 yapıyoruz!
        // Böylece kilitler sadece oyuncuyu zorlayan bir "Engel" olacak.
        ast->_integers.targetLockCount = 0; 
    } 
    // Diğer Leveallerde (3, 4, 5) Görev Kilit Kırmaktır!
    else {
        ast->_integers.targetHexCount = 0; // Altıgen kırma görevi iptal
    }
}
void LevelSelection(GameAssets* ast) {
    // 1. FARE KOORDİNATLARINI SANAL DÜNYAYA DÖNÜŞTÜR
    Vector2 mousePos = GetVirtualMousePosition(ast);

    // Sanal boyutları kısa değişkenlere alalım
    float sw = ast->_integers.screenWidth;   
    float sh = ast->_integers.screenHeight;  

    // 2. BUTON SINIRLARINI (BOUNDS) SANAL BOYUTA GÖRE HESAPLA
    Rectangle prevBtnBounds = {20, 20, (float)ast->previousIcon.width, (float)ast->previousIcon.height};
    
    // Level butonlarının pozisyonları sanal dünyaya (1700x950) sabitlendi
    Rectangle level1Bounds = {sw/2 - 235, 5*sh/5 - 290, 200, 200};
    Rectangle level2Bounds = {sw/2 + 70,  3*sh/5 - 90,  200, 200};
    Rectangle level3Bounds = {sw/2 - 190, 2*sh/4 - 175, 200, 200};
    Rectangle level4Bounds = {sw/2 + 105, 1*sh/4 - 45,  200, 200};
    Rectangle level5Bounds = {sw/2 - 17,  sh/4 - 235,   200, 200};

    // 3. TIKLAMA KONTROLLERİ (Sanal fare mousePos ile)
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !ast->flags.pageSwitch){
        if(CheckCollisionPointRec(mousePos, prevBtnBounds)){
            ast->world.currentState = STATE_MAIN_MENU;
        }
        else if (CheckCollisionPointRec(mousePos, level1Bounds)) {
            ast->_integers.selectedLevel = 1;
            ResetGame(ast); ReLoadGame(ast);
            ast->_integers.previousState = ast->world.currentState;
            ast->flags.levelJustSelected = true; ast->world.currentState = STATE_GAME;
        }
        // ŞART EKLENDİ: Sadece kilitliyse (unlockedLevel >= 2) tıklandığında girsin!
        else if (CheckCollisionPointRec(mousePos, level2Bounds) && ast->_integers.unlockedLevel >= 2) {
            ast->_integers.selectedLevel = 2;
            ResetGame(ast); ReLoadGame(ast);
            ast->_integers.previousState = ast->world.currentState;
            ast->flags.levelJustSelected = true; ast->world.currentState = STATE_GAME;
        }
        else if (CheckCollisionPointRec(mousePos, level3Bounds) && ast->_integers.unlockedLevel >= 3) {
            ast->_integers.selectedLevel = 3;
            ResetGame(ast); ReLoadGame(ast);
            ast->_integers.previousState = ast->world.currentState;
            ast->flags.levelJustSelected = true; ast->world.currentState = STATE_GAME;
        }
        else if (CheckCollisionPointRec(mousePos, level4Bounds) && ast->_integers.unlockedLevel >= 4) {
            ast->_integers.selectedLevel = 4;
            ResetGame(ast); ReLoadGame(ast);
            ast->_integers.previousState = ast->world.currentState;
            ast->flags.levelJustSelected = true; ast->world.currentState = STATE_GAME;
        }
        else if (CheckCollisionPointRec(mousePos, level5Bounds) && ast->_integers.unlockedLevel >= 5) {
            ast->_integers.selectedLevel = 5;
            ResetGame(ast); ReLoadGame(ast);
            ast->_integers.previousState = ast->world.currentState;
            ast->flags.levelJustSelected = true; ast->world.currentState = STATE_GAME;
        }
    }
    ast->flags.pageSwitch = false;

    // 4. GERÇEK EKRAN ÇİZİMİNİ BAŞLAT
    BeginDrawing();
        ClearBackground(BLACK); // Letterbox boşlukları

        // 5. SANAL DOKUYA (TARGET) ÇİZİM
        BeginTextureMode(ast->target);
            ClearBackground(RAYWHITE);

            // Arka plan haritası
            DrawTexturePro(ast->LevelSelectionPage, 
                           (Rectangle){ 0, 0, (float)ast->LevelSelectionPage.width, (float)ast->LevelSelectionPage.height }, 
                           (Rectangle){ 0, 0, sw, sh }, 
                           (Vector2){ 0, 0 }, 0.0f, WHITE);

            // Geri butonu
            DrawTexture(ast->previousIcon, prevBtnBounds.x, prevBtnBounds.y, WHITE);

            // Level İkonları (Oluşturduğumuz bounds üzerinden çiziyoruz ki kaymasın)
            DrawTexture(ast->level1, level1Bounds.x, level1Bounds.y, WHITE);
            DrawTexture(ast->level2, level2Bounds.x, level2Bounds.y, WHITE);
            DrawTexture(ast->level3, level3Bounds.x, level3Bounds.y, WHITE);
            DrawTexture(ast->level4, level4Bounds.x, level4Bounds.y, WHITE);
            DrawTexture(ast->level5, level5Bounds.x, level5Bounds.y, WHITE);

            // --- KİLİT ÇİZİMLERİ ---
            if (ast->_integers.unlockedLevel < 2) DrawTexture(ast->hexLockUI, level2Bounds.x - 44, level2Bounds.y + 75, WHITE);
            if (ast->_integers.unlockedLevel < 3) DrawTexture(ast->hexLockUI, level3Bounds.x - 44, level3Bounds.y + 75, WHITE);
            if (ast->_integers.unlockedLevel < 4) DrawTexture(ast->hexLockUI, level4Bounds.x - 44, level4Bounds.y + 75, WHITE);
            if (ast->_integers.unlockedLevel < 5) DrawTexture(ast->hexLockUI, level5Bounds.x - 44, level5Bounds.y + 75, WHITE);
            // --- Owlet Monster cizimi ---
            if(ast->_integers.unlockedLevel == 1) JumpIdle(ast,level1Bounds.x-37,level1Bounds.y+32);
            if(ast->_integers.unlockedLevel == 2) JumpIdle(ast,level2Bounds.x-37,level2Bounds.y+32);
            if(ast->_integers.unlockedLevel == 3) JumpIdle(ast,level3Bounds.x-37,level3Bounds.y+32);
            if(ast->_integers.unlockedLevel == 4) JumpIdle(ast,level4Bounds.x-37,level4Bounds.y+32);
            if(ast->_integers.unlockedLevel == 5) JumpIdle(ast,level5Bounds.x-37,level5Bounds.y+32);
            // Altın Göstergesi
            DrawCoinHUD(ast);

        EndTextureMode(); // Sanal çizim bitti

        // 6. SANAL DOKUYU GERÇEK EKRANA BAS
        DrawTexturePro(ast->target.texture, 
            (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
            ast->_rectangles.renderRec, 
            (Vector2){ 0, 0 }, 0.0f, WHITE);

    EndDrawing();
}
void LoadHighScores(PlayerScore highScores[]) {
    // 1. Önce listeyi tamamen sıfırla (Çöp değer kalmasın)
    for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
        strcpy(highScores[i].name, "---");
        highScores[i].score = 0;
        highScores[i].coins = 0;
        highScores[i].unlockedLevel = 1;
    }

    FILE *file = fopen("PlayerInfo.txt", "r");
    if (file != NULL) {
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            // SİHİRLİ KONTROL: Eğer tam olarak 3 veri okuyamazsan (isim, skor, coin), dosyayı okumayı durdur!
            if (fscanf(file, "%15s %d %d %d", highScores[i].name, &highScores[i].score, &highScores[i].coins,&highScores[i].unlockedLevel) != 4) {
                break; 
            }
        }
        fclose(file);
    }
}
// 2. SKOR VE ALTINI KAYDETME (Yarı Hesap Sistemi)
void SaveScore(GameAssets* ast) {
    // Skor 0 ise hiç altın verme!
    if (ast->_integers.score > 0) {
        // Süre bonusuna sınır (CAP) koyuyoruz. Maksimum 300 saniye (5 dk) bonus kazandırabilir.
        float timeBonus = ast->_floats.TotalPlayTime;
        if (timeBonus > 300.0f) {
            timeBonus = 300.0f; // 5 dakikadan sonraki beklemeler altın kazandırmaz!
        }
        
        ast->_integers.TotalCoin = (ast->_integers.score / 3.5f) + (int)(timeBonus / 15.0f);
    } else {
        ast->_integers.TotalCoin = 0; // Puan yoksa altın da yok.
    }
    if (strlen(ast->world.playerName) == 0) return;

    int totalElements = MAX_TOTAL_SCORES + 1;
    PlayerScore scores[totalElements]; 
    
    // --- ÇÖP DEĞERLERİYOK EDEN KOD ---
    // Diziyi RAM'deki rastgele sayılardan arındırıyoruz
    for (int i = 0; i < totalElements; i++) {
        strcpy(scores[i].name, "---");
        scores[i].score = 0;
        scores[i].coins = 0;
    }
    // ----------------------------------------------------------------

    LoadHighScores(scores);

    int foundIndex = -1;

    for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
        if (strcmp(scores[i].name, ast->world.playerName) == 0) {
            foundIndex = i; 
            break;
        }
    }

   if (foundIndex != -1) {
        scores[foundIndex].score += ast->_integers.score;
        scores[foundIndex].coins = ast->_integers.TotalCoin+ast->_integers.savedCoins; 
        ast->_integers.savedCoins = scores[foundIndex].coins; 
        
        // EĞER OYUNCU YENİ BİR BÖLÜM GEÇTİYSE (Leveli Yükseldiyse) KAYDET!
        if (ast->_integers.unlockedLevel > scores[foundIndex].unlockedLevel) {
            scores[foundIndex].unlockedLevel = ast->_integers.unlockedLevel;
        } else {
            ast->_integers.unlockedLevel = scores[foundIndex].unlockedLevel;
        }
    } else {
        // YENİ OYUNCU KAYDI
        strcpy(scores[MAX_TOTAL_SCORES].name, ast->world.playerName);
        scores[MAX_TOTAL_SCORES].score = ast->_integers.score;
        scores[MAX_TOTAL_SCORES].coins = ast->_integers.TotalCoin + ast->_integers.savedCoins;

        ast->_integers.savedCoins =  scores[MAX_TOTAL_SCORES].coins ;

    
        
        if (ast->_integers.unlockedLevel < 1) ast->_integers.unlockedLevel = 1;
        scores[MAX_TOTAL_SCORES].unlockedLevel = ast->_integers.unlockedLevel;
    }

    for (int i = 0; i < totalElements - 1; i++) {
        for (int j = 0; j < totalElements - i - 1; j++) {
            bool shouldSwap = false;
            if (scores[j].score < scores[j + 1].score) {
                shouldSwap = true;
            } 
            else if (scores[j].score == scores[j + 1].score) {
                if (strcmp(scores[j].name, "---") == 0 && strcmp(scores[j + 1].name, "---") != 0) {
                    shouldSwap = true;
                }
            }

            if (shouldSwap) {
                PlayerScore temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }

    FILE *file = fopen("PlayerInfo.txt", "w");
    if (file != NULL) {
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            if ( strcmp(scores[i].name, "---") != 0) {
                fprintf(file, "%s %d %d %d\n", scores[i].name, scores[i].score, scores[i].coins, scores[i].unlockedLevel);
            }
        }
        fclose(file);
    }
}


// 3. KULLANICI ADI GİRİŞ EKRANI
void DrawNameInputScreen(GameAssets* ast) {
    //Artık gerçek ekranı değil, SANAL EKRANIN boyutlarını alıyoruz!
    float vsw = ast->_floats.virtualScreenWidth;  // Her zaman 1700
    float vsh = ast->_floats.virtualScreenHeight; // Her zaman 950
    
    // Butonların konumları (Sanal boyuta göre)
    ast->_rectangles.ScoreListBounds = (Rectangle) {vsw - 140, 30, 130, 130};
    Rectangle exitBtnBounds = {vsw - 170, vsh - 170, 130, 130}; 
    
    // Tıklama için Fare Sanal Dünyaya dönüştürülmeli!
    Vector2 mouse = GetVirtualMousePosition(ast);
    
    // ---  HOVER (ÜZERİNE GELME) EFEKTLERİ VE SES   ---
    float exitYOffset = 0.0f;
    float scoreListYOffset = 0.0f;
    
    if (CheckCollisionPointRec(mouse, exitBtnBounds)) {
        exitYOffset = -5.0f; // Hafif yukarı zıpla
        if (ast->_integers.lastHoveredX != -99) {
            PlaySound(ast->hoverSound);
            ast->_integers.lastHoveredX = -99;
        }
    } else if (CheckCollisionPointRec(mouse, ast->_rectangles.ScoreListBounds)) {
        scoreListYOffset = -5.0f; // Hafif yukarı zıpla
        if (ast->_integers.lastHoveredX != -98) {
            PlaySound(ast->hoverSound);
            ast->_integers.lastHoveredX = -98;
        }
    } else {
        ast->_integers.lastHoveredX = 0; // Fare dışarıdaysa sıfırla
    }

    BeginDrawing();
        ClearBackground(BLACK); // Dışarıdaki siyah letterbox şeritleri
        
        BeginTextureMode(ast->target); // Sanal Tuvale Geçiş
            
            // 1. ARKA PLAN
            Color bgcolor = {15, 20, 30, 255};
            ClearBackground(bgcolor);
            
            // 2. BAŞLIK (Özel Font ile ve Sanal Merkeze Göre Ortalı)
            const char* title = "ENTER YOUR USERNAME";
            Vector2 titleSize = MeasureTextEx(ast->_Fonts.Font4, title, 50, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, title, (Vector2){vsw/2 - titleSize.x/2, vsh/2 - 130}, 50, 1.0f, GOLD);
            
            // 3. GİRİŞ KUTUSU
            Rectangle inputBox = {vsw/2 - 250, vsh/2 - 30, 500, 70};
            DrawRectangleRounded(inputBox, 0.2f, 10, Fade(BLACK, 0.6f));
            DrawRectangleRoundedLines(inputBox, 0.2f, 10, Fade(GOLD, 0.8f));
            
            // 4. OYUNCU İSMİ (Özel Font ile)
            Vector2 nameSize = MeasureTextEx(ast->_Fonts.Font4, ast->world.playerName, 40, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, ast->world.playerName, (Vector2){vsw/2 - 230, vsh/2 - 15}, 40, 1.0f, RAYWHITE);
            
            // İMLEÇ (BLINKING CURSOR)
            if (ast->_integers.letterCount < 15) {
                float cursorAlpha = (sinf(GetTime() * 8.0f) + 1.0f) / 2.0f; 
                DrawRectangle(vsw/2 - 230 + nameSize.x + 5, vsh/2 - 15, 4, 40, Fade(RAYWHITE, cursorAlpha));
            }
            
            // 5. KARAKTER SINIRI (Premium: Sınır dolarsa Kırmızı olur!)
            Color limitColor = (ast->_integers.letterCount >= 15) ? MAROON : GRAY;
            const char* limitText = TextFormat("%d/15", ast->_integers.letterCount);
            DrawTextEx(ast->_Fonts.Font4, limitText, (Vector2){inputBox.x + inputBox.width - 80, inputBox.y + inputBox.height + 10}, 20, 1.0f, limitColor);
            
            // 6. DEVAM ET YAZISI
            float textAlpha = (sinf(GetTime() * 5.0f) + 1.0f) / 2.0f;
            const char* subText = "Press ENTER to begin...";
            Vector2 subSize = MeasureTextEx(ast->_Fonts.Font4, subText, 30, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, subText, (Vector2){vsw/2 - subSize.x/2, vsh/2 + 100}, 30, 1.0f, Fade(LIGHTGRAY, textAlpha));
            
            // 7. İKONLAR VE YAZILARI
            DrawTexture(ast->ScoreListIcon, ast->_rectangles.ScoreListBounds.x-20, ast->_rectangles.ScoreListBounds.y + scoreListYOffset, WHITE);
            DrawTextEx(ast->_Fonts.Font4, "SCORE LIST", (Vector2){ast->_rectangles.ScoreListBounds.x - 15, ast->_rectangles.ScoreListBounds.y + 135 + scoreListYOffset}, 25, 1.0f, GOLD);

            DrawTexture(ast->MenuExitIcon, exitBtnBounds.x+20, exitBtnBounds.y - 30 + exitYOffset, WHITE);
            DrawTextEx(ast->_Fonts.Font4, "EXIT", (Vector2){exitBtnBounds.x+40, exitBtnBounds.y + 100 + exitYOffset}, 40, 1.0f, RED);
            
        EndTextureMode();
        
        // 8. SANAL KAMERAYI (TARGET) GERÇEK EKRANA (RENDERREC) SÜNDÜRMEDEN BAS!
        DrawTexturePro(ast->target.texture, 
            (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height }, 
            ast->_rectangles.renderRec, // renderRec ekran oranını (16:9) koruyarak büyür/küçülür
            (Vector2){ 0, 0 }, 0.0f, WHITE);
    EndDrawing();
    
    // --- TIKLAMA KONTROLLERİ ---
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(mouse, ast->_rectangles.ScoreListBounds)){
            PlaySound(ast->settingsOpenSound); 
            ast->_integers.previousState = ast->world.currentState;
            ast->world.currentState = STATE_HIGHSCORE; 
            
        }
        else if(CheckCollisionPointRec(mouse, exitBtnBounds)){
            CloseWindow();
        }
    }

    // --- KLAVYE YAZI GİRİŞİ ---
    int key = GetCharPressed();
    while (key > 0) {
        if ((key >= 48 && key <= 57) || (key >= 65 && key <= 90) || (key >= 97 && key <= 122)) {
            if (ast->_integers.letterCount < 15) {
                ast->world.playerName[ast->_integers.letterCount] = (char)key;
                ast->world.playerName[ast->_integers.letterCount + 1] = '\0';
                (ast->_integers.letterCount)++;
            }
        }
        key = GetCharPressed(); 
    }

    if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressedRepeat(KEY_BACKSPACE)) {
        (ast->_integers.letterCount)--;
        if (ast->_integers.letterCount < 0) ast->_integers.letterCount = 0;
        ast->world.playerName[ast->_integers.letterCount] = '\0';
    }
    
    // --- OYUNA GİRİŞ YAPMA VE ANINDA KAYDETME ---
    if (IsKeyPressed(KEY_ENTER) && ast->_integers.letterCount > 0) {
        ast->_integers.savedCoins = 0;
        ast->_integers.score = 0;
        ast->_integers.TotalCoin = 0;
        ast->_integers.unlockedLevel = 1;

        PlayerScore tempScores[MAX_TOTAL_SCORES + 1];
        for (int i = 0; i <= MAX_TOTAL_SCORES; i++) {
            strcpy(tempScores[i].name, "---");
            tempScores[i].score = 0;
            tempScores[i].coins = 0;
            tempScores[i].unlockedLevel = 1;
        }
        LoadHighScores(tempScores);
        
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            if (strcmp(tempScores[i].name, "---") != 0 && strcmp(tempScores[i].name, ast->world.playerName) == 0) {
                ast->_integers.savedCoins = tempScores[i].coins;
                ast->_integers.unlockedLevel = tempScores[i].unlockedLevel; 
                break; 
            }
        }

        SaveScore(ast); // Anında Kayıt
        ast->world.currentState = STATE_MAIN_MENU; 
    }
}
// 4. LİDERLİK TABLOSU (HIGH SCORE) EKRANI
void DrawHighScoreScreen(GameAssets* ast) {
    static int currentPage = 0;
    
    // 1. Sanal Boyutları Al (Resize için kusursuz uyum)
    float vsw = ast->_floats.virtualScreenWidth;
    float vsh = ast->_floats.virtualScreenHeight;
    Vector2 mouse = GetVirtualMousePosition(ast); 
    
    Rectangle previousIconBounds = {20, 20, 80, 40};
    
    BeginDrawing();
        ClearBackground(BLACK); // Letterbox boşlukları için
        
        BeginTextureMode(ast->target);
            
            // OYUNUN KENDİ MANZARASINI KULLAN!
            // Sabahsa sabahı, geceyse geceyi arka plan yapıyoruz
            if (ast->flags.isMorning) {
                DrawTexturePro(ast->morningBG, 
                    (Rectangle){ 0, 0, (float)ast->morningBG.width, (float)ast->morningBG.height }, 
                    (Rectangle){ 0, 0, vsw, vsh }, (Vector2){ 0, 0 }, 0.0f, WHITE);
            } else {
                DrawTexturePro(ast->nightBG, 
                    (Rectangle){ 0, 0, (float)ast->nightBG.width, (float)ast->nightBG.height }, 
                    (Rectangle){ 0, 0, vsw, vsh }, (Vector2){ 0, 0 }, 0.0f, WHITE);
            }
            
            // Manzaranın üzerine şeffaf siyah bir cam çekiyoruz ki yazılar parlasın!
            DrawRectangle(0, 0, vsw, vsh, Fade(BLACK, 0.75f)); 

            // --- GERİ BUTONU VE TIKLAMA KONTROLÜ ---
            DrawTexture(ast->previousIcon, 20, 20, WHITE);

            if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
                if(CheckCollisionPointRec(mouse, previousIconBounds)){
                    PlaySound(ast->settingsOpenSound); // Geri çıkarken hoş bir ses
                    ast->world.currentState = ast->_integers.previousState;
                }
            }
        
            // BAŞLIK (Özel font ile altın sarısı)
            const char* title = "HIGHEST SCORES";
            Vector2 titleSize = MeasureTextEx(ast->_Fonts.Font4, title, 50, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, title, (Vector2){vsw/2 - titleSize.x/2, 80}, 50, 1.0f, GOLD);
        
            // SAYFALAMA HESABI
            int start = currentPage * SCORES_PER_PAGE;
            int end = start + SCORES_PER_PAGE;
            if (end > MAX_TOTAL_SCORES) end = MAX_TOTAL_SCORES;
        
            // SKORLARI ÇİZ
            int drawIndex = 0;
        
            for(int i = start; i < end; i++) {
                // SADECE ismi "---" olmayan ve skoru 0'dan büyük olanları çiz!
                if(strcmp(ast->world.highScores[i].name, "---") == 0 || ast->world.highScores[i].score <= 0) continue;
        
                int yPos = 180 + (drawIndex * 45);
        
                // --- İLK 3 İÇİN KUPA/MADALYA İKONLARI ---
                if (i == 0) DrawTexture(ast->ScoreList_1_st, vsw/2 - 200, yPos - 5, WHITE);
                else if (i == 1) DrawTexture(ast->ScoreList_2_nd, vsw/2 - 200, yPos - 5, WHITE);
                else if (i == 2) DrawTexture(ast->ScoreList_3_rd, vsw/2 - 200, yPos - 5, WHITE);
        
                // İSİM YAZDIRMA (Özel Font ile Premium)
                DrawTextEx(ast->_Fonts.Font4, TextFormat("%d. %s", i+1, ast->world.highScores[i].name),
                           (Vector2){vsw/2 - 150, yPos}, 30, 1.0f, RAYWHITE);
        
                // SKOR YAZDIRMA (Özel Font ile)
                DrawTextEx(ast->_Fonts.Font4, TextFormat("%d", ast->world.highScores[i].score),
                           (Vector2){vsw/2 + 100, yPos}, 30, 1.0f, GREEN);
        
                drawIndex++;
            }
        
            // BUTONLAR (Modern Yuvarlak Köşeli)
            int lastY = 180 + (drawIndex * 45);
        
            Rectangle nextBtn = {vsw/2 + 60, lastY + 30, 120, 50};
            Rectangle prevBtn = {vsw/2 - 180, lastY + 30, 120, 50};
        
            DrawRectangleRounded(nextBtn, 0.3f, 10, Fade(GRAY, 0.6f));
            DrawRectangleRoundedLines(nextBtn, 0.3f, 10, Fade(RAYWHITE, 0.5f));
            DrawTextEx(ast->_Fonts.Font4, "NEXT", (Vector2){nextBtn.x + 25, nextBtn.y + 15}, 20, 1.0f, WHITE);
        
            DrawRectangleRounded(prevBtn, 0.3f, 10, Fade(GRAY, 0.6f));
            DrawRectangleRoundedLines(prevBtn, 0.3f, 10, Fade(RAYWHITE, 0.5f));
            DrawTextEx(ast->_Fonts.Font4, "PREV", (Vector2){prevBtn.x + 25, prevBtn.y + 15}, 20, 1.0f, WHITE);
        
            // SAYFA (Maksimum Sayfa Hesaplaması)
            int maxPage = (MAX_TOTAL_SCORES - 1) / SCORES_PER_PAGE;
        
            // CLICK
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                if (CheckCollisionPointRec(mouse, nextBtn)) {
                    if (currentPage < maxPage) {
                        PlaySound(ast->hoverSound);
                        currentPage++;
                    }
                }
                if (CheckCollisionPointRec(mouse, prevBtn)) {
                    if (currentPage > 0) {
                        PlaySound(ast->hoverSound);
                        currentPage--;
                    }
                }
            }
        
            // SAYFA NUMARASI (Özel Font)
            const char* pageText = TextFormat("Page %d / %d", currentPage + 1, maxPage + 1);
            Vector2 pageSize = MeasureTextEx(ast->_Fonts.Font4, pageText, 25, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, pageText, (Vector2){vsw/2 - pageSize.x/2, lastY + 100}, 25, 1.0f, YELLOW);
        
            // HUD Göstergelerini Çiz
            DrawCoinHUD(ast); 
            DrawPlayerNameHUD(ast); 

        EndTextureMode();
        
        // 2. SANAL DOKUYU GERÇEK EKRANA BAS (Responsive)
        DrawTexturePro(ast->target.texture, 
            (Rectangle){ 0, 0, (float)ast->target.texture.width,(float)-ast->target.texture.height },
            ast->_rectangles.renderRec, (Vector2){ 0, 0 }, 0.0f, WHITE);
            
    EndDrawing();
}
void DrawStartScreen(GameAssets *ast) {
    // 1. FARE KOORDİNATLARINI DÖNÜŞTÜR
    Vector2 mousePos = GetVirtualMousePosition(ast);
    
    // Sanal boyutları kısa değişkenlere alalım (Okunabilirlik için)
    float sw = ast->_integers.screenWidth;   // GetScreenWidth() YERİNE BU!
    float sh = ast->_integers.screenHeight;  // GetScreenHeight() YERİNE BU!

    // Çıkış Butonu sınırlarını (X, Y, Genişlik, Yükseklik) sabitle
    Rectangle exitBtnBounds = {sw - 170, sh - 170, 130, 130};

    // 2. ÇİZİM AŞAMASI
    BeginDrawing();
        ClearBackground(BLACK); // Letterbox dışındaki boşluklar siyah kalsın

        BeginTextureMode(ast->target);
            // arka plan şık olacak
            Color bgcolor = {15, 20, 30, 255};
            ClearBackground(bgcolor);

            // büyük oyun başlığı
            const char* title = "HEXA SORT";
            int titleWidth = MeasureText(title, 90); // NOT: DrawText'te 90 kullanıyorsan Measure'da da 90 kullanmalısın
            DrawText(title, sw/2 - titleWidth/2, sh/2 - 100, 90, GOLD);

            // altıgen (arı) eklenmesi
            DrawTexture(ast->bee, sw/2 - (ast->hexaIcon.width/2), sh/2 - 350, WHITE); 

            // devam et yazısı efektli (Yanıp sönme)
            float alpha = (sinf(GetTime() * 5.0f) + 1.0f) / 2.0f;
            Color FlashColor = Fade(LIGHTGRAY, alpha);

            const char* subText = "Press Space or Click To START";
            int subWidth = MeasureText(subText, 40); // NOT: DrawText'te 40 kullanıyorsan Measure'da da 40 kullan
            DrawText(subText, sw/2 - subWidth/2, sh/2 + 40, 40, FlashColor);
            
            // çıkış ikonu 
            DrawTexture(ast->MenuExitIcon, exitBtnBounds.x, exitBtnBounds.y - 30, WHITE);
            DrawTextEx(ast->_Fonts.Font4, "EXIT", (Vector2){exitBtnBounds.x + 20, exitBtnBounds.y + 100}, 40, 1.0f, RED);
            
        EndTextureMode(); // Sanal Çizim Bitti

        // SANAL DOKUYU GERÇEK EKRANA BAS (Bunu yazmazsan oyun siyah ekran kalır)
        DrawTexturePro(ast->target.texture, 
            (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
            ast->_rectangles.renderRec, 
            (Vector2){ 0, 0 }, 0.0f, WHITE);

    EndDrawing();

    // 3. MANTIK VE TIKLAMA KONTROLLERİ
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        // Eğer exit'e tıklandıysa oyunu kapat
        if (CheckCollisionPointRec(mousePos, exitBtnBounds)) {
            CloseWindow();
        }
        // Exit dışında bir yere tıklandıysa sonraki ekrana geç
        else {
            ast->world.currentState = STATE_NAME_INPUT;
        }
    }
    
    // Space veya Enter tuşuna basınca geçiş
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER)) {
        ast->world.currentState = STATE_NAME_INPUT;
    }
}
void LoadLevelFromFile(GameAssets* ast,GridCell platform[ROWS][COLS], const char* filename) {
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
            platform[y][x].isMoneyLocked=false;
            platform[y][x].LockPrice=0;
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
                    platform[y][x].stackSize = 100 ;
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
                else if(value == 8){
                    platform[y][x].isMoneyLocked=true;
                    platform[y][x].isAvailable=true;
                    platform[y][x].isActive=true;
                    platform[y][x].color[0]=(Color){150, 150, 150, 255};
                    platform[y][x].isLocked=false;
                    platform[y][x].LockPrice = 20;
                }
                else if(value == 9){
                    platform[y][x].stackSize=6;
                    platform[y][x].isAvailable=true;
                    platform[y][x].isActive=true;
                    platform[y][x].isMoneyLocked=false;
                    platform[y][x].isLocked=false;  
                    for(int i=0;i<platform[y][x].stackSize;i++){
                        platform[y][x].color[i]=GetRandomColor();
                    }
                }
                else if(value == 10){
                    platform[y][x].isMoneyLocked=true;
                    platform[y][x].isAvailable=true;
                    platform[y][x].isActive=true;
                    platform[y][x].color[0]=(Color){150, 150, 150, 255};
                    platform[y][x].isLocked=false;
                    platform[y][x].LockPrice = 120;
                }

            }
        }
    }

    fclose(file);
}
void DrawScoreBar(GameAssets *ast, float value, float maxValue, int x, int y, int width, int height)
{
    // 0'a bölünme hatasını önlemek için güvenlik kontrolü
    if (maxValue <= 0.0f) maxValue = 1.0f; 

    float ratio = value / maxValue;
    if (ratio > 1.0f) ratio = 1.0f;
    if (ratio < 0.0f) ratio = 0.0f;

    // 1. ŞEFFAF ARKA PLAN (Cam Etkisi):   
    DrawRectangle(x, y, width, height, Fade(LIGHTGRAY, 0.4f));
    
    // 2. DOLAN KISIM
    DrawRectangle(x, y, (int)(width * ratio), height, ast->_Colors.barColor);

    // 3. ÇERÇEVE
    DrawRectangleLines(x, y, width, height, Fade(RAYWHITE, 0.6f));

    // ====================================================================
    // BARIN UCUNDA İLERLEYEN GÖREV İKONU SİSTEMİ ---
    // ====================================================================
    
    Texture2D targetIcon;
    
    // Eğer hedefte kilit varsa kilit ikonunu, yoksa altıgen ikonunu seç
    if (ast->_integers.targetLockCount > 0) {
        // İleride  özel kilit ikonunu eklersen buradaki 'ast->hexLock' yazısını değiştirirsin
        targetIcon = ast->hexLockUI; 
    } else {
        // İleride özel altıgen ikonunu eklersen buradaki 'ast->hexaIcon' yazısını değiştirirsin
        targetIcon = ast->ScoreBarHexagon; 
    }

    
    //
    // İkonun filtreleme modunu "Nokta Filtreleme" yap.
    // Bu, yumuşatmayı (blur) kapatır, pikselleri keskinleştirir.
    // --------------------------------------------------------------------
    SetTextureFilter(targetIcon, TEXTURE_FILTER_POINT);
    // --------------------------------------------------------------------

    // İkonun bar üzerinde çok devasa veya çok küçük durmaması için otomatik ölçekleme (Scale)
    float targetIconHeight = height * 1.5f; // İkon, barın yüksekliğinden biraz daha büyük dursun (Şık görünür)
    float scale = targetIconHeight / (float)targetIcon.height;

    // İkonun tam ortasını barın "Dolan Ucu"na (X) ve Barın "Ortasına" (Y) hizalama
    float iconDrawX = (x + (width * ratio)) - ((targetIcon.width * scale) / 2.0f);
    float iconDrawY = (y + (height / 2.0f)) - ((targetIcon.height * scale) / 2.0f);

    // Görev İkonunu çiz!
    DrawTextureEx(targetIcon, (Vector2){iconDrawX, iconDrawY}, 0.0f, scale, WHITE);
    
}
void IncreaseScoreBar(GameAssets *ast){ 
    ast->_Colors.barColor = GREEN; // Görev barı olduğu için yeşil daha şık durabilir
    
    if (ast->_integers.targetLockCount > 0) {
        // EĞER KİLİT GÖREVİYSE: Barın maksimum değeri hedeflenen kilit sayısıdır
        ast->_floats.scoreBarValue = (float)ast->_integers.brokenLockCount;
        ast->_floats.targetScoreValue = (float)ast->_integers.targetLockCount;
    } else {
        // EĞER ALTIGEN GÖREVİYSE: Barın maksimum değeri hedeflenen altıgen sayısıdır
        ast->_floats.scoreBarValue = (float)ast->_integers.brokenHexCount;
        ast->_floats.targetScoreValue = (float)ast->_integers.targetHexCount;
    }
}
void CoinPanel(GameAssets* ast,int PanelPosX,int PanelPosY){
    ast->_rectangles.Panel.x=PanelPosX;
    ast->_rectangles.Panel.y=PanelPosY;
    // --- COIN HESAPLAMA ---
    SetSoundVolume(ast->coinSound,0.5f);
    ast->_integers.ScoreCoin = ast->_integers.score / 3.5f;
    if(ast->_integers.ScoreCoin>0)ast->_integers.TimeCoin = ast->_floats.TotalPlayTime/15.0f;
    ast->_integers.TotalCoin = ast->_integers.ScoreCoin+ast->_integers.TimeCoin;
    if (ast->_floats.displayScoreCoin < ast->_integers.ScoreCoin) {
        if(!IsSoundPlaying(ast->coinSound))PlaySound(ast->coinSound);
        if(ast->_integers.ScoreCoin >= 1000){
            ast->_floats.displayScoreCoin += GetFrameTime() * 350;
        }
        else if(ast->_integers.ScoreCoin >= 500){
            ast->_floats.displayScoreCoin += GetFrameTime() * 225;
        }
        else{
            ast->_floats.displayScoreCoin += GetFrameTime() * 150;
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
    if(ast->_floats.displayScoreCoin>=ast->_integers.ScoreCoin){
        DrawTexture(ast->PanelPlayIcon,ast->_rectangles.Panel.x+250.0f,ast->_rectangles.Panel.y+95.0f,WHITE);
        DrawTexture(ast->CoinIcon,ast->_rectangles.Panel.x+340,ast->_rectangles.Panel.y+92,WHITE);
        DrawTextEx(ast->_Fonts.Font4,TextFormat("TOTAL TIME : %ds ",(int)ast->_floats.TotalPlayTime),(Vector2){ast->_rectangles.Panel.x+10.0f,ast->_rectangles.Panel.y+95},28,1.0f,YELLOW);
        DrawTextEx(ast->_Fonts.Font4,TextFormat("   %d",(int)ast->_floats.displayTimeCoin),(Vector2){ast->_rectangles.Panel.x+265.0f,ast->_rectangles.Panel.y+95},28,1.0f,YELLOW);
    }
    DrawTexture(ast->PanelPlayIcon,ast->_rectangles.Panel.x+275.0f,ast->_rectangles.Panel.y+35.0f,WHITE);
    
    DrawTexture(ast->CoinIcon,ast->_rectangles.Panel.x+375,ast->_rectangles.Panel.y+32,WHITE);
    if(ast->_floats.displayTimeCoin>=ast->_integers.TimeCoin){
        DrawTextureEx(ast->CoinIcon,(Vector2){ast->_rectangles.Panel.x+250,ast->_rectangles.Panel.y+210},0,1.05f,WHITE);
    }
    DrawTextEx(ast->_Fonts.Font4,TextFormat("TOTAL SCORE : %d ",ast->_integers.score),(Vector2){ast->_rectangles.Panel.x+10.0f,ast->_rectangles.Panel.y+35},28,1.0f,YELLOW);
    
    DrawTextEx(ast->_Fonts.Font4,TextFormat("   %d",(int)ast->_floats.displayScoreCoin),(Vector2){ast->_rectangles.Panel.x+290.0f,ast->_rectangles.Panel.y+35},28,1.0f,YELLOW);

    DrawTextEx(ast->_Fonts.Font4,TextFormat("%d",(int)ast->_floats.displayTotalCoin),(Vector2){ast->_rectangles.Panel.x+299.0f,ast->_rectangles.Panel.y+200},52,1.0f,YELLOW);
}
void DrawJoker(GameAssets* ast){
    if(ast->world.currentState==STATE_GAME){
        DrawRectangleRoundedLines(ast->_rectangles.ChangeColorJokerBounds,0.25f,10,(Color){125,249,255,180});
        DrawRectangleRoundedLines(ast->_rectangles.MoveJokerBounds,0.25f,10,(Color){125,249,255,180});
        DrawRectangleRoundedLines(ast->_rectangles.DestroyJokerBounds,0.25f,10,(Color){125,249,255,180});

        DrawLineEx((Vector2){ast->_rectangles.ChangeColorJokerBounds.x,ast->_rectangles.ChangeColorJokerBounds.y+(3.55*ast->_rectangles.ChangeColorJokerBounds.height)/5+3},(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+ast->_rectangles.ChangeColorJokerBounds.width,ast->_rectangles.ChangeColorJokerBounds.y+(3.55*ast->_rectangles.ChangeColorJokerBounds.height)/5+3},1.8f,DARKBLUE);
        DrawLineEx((Vector2){ast->_rectangles.MoveJokerBounds.x,ast->_rectangles.MoveJokerBounds.y+(3.55*ast->_rectangles.MoveJokerBounds.height)/5+3},(Vector2){ast->_rectangles.MoveJokerBounds.x+ast->_rectangles.MoveJokerBounds.width,ast->_rectangles.MoveJokerBounds.y+(3.55*ast->_rectangles.MoveJokerBounds.height)/5+3},1.8f,DARKBLUE);
        DrawLineEx((Vector2){ast->_rectangles.DestroyJokerBounds.x,ast->_rectangles.DestroyJokerBounds.y+(3.55*ast->_rectangles.DestroyJokerBounds.height)/5+3},(Vector2){ast->_rectangles.DestroyJokerBounds.x+ast->_rectangles.DestroyJokerBounds.width,ast->_rectangles.DestroyJokerBounds.y+(3.55*ast->_rectangles.DestroyJokerBounds.height)/5+3},1.8f,DARKBLUE);

        DrawLine(ast->_rectangles.ChangeColorJokerBounds.x,ast->_rectangles.ChangeColorJokerBounds.y+(2.45*ast->_rectangles.ChangeColorJokerBounds.height)/5+3,ast->_rectangles.ChangeColorJokerBounds.x+ast->_rectangles.ChangeColorJokerBounds.width,ast->_rectangles.ChangeColorJokerBounds.y+(2.45*ast->_rectangles.ChangeColorJokerBounds.height)/5+3,(Color){125,249,255,180});
        DrawLine(ast->_rectangles.MoveJokerBounds.x,ast->_rectangles.MoveJokerBounds.y+(2.45*ast->_rectangles.MoveJokerBounds.height)/5+3,ast->_rectangles.MoveJokerBounds.x+ast->_rectangles.MoveJokerBounds.width,ast->_rectangles.MoveJokerBounds.y+(2.45*ast->_rectangles.MoveJokerBounds.height)/5+3,(Color){125,249,255,180});
        DrawLine(ast->_rectangles.DestroyJokerBounds.x,ast->_rectangles.DestroyJokerBounds.y+(2.45*ast->_rectangles.DestroyJokerBounds.height)/5+3,ast->_rectangles.DestroyJokerBounds.x+ast->_rectangles.DestroyJokerBounds.width,ast->_rectangles.DestroyJokerBounds.y+(2.45*ast->_rectangles.DestroyJokerBounds.height)/5+3,(Color){125,249,255,180});

        DrawTextureEx(ast->CoinIcon,(Vector2){ast->_rectangles.MoveJokerBounds.x,ast->_rectangles.MoveJokerBounds.y+ast->_rectangles.MoveJokerBounds.height-ast->CoinIcon.height- 45.0f},0,0.75f,WHITE);
        DrawTextureEx(ast->CoinIcon,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x,ast->_rectangles.ChangeColorJokerBounds.y+ast->_rectangles.ChangeColorJokerBounds.height-ast->CoinIcon.height-45.0f},0,0.75f,WHITE);
        DrawTextureEx(ast->CoinIcon,(Vector2){ast->_rectangles.DestroyJokerBounds.x,ast->_rectangles.DestroyJokerBounds.y+ast->_rectangles.DestroyJokerBounds.height-ast->CoinIcon.height-45.0f},0,0.75f,WHITE);

        DrawTextEx(ast->_Fonts.Font4,"Z",(Vector2){ast->_rectangles.DestroyJokerBounds.x+ast->_rectangles.DestroyJokerBounds.width/2-8,ast->_rectangles.DestroyJokerBounds.y+ast->_rectangles.DestroyJokerBounds.height-38},32,1.0f,WHITE);
        DrawTextEx(ast->_Fonts.Font4,"X",(Vector2){ast->_rectangles.MoveJokerBounds.x+ast->_rectangles.MoveJokerBounds.width/2-8,ast->_rectangles.MoveJokerBounds.y+ast->_rectangles.MoveJokerBounds.height-38},32,1.0f,WHITE);
        DrawTextEx(ast->_Fonts.Font4,"C",(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+ast->_rectangles.ChangeColorJokerBounds.width/2-8,ast->_rectangles.ChangeColorJokerBounds.y+ast->_rectangles.ChangeColorJokerBounds.height-38},32,1.0f,WHITE);       
        if(ast->flags.isDJSelected){
            //DrawTextureEx(ast->DestroyJoker,(Vector2){ast->_rectangles.DestroyJokerBounds.x,ast->_rectangles.DestroyJokerBounds.y-22},0,1.23f,WHITE);
            DrawRectangleRounded((Rectangle){ast->_rectangles.DestroyJokerBounds.x,ast->_rectangles.DestroyJokerBounds.y,ast->_rectangles.DestroyJokerBounds.width,2.45f*ast->_rectangles.DestroyJokerBounds.height/5},0.25f,10,ColorAlpha((Color){ 125, 249, 25, 255 },0.6f));
        }
        else if(!ast->flags.isDJSelected){
            
            DrawRectangleRounded((Rectangle){ast->_rectangles.DestroyJokerBounds.x,ast->_rectangles.DestroyJokerBounds.y,ast->_rectangles.DestroyJokerBounds.width,2.45*ast->_rectangles.DestroyJokerBounds.height/5},0.25f,10,ColorAlpha((Color){25,35,55,255}, 0.72f));
        }
        if(ast->flags.isMJSelected){
            DrawRectangleRounded((Rectangle){ast->_rectangles.MoveJokerBounds.x,ast->_rectangles.MoveJokerBounds.y,ast->_rectangles.MoveJokerBounds.width,2.45*ast->_rectangles.MoveJokerBounds.height/5},0.25f,10,ColorAlpha((Color){ 125, 249, 25, 255 },0.6f)); 
        }
        else if(!ast->flags.isMJSelected){
            DrawRectangleRounded((Rectangle){ast->_rectangles.MoveJokerBounds.x,ast->_rectangles.MoveJokerBounds.y,ast->_rectangles.MoveJokerBounds.width,2.45*ast->_rectangles.MoveJokerBounds.height/5},0.25f,10,ColorAlpha((Color){25,35,55,255}, 0.72f));
        }
        if(ast->flags.isCCJSelected){
            DrawRectangleRounded((Rectangle){ast->_rectangles.ChangeColorJokerBounds.x,ast->_rectangles.ChangeColorJokerBounds.y,ast->_rectangles.ChangeColorJokerBounds.width,2.45*ast->_rectangles.ChangeColorJokerBounds.height/5},0.25f,10,ColorAlpha((Color){ 125, 249, 25, 255 },0.6f)); 
        }
        else if(!ast->flags.isCCJSelected){
            DrawRectangleRounded((Rectangle){ast->_rectangles.ChangeColorJokerBounds.x,ast->_rectangles.ChangeColorJokerBounds.y,ast->_rectangles.ChangeColorJokerBounds.width,2.45*ast->_rectangles.ChangeColorJokerBounds.height/5},0.25f,10,ColorAlpha((Color){25,35,55,255}, 0.72f));
        }

    } 


    DrawTexture(ast->ChangeColorJoker,ast->_rectangles.ChangeColorJokerBounds.x+3,ast->_rectangles.ChangeColorJokerBounds.y,WHITE);
    DrawTexture(ast->DestroyJoker,ast->_rectangles.DestroyJokerBounds.x+3,ast->_rectangles.DestroyJokerBounds.y,WHITE);
    DrawTexture(ast->MoveJoker,ast->_rectangles.MoveJokerBounds.x-19.7f,ast->_rectangles.MoveJokerBounds.y,WHITE);  

    
    DrawTextEx(ast->_Fonts.Font4,"150",(Vector2){ast->_rectangles.DestroyJokerBounds.x+ast->_rectangles.DestroyJokerBounds.width/2-8,ast->_rectangles.DestroyJokerBounds.y+ast->_rectangles.DestroyJokerBounds.height-75.0f},25,1.0f,ast->_Colors.DJCoinTextColor);
    DrawTextEx(ast->_Fonts.Font4,"90",(Vector2){ast->_rectangles.MoveJokerBounds.x+ast->_rectangles.DestroyJokerBounds.width/2-8,ast->_rectangles.MoveJokerBounds.y+ast->_rectangles.MoveJokerBounds.height-75.0f},25,1.0f,ast->_Colors.MJCoinTextColor);
    DrawTextEx(ast->_Fonts.Font4,"50",(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+ast->_rectangles.ChangeColorJokerBounds.width/2-8,ast->_rectangles.ChangeColorJokerBounds.y+ast->_rectangles.ChangeColorJokerBounds.height-75.0f},25,1.0f,ast->_Colors.CCJCoinTextColor);

}
void ResetJoker(GameAssets* ast){
    if(IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)||ast->flags.isMenuOpen){
        ast->flags.isDJSelected = false;
        ast->flags.isMJSelected = false;
        ast->flags.isMoveSourceSelected = false; // Move joker'in taşıma bayrağını da sıfırla
        ast->flags.isCCJSelected = false;
        ast->_Colors.JokerSelection = BLANK;
    }
}
void DestroyJokerUse(GameAssets* ast){
    // GENERAL DEFINITION
    Vector2 mouse = GetVirtualMousePosition(ast);
    int neighbor[6][2];

    // --- 1. TAM GÜVENLİK KONTROLÜ ---
    // Sadece sonuncuyu değil, dizideki TÜM uçan taşları kontrol etmeliyiz!
    bool isMerging = false;
    for(int i = 0; i < MAX_FLYING_HEX; i++){
        if(ast->world.flyingHexes[i].isActive){
            isMerging = true;
            break; // Bir tane bile uçan varsa döngüyü kes, merge işlemi var demektir.
        }
    }

    // DESTROY JOKER RENK
    if(ast->_integers.savedCoins >= ast->_integers.DJPrice){
        ast->_Colors.DJCoinTextColor = WHITE;
    } else {
        ast->_Colors.DJCoinTextColor = RED;
    }

    // JOKERİ TIKLAMA VE SEÇME
    if(CheckCollisionPointRec(mouse, ast->_rectangles.DestroyJokerBounds)){
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
            ast->flags.isMJSelected = false;
            ast->flags.isCCJSelected = false;
            if(ast->_integers.savedCoins >= ast->_integers.DJPrice){
                ast->flags.isDJSelected = true; 
            } else {
                PlaySound(ast->errorSound);
            }
        }
    }
    if(IsKeyPressed(KEY_Z)&&!ast->flags.isDJSelected){
        ast->flags.isMJSelected = false;
        ast->flags.isCCJSelected = false;
        if(ast->_integers.savedCoins >= ast->_integers.DJPrice){
            ast->flags.isDJSelected = true; 
        } else {
            PlaySound(ast->errorSound);
        }
    }
    else if(IsKeyPressed(KEY_Z)&&ast->flags.isDJSelected){
        ast->flags.isDJSelected=false;
    }
    
    // JOKERİ KULLANMA
    if(ast->flags.isDJSelected && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        // Eğer havada taş varsa (isMerging true ise) hiçbir şey yapma, bekle!
        if (isMerging) return; 

        for(int y = 0 ; y < ROWS; y++){
            for(int x = 0; x < COLS; x++){
                
                // Hedef geçerli mi? (Dolu mu, kilitli değil mi?)
                if(CheckCollisionPointCircle(mouse, ast->world.platform[y][x].position, ast->world.platform[y][x].radius*0.9f) && 
                   ast->world.platform[y][x].isActive && 
                   !ast->world.platform[y][x].isLocked&&!ast->world.platform[y][x].isMoneyLocked)
                {
                    // SİSTEMDEN DEĞİL, BURADAN TANIMLIYORUZ (Eski totalStack yerine)
                    int hitDamage = 0;
                    
                    // En üstten 10 taşı (veya daha azını) kır
                    if(ast->world.platform[y][x].stackSize <= 10){
                        hitDamage = ast->world.platform[y][x].stackSize;
                    } else {
                        hitDamage = 10;
                    }

                    // --- KOMŞU KİLİTLERE HASAR VER ---
                    GetHexNeighbors(y, x, neighbor);
                    for(int p = 0; p < 6; p++){
                        int ny = neighbor[p][0];
                        int nx = neighbor[p][1];
                        if(ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS){
                            if(ast->world.platform[ny][nx].isLocked){
                                if(ast->world.platform[ny][nx].lockCounter > hitDamage){
                                    ast->world.platform[ny][nx].lockCounter -= hitDamage;
                                } else {
                                    ast->world.platform[ny][nx].lockCounter = 0;
                                    ast->world.platform[ny][nx].isLocked = false;
                                    ast->world.platform[ny][nx].isActive = false; // Kilit kırılınca petek boşalır
                                    ast->_integers.brokenLockCount++;
                                }
                            }
                        }
                    }
                    
                    //  --- KARIŞIK RENK Mİ KONTROLÜ (RADAR) --- 
                    int startIndex = ast->world.platform[y][x].stackSize - hitDamage;
                    if(startIndex < 0) startIndex = 0; // Güvenlik kilidi
                    
                    Color topColor = ast->world.platform[y][x].color[ast->world.platform[y][x].stackSize - 1];
                    bool isMixed = false;
                    
                    for(int c = startIndex; c < ast->world.platform[y][x].stackSize; c++){
                        // Eğer yığının içindeki bir renk, en üstteki renge eşit değilse karışıktır!
                        if(!ColorIsEqual(ast->world.platform[y][x].color[c], topColor)) {
                            isMixed = true;
                            break;
                        }
                    }

                    // --- ANA PETEĞİ GÜNCELLE ---
                    ast->_integers.brokenHexCount += hitDamage;
                    ast->world.platform[y][x].stackSize -= hitDamage;
                    
                    // Kazanılan Skor ve Animasyon Tetikleyici
                    int kazanilanSkor = hitDamage ; // Çarpan eklendi!
                    ast->_integers.score += kazanilanSkor;
                    
                    // Eğer karışıksa şifre olarak BLANK gönderiyoruz, değilse kendi rengini (Örn: Mavi) gönderiyoruz:
                    Color floatColor = isMixed ? BLANK : topColor;
                    TriggerFloatingText(ast, ast->world.platform[y][x].position, kazanilanSkor, floatColor, false);
                    
                    // Altta kalan taşlar varsa birleşme (merge) tetikle
                    MergeBlocks(ast, y, x);
                    
                    // Eğer petek tamamen boşaldıysa güvenli bir şekilde kapat
                    if(ast->world.platform[y][x].stackSize <= 0){
                        ast->world.platform[y][x].stackSize = 0;
                        ast->world.platform[y][x].isActive = false;
                    }
                    
                    ast->flags.isDJSelected = false;
                    ast->_integers.savedCoins -= ast->_integers.DJPrice;
                    
                    SaveCoinsOnly(ast);
                    // İşlem başarıyla bittiyse döngüleri boşuna yorma, çık
                    return; 
                }
            }
        }
    }
}
void UpdateMoveJokerLogic(GameAssets* ast) { 
    Vector2 mouse = GetVirtualMousePosition(ast);
    
    // 1. GÜVENLİK KİLİDİ: Uçan altıgen varsa işlem yapma
    bool isMerging = false;
    for(int i = 0; i < MAX_FLYING_HEX; i++){
        if(ast->world.flyingHexes[i].isActive){
            isMerging = true;
            break;
        }
    }
    if(ast->_integers.savedCoins>=ast->_integers.MJPrice){
        ast->_Colors.MJCoinTextColor=WHITE;
    }
    else{
        ast->_Colors.MJCoinTextColor=RED;
    }
    // --- JOKER AKTİVASYONU ---
    if (CheckCollisionPointRec(mouse, ast->_rectangles.MoveJokerBounds)) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            ast->flags.isDJSelected = false; 
            ast->flags.isCCJSelected = false;
            if(ast->_integers.savedCoins>=ast->_integers.MJPrice){
                ast->flags.isMoveSourceSelected = false;
                ast->flags.isMJSelected = true;
                if (isMerging) {
                    PlaySound(ast->errorSound); // Merge varken butona basılırsa hata ver
                    return;
                }
            }  
            else{
                PlaySound(ast->errorSound);
            }
        }
    }


    if(IsKeyPressed(KEY_X)&&!ast->flags.isMJSelected){
        ast->flags.isDJSelected = false;
        ast->flags.isCCJSelected = false;
        if(ast->_integers.savedCoins >= ast->_integers.MJPrice){
            ast->flags.isMJSelected = true; 
        } else {
            PlaySound(ast->errorSound);
        }
    }
    else if(IsKeyPressed(KEY_X)&&ast->flags.isMJSelected){
        ast->flags.isMJSelected=false;
    }


    if (ast->flags.isMJSelected) {
        // --- A) TUTMA ANI (Drag Start) ---
        // Burada Down kullanmak daha akıcı bir sürükleme sağlar
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !ast->flags.isMoveSourceSelected) {
            if (isMerging) return; // Havada taş varken yeni taş sökülmesin
            //if(ast->_integers.value!=9&&ast->_integers.value!=5&&ast->_integers.value!=6&&ast->_integers.value!=7)return;
            for (int y = 0; y < ROWS; y++) {
                for (int x = 0; x < COLS; x++) {
                    if (ast->world.platform[y][x].isAvailable && ast->world.platform[y][x].isActive && !ast->world.platform[y][x].isLocked &&!ast->world.platform[y][x].isMoneyLocked) {
                        if (CheckCollisionPointCircle(mouse, ast->world.platform[y][x].position, ast->world.platform[y][x].radius)) {
                            ast->_integers.moveSourceX = x;
                            ast->_integers.moveSourceY = y;
                            ast->flags.isMoveSourceSelected = true;
                            PlaySound(ast->holdSound);
                            return; 
                        }
                    }
                }
            }
        }

        // --- B) BIRAKMA ANI (Drop / Yerine Dönme) ---
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && ast->flags.isMoveSourceSelected) {
            // Kritik: Eğer parça elindeyken merge başladıysa, yerleştirmeye izin verme (Geri dönsün)
            if (isMerging) {
                ast->flags.isMoveSourceSelected = false;
                return;
            }

            bool success = false;
            int sy = ast->_integers.moveSourceY;
            int sx = ast->_integers.moveSourceX;

            for (int y = 0; y < ROWS; y++) {
                for (int x = 0; x < COLS; x++) {
                    if (ast->world.platform[y][x].isAvailable && !ast->world.platform[y][x].isLocked) {
                        if (CheckCollisionPointCircle(mouse, ast->world.platform[y][x].position, ast->world.platform[y][x].radius)) {
                            
                            // Hedef BOŞ mu ve kaynakla aynı yer değil mi?
                            if (!ast->world.platform[y][x].isActive) {
                                // VERİLERİ TAŞI
                                ast->world.platform[y][x].isActive = true;
                                ast->world.platform[y][x].stackSize = ast->world.platform[sy][sx].stackSize;
                                for (int s = 0; s < ast->world.platform[sy][sx].stackSize; s++) {
                                    ast->world.platform[y][x].color[s] = ast->world.platform[sy][sx].color[s];
                                }

                                // KAYNAĞI TEMİZLE
                                ast->world.platform[sy][sx].isActive = false;
                                ast->world.platform[sy][sx].stackSize = 0;

                                PlaySound(ast->releaseSound);
                                MergeBlocks(ast, y, x); 
                                
                                success = true;
                                ast->_integers.savedCoins-=ast->_integers.MJPrice;
                                SaveCoinsOnly(ast);
                                ast->flags.isMJSelected = false; // Başarı durumunda jokeri kapat
                                break;
                            }
                        }
                    }
                }
                if (success) break;
            }
            
            // Başarılı olsa da olmasa da seçimi bitir (Başarısızsa zaten continue sayesinde yerinde görünür)
            ast->flags.isMoveSourceSelected = false; 
        }
    }
}
void DrawMoveJokerGhost(GameAssets* ast) {
    if (ast->flags.isMJSelected && ast->flags.isMoveSourceSelected) {
        Vector2 mouse = GetVirtualMousePosition(ast);
        int sx = ast->_integers.moveSourceX;
        int sy = ast->_integers.moveSourceY;

        // Fareyi yığının ortasına hizala
        Vector2 p = mouse;
        p.y += (ast->world.platform[sy][sx].stackSize * ast->_floats.thickness) / 2.0f;

        for (int s = 0; s < ast->world.platform[sy][sx].stackSize; s++) {
            float yOffset = s * 2.5f; 
            Vector2 currentPos = { p.x, -yOffset + p.y - (s * ast->_floats.thickness) };
            
            int iconX = (int)(currentPos.x - (ast->hexaIcon.width / 2.0f));
            int iconY = (int)(currentPos.y - (ast->hexaIcon.height / 2.0f));
            
            // Saydam çizim
            DrawTexture(ast->hexaIcon, iconX, iconY, ColorAlpha(ast->world.platform[sy][sx].color[s], 0.7f));
            
            if (s == ast->world.platform[sy][sx].stackSize - 1) {
                DrawTexture(ast->hexaIcon, iconX, iconY, Fade(RAYWHITE, 0.2f));
            }
        }
    }
}
void ColorPaletteUse(GameAssets* ast){ 
    Vector2 mouse=GetVirtualMousePosition(ast);
    bool isMerging=false;
    
    if(ast->_integers.savedCoins>=ast->_integers.CCJPrice){
        ast->_Colors.CCJCoinTextColor=WHITE;
    }
    else{
        ast->_Colors.CCJCoinTextColor=RED;
    }
    for(int p=0;p<MAX_FLYING_HEX;p++){
        if(ast->world.flyingHexes[p].isActive)isMerging=true;
    }
    if (CheckCollisionPointRec(mouse, ast->_rectangles.ChangeColorJokerBounds)) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            ast->flags.isMJSelected = false;
            ast->flags.isDJSelected = false; 
            if(ast->_integers.savedCoins>=ast->_integers.CCJPrice){
                ast->flags.isCCJSelected =true;

            }
            else{
                PlaySound(ast->errorSound);
            }
            
        }
        
    }
    
    // --- İPTAL (SAĞ TIK) ---
    if(IsKeyPressed(KEY_C)&&!ast->flags.isCCJSelected){
        ast->flags.isMJSelected = false;
        ast->flags.isDJSelected = false;
        if(ast->_integers.savedCoins >= ast->_integers.CCJPrice){
            ast->flags.isCCJSelected = true; 
        } else {
            PlaySound(ast->errorSound);
        }
    }
    else if(IsKeyPressed(KEY_C)&&ast->flags.isCCJSelected){
        ast->flags.isCCJSelected=false;
    }
    
    if(CheckCollisionPointCircle(mouse,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x-35,ast->_rectangles.ChangeColorJokerBounds.y-20},ast->_floats.circleColorRadius)&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        ast->_Colors.JokerSelection = RED;
    }
    else if(CheckCollisionPointCircle(mouse,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x-10.0f,ast->_rectangles.ChangeColorJokerBounds.y-40.0f},ast->_floats.circleColorRadius)&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        ast->_Colors.JokerSelection = ColorBrightness(DARKGRAY,0.3f);
    }
    else if(CheckCollisionPointCircle(mouse,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+20,ast->_rectangles.ChangeColorJokerBounds.y-53},ast->_floats.circleColorRadius)&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        ast->_Colors.JokerSelection = YELLOW;
    }
    else if(CheckCollisionPointCircle(mouse,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+50,ast->_rectangles.ChangeColorJokerBounds.y-53},ast->_floats.circleColorRadius)&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        ast->_Colors.JokerSelection = GREEN;
    }
    else if(CheckCollisionPointCircle(mouse,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+80,ast->_rectangles.ChangeColorJokerBounds.y-40},ast->_floats.circleColorRadius)&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        ast->_Colors.JokerSelection = BLUE;
    }
    else if(CheckCollisionPointCircle(mouse,(Vector2){ast->_rectangles.ChangeColorJokerBounds.x+105,ast->_rectangles.ChangeColorJokerBounds.y-20},ast->_floats.circleColorRadius)&&IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        ast->_Colors.JokerSelection = MAGENTA;    
    }
    if(ast->flags.isCCJSelected&&!ColorIsEqual(ast->_Colors.JokerSelection,BLANK)){
        for(int y=0;y<ROWS;y++){
            for(int x=0;x<COLS;x++){
                 
                if(CheckCollisionPointCircle(mouse,ast->world.platform[y][x].position,ast->world.platform[y][x].radius)){
                    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)&&ast->world.platform[y][x].isActive&&!ast->world.platform[y][x].isLocked&&!ast->world.platform[y][x].isMoneyLocked){
                        if(ast->_integers.savedCoins>=ast->_integers.CCJPrice){
                            ast->_integers.savedCoins-=ast->_integers.CCJPrice;
                            SaveCoinsOnly(ast);
                            PlaySound(ast->paintSound);
                            for(int i=0;i<ast->world.platform[y][x].stackSize;i++){
                                if(!isMerging){
                                    ast->world.platform[y][x].color[i]=ast->_Colors.JokerSelection;
                                   
                                    if(ast->world.platform[y][x].stackSize>=10){
                                        ast->world.platform[y][x].stackSize=0;
                                        ast->world.platform[y][x].isActive=false;

                                    }
                                    ast->flags.isCCJSelected=false;
                                    MergeBlocks(ast,y,x);
                                }
                            } 
                        } 
                    }
                }
            }
        }
    }   
}
void DrawColorPalette(GameAssets* ast) {
    static float timer = 0.0f;
    Vector2 mouse = GetVirtualMousePosition(ast);

    if (ast->flags.isCCJSelected) {
        timer += GetFrameTime();

        // 1. KIRMIZI
        if (timer > 0.65f) {
            Vector2 pos = {ast->_rectangles.ChangeColorJokerBounds.x - 35, ast->_rectangles.ChangeColorJokerBounds.y - 20};
            DrawCircleV(pos, ast->_floats.circleColorRadius, RED);
            DrawCircleLinesV(pos, ast->_floats.circleColorRadius, BLACK);
            DrawTextEx(ast->_Fonts.Font4,"1",(Vector2){pos.x-5,pos.y-9},18,1.0f,WHITE);
            if ((CheckCollisionPointCircle(mouse, pos, ast->_floats.circleColorRadius) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))||IsKeyPressed(KEY_ONE)) {
                ast->_Colors.JokerSelection = RED;
            }
            if(CheckCollisionPointCircle(mouse,pos,ast->_floats.circleColorRadius)){
                DrawCircleLinesV(pos, ast->_floats.circleColorRadius, WHITE);
            }
        }

        // 2. GRİ
        if (timer > 0.55f) {
            Vector2 pos = {ast->_rectangles.ChangeColorJokerBounds.x - 10.0f, ast->_rectangles.ChangeColorJokerBounds.y - 40.0f};
            DrawCircleV(pos, ast->_floats.circleColorRadius, ColorBrightness(DARKGRAY, 0.3f));
            DrawCircleLinesV(pos, ast->_floats.circleColorRadius, BLACK);
            DrawTextEx(ast->_Fonts.Font4,"2",(Vector2){pos.x-5,pos.y-9},18,1.0f,WHITE);
            if ((CheckCollisionPointCircle(mouse, pos, ast->_floats.circleColorRadius) &&IsMouseButtonPressed(MOUSE_LEFT_BUTTON))||IsKeyPressed(KEY_TWO)) {
                ast->_Colors.JokerSelection = ColorBrightness(DARKGRAY, 0.3f);
            }
            if(CheckCollisionPointCircle(mouse,pos,ast->_floats.circleColorRadius)){
                DrawCircleLinesV(pos, ast->_floats.circleColorRadius, WHITE);
            }
        }

        // 3. SARI
        if (timer > 0.45f) {
            Vector2 pos = {ast->_rectangles.ChangeColorJokerBounds.x + 20, ast->_rectangles.ChangeColorJokerBounds.y - 53};
            DrawCircleV(pos, ast->_floats.circleColorRadius, YELLOW);
            DrawCircleLinesV(pos, ast->_floats.circleColorRadius, BLACK);
            DrawTextEx(ast->_Fonts.Font4,"3",(Vector2){pos.x-5,pos.y-9},18,1.0f,WHITE);
            if ((CheckCollisionPointCircle(mouse, pos, ast->_floats.circleColorRadius) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))||IsKeyPressed(KEY_THREE)) {
                ast->_Colors.JokerSelection = YELLOW;
            }
            if(CheckCollisionPointCircle(mouse,pos,ast->_floats.circleColorRadius)){
                DrawCircleLinesV(pos, ast->_floats.circleColorRadius, WHITE);
            }
        }

        // 4. YEŞİL
        if (timer > 0.35f) {
            Vector2 pos = {ast->_rectangles.ChangeColorJokerBounds.x + 50, ast->_rectangles.ChangeColorJokerBounds.y - 53};
            DrawCircleV(pos, ast->_floats.circleColorRadius, GREEN);
            DrawCircleLinesV(pos, ast->_floats.circleColorRadius, BLACK);
            DrawTextEx(ast->_Fonts.Font4,"4",(Vector2){pos.x-5,pos.y-9},18,1.0f,WHITE);
            if ((CheckCollisionPointCircle(mouse, pos, ast->_floats.circleColorRadius) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))||IsKeyPressed(KEY_FOUR)) {
                ast->_Colors.JokerSelection = GREEN;
            }
            if(CheckCollisionPointCircle(mouse,pos,ast->_floats.circleColorRadius)){
                DrawCircleLinesV(pos, ast->_floats.circleColorRadius, WHITE);
            }
        }

        // 5. MAVİ
        if (timer > 0.25f) {
            Vector2 pos = {ast->_rectangles.ChangeColorJokerBounds.x + 80, ast->_rectangles.ChangeColorJokerBounds.y - 40};
            DrawCircleV(pos, ast->_floats.circleColorRadius, BLUE);
            DrawCircleLinesV(pos, ast->_floats.circleColorRadius, BLACK);
            DrawTextEx(ast->_Fonts.Font4,"5",(Vector2){pos.x-5,pos.y-9},18,1.0f,WHITE);
            if ((CheckCollisionPointCircle(mouse, pos, ast->_floats.circleColorRadius) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))||IsKeyPressed(KEY_FIVE)) {
                ast->_Colors.JokerSelection = BLUE;
            }
            if(CheckCollisionPointCircle(mouse,pos,ast->_floats.circleColorRadius)){
                DrawCircleLinesV(pos, ast->_floats.circleColorRadius, WHITE);
            }
        }

        // 6. MAGENTA
        if (timer > 0.15f) {
            
            Vector2 pos = {ast->_rectangles.ChangeColorJokerBounds.x + 105, ast->_rectangles.ChangeColorJokerBounds.y - 20};
            DrawCircleV(pos, ast->_floats.circleColorRadius, MAGENTA);
            DrawCircleLinesV(pos, ast->_floats.circleColorRadius, BLACK);
            DrawTextEx(ast->_Fonts.Font4,"6",(Vector2){pos.x-5,pos.y-9},18,1.0f,WHITE);      
            if ((CheckCollisionPointCircle(mouse, pos, ast->_floats.circleColorRadius) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))||IsKeyPressed(KEY_SIX)) {
                ast->_Colors.JokerSelection = MAGENTA;
            }
            if(CheckCollisionPointCircle(mouse,pos,ast->_floats.circleColorRadius)){
                DrawCircleLinesV(pos, ast->_floats.circleColorRadius, WHITE);
            }
        }

        // --- FIRÇA ÇİZİMİ ---
        // Eğer JokerSelection atanmışsa (varsayılan gri/beyaz değilse) fırçayı çiz
        if (ast->flags.isCCJSelected) {
            HideCursor();
            ast->brush = ast->blankBrush;
            // Hangi rengin fırçası çizilecek? (Mevcut JokerSelection rengine göre karar ver)
            if (ColorIsEqual(ast->_Colors.JokerSelection, RED)) ast->brush = ast->redBrush;
            else if (ColorIsEqual(ast->_Colors.JokerSelection, ColorBrightness(DARKGRAY, 0.3f))) ast->brush = ast->grayBrush;
            else if (ColorIsEqual(ast->_Colors.JokerSelection, YELLOW)) ast->brush = ast->yellowBrush;
            else if (ColorIsEqual(ast->_Colors.JokerSelection, GREEN)) ast->brush = ast->greenBrush;
            else if (ColorIsEqual(ast->_Colors.JokerSelection, BLUE)) ast->brush = ast->blueBrush;
            else if (ColorIsEqual(ast->_Colors.JokerSelection, MAGENTA)) ast->brush = ast->magentaBrush;
            else if(ColorIsEqual(ast->_Colors.JokerSelection, BLANK)) ast->brush = ast->blankBrush;
            // Texture yüklüyse çiz
            DrawTexture(ast->brush, mouse.x - ast->brush.width/2+10, mouse.y - ast->brush.height/2+10, WHITE);
        }

    } else {
        timer = 0.0f;
        ast->_Colors.JokerSelection = BLANK;
        ShowCursor();
    }
}
void DrawCoinHUD(GameAssets* ast) {
    // 1. Yazının genişliğini ölç (1 altın da olsa 99999 altın da olsa kutu tam oturacak)
    const char* coinText = TextFormat("%d", ast->_integers.savedCoins);
    Vector2 textSize = MeasureTextEx(ast->_Fonts.Font4, coinText, 30, 1.0f);
    
    // 2. Kutu boyutlarını hesapla
    float padding = 12.0f;
    float boxWidth = ast->CoinIcon.width + textSize.x + (padding * 2.5f);
    float boxHeight = 45.0f;
    
    // Ekranın sağ üst köşesine hizalama
    float startX = ast->_integers.screenWidth - boxWidth - 30.0f; 
    float startY = 30.0f;
    
    // 3. Arka planı çiz (Şeffaf siyah kapsül ve ince altın çerçeve)
    Rectangle hudRec = { startX, startY, boxWidth, boxHeight };
    DrawRectangleRounded(hudRec, 0.5f, 10, Fade(BLACK, 0.6f));
    DrawRectangleRoundedLines(hudRec, 0.5f, 10, Fade(GOLD, 0.8f));
    
    // 4. İkonu ve yazıyı çiz
    DrawTexture(ast->CoinIcon, startX + padding, startY + 7, WHITE);
    DrawTextEx(ast->_Fonts.Font4, coinText, (Vector2){startX + padding + ast->CoinIcon.width + 10, startY + 10}, 30, 1.0f, GOLD);
}
void OpenCellWithMoney(GameAssets* ast){
    Vector2 mouse = GetVirtualMousePosition(ast);
    for(int y=0;y<ROWS;y++){
        for(int x=0;x<COLS;x++){
            if(CheckCollisionPointCircle(mouse,ast->world.platform[y][x].position,ast->world.platform[y][x].radius)){
                if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)&&!ast->flags.isCCJSelected&&!ast->flags.isMJSelected&&!ast->flags.isDJSelected){
                    if(ast->world.platform[y][x].isMoneyLocked && ast->_integers.savedCoins>=ast->world.platform[y][x].LockPrice){
                        ast->_integers.savedCoins-=ast->world.platform[y][x].LockPrice;
                        SaveCoinsOnly(ast);
                        ast->world.platform[y][x].isMoneyLocked=false;
                        ast->world.platform[y][x].isActive=false;
                        ast->world.platform[y][x].stackSize=0;
                        ast->world.platform[y][x].color[0]=(Color){255,255,255,255};
                    }
                }
            }
        }
    }
}
// --- 1. OYUN MANTIĞI (Fizik, Tıklamalar, Süreler, Müzik) ---
// YENİ: BASİT KAZANMA (WIN) EKRANI
void GameWinScreen(GameAssets* ast) {

    ast->flags.isCCJSelected=false;
    ast->flags.isMJSelected=false;
    ast->flags.isDJSelected=false;
    // --- STATIC STATE ---
    static bool soundPlayed = false;
    static float startHeight = -300.0f;
    static float iconScale = 1.0f;
    static Vector2 iconPos;
    static float timer = 0.0f;
    
    ast->flags.isCCJSelected = false;
    float sw = ast->_integers.screenWidth;
    float sh = ast->_integers.screenHeight;

    // --- FIRST ENTER RESET ---
    if (ast->flags.firstEnter) {
        startHeight = -300.0f;
        iconScale = 1.0f;
        timer = 0.0f;
        soundPlayed = false;

        iconPos = (Vector2){ sw/2 - 125, -300.0f };
        ast->flags.panelReady = false;
        ast->flags.firstEnter = false;
    }

    float finalHeight = sh/2 - 300;

    // =====================================================
    // MANTIK VE ANİMASYON HESAPLAMALARI
    // =====================================================
    if (!ast->flags.panelReady) {
        startHeight += 2500.0f * GetFrameTime();
        iconPos.y = startHeight;

        if (startHeight >= finalHeight) {
            startHeight = finalHeight;
            iconPos.y = finalHeight;

            if (!soundPlayed) {
                PlaySound(ast->RIPSound); 
                soundPlayed = true;
            }

            ast->flags.panelReady = true;
            timer = 0.0f; 
        }
    }
    
    Vector2 mouse = GetVirtualMousePosition(ast);
    Rectangle winHomeBtn = { sw/2 - 160, sh/2 + 325, (float)ast->homeIcon.width, (float)ast->homeIcon.height };
    Rectangle nextBtn = { sw/2 + 20, sh/2 + 332, 230, 60 };

    if (ast->flags.panelReady) {
        timer += GetFrameTime();
        
        // --- MOVE (İkon küçülüp sağ alta gider) ---
        if (timer >= 1.5f) {
            Vector2 targetPos = { sw/2 + 150, sh/2 + 140 };
            float targetScale = 0.31f;
            float speed = 5.0f;
            iconPos.x += (targetPos.x - iconPos.x) * speed * GetFrameTime();
            iconPos.y += (targetPos.y - iconPos.y) * speed * GetFrameTime();
            iconScale += (targetScale - iconScale) * speed * GetFrameTime();
        }
        
        // --- TIKLAMALAR VE HOVER ---
        if (timer >= 0.8f) {
            if (CheckCollisionPointRec(mouse, winHomeBtn)) {
                winHomeBtn.y -= 5; 
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    ast->flags.firstEnter = true;
                    ResetGame(ast); 
                    ast->world.currentState = STATE_MAIN_MENU; 
                }
            }
            if (CheckCollisionPointRec(mouse, nextBtn)) {
                nextBtn.y -= 5; 
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    if (ast->_integers.selectedLevel < 5) ast->_integers.selectedLevel++;
                    else ast->_integers.selectedLevel = 1; 
                    
                    ast->flags.firstEnter = true;
                    ast->flags.levelJustSelected = true; 
                    ast->world.currentState = STATE_GAME; 
                }
            }
        }
    }

    // =====================================================
    // ÇİZİM AŞAMASI (SİHİRLİ KISIM)
    // =====================================================
    BeginDrawing(); 
        ClearBackground(BLACK); // Kenardaki Letterbox boşlukları siyah

        // 1. OYUNUN SON KARESİNİ EKRANA BAS VE BULANIKLAŞTIR
        BeginShaderMode(ast->blurShader);
            DrawTexturePro(ast->target.texture,
                (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
                ast->_rectangles.renderRec, 
                (Vector2){ 0, 0 }, 0.0f, WHITE);
        EndShaderMode();
        
        // 2. ÜZERİNİ HAFİFÇE KARART (Yazıların okunabilmesi için)
        DrawRectangleRec(ast->_rectangles.renderRec, Fade(BLACK, 0.5f));
        
        // 3. KAMERA İLE ARAYÜZÜ (UI) SANAL KOORDİNATLARA GÖRE ÇİZ!
        Camera2D uiCamera = { 0 };
        uiCamera.offset = (Vector2){ ast->_rectangles.renderRec.x, ast->_rectangles.renderRec.y };
        uiCamera.target = (Vector2){ 0.0f, 0.0f };
        uiCamera.rotation = 0.0f;
        uiCamera.zoom = ast->_rectangles.renderRec.width / ast->_floats.virtualScreenWidth;

        BeginMode2D(uiCamera);
            
            // YAZILAR, PANELLER VE BUTONLAR
            DrawText("LEVEL CLEARED! YOU WIN!", sw/2 - 340, sh/2 - 120, 50, GOLD);

            if (ast->flags.panelReady && timer >= 0.8f) {
                CoinPanel(ast, sw/2 - 300, sh/2 - 45);
                
                DrawTextEx(ast->_Fonts.Font4, TextFormat("YOUR SCORE:%d", ast->_integers.score), 
                           (Vector2){ sw/2 - 200, 50 }, 60, 1.0f, BLUE);
                
                // Butonları Çiz
                DrawTexture(ast->homeIcon, winHomeBtn.x, winHomeBtn.y, WHITE);
                DrawRectangleRounded(nextBtn, 0.2f, 10, GREEN);
                DrawRectangleRoundedLines(nextBtn, 0.2f, 10, DARKGRAY);
                DrawTextEx(ast->_Fonts.Font4, "NEXT LEVEL", (Vector2){nextBtn.x + 30, nextBtn.y + 17}, 26, 1.0f,WHITE);
            }
            
            // GRAVE İKONU
            DrawTextureEx(ast->WinIcon, iconPos, 0.0f, iconScale, WHITE);

        EndMode2D();
    EndDrawing(); 
}
void MoveIdle(GameAssets* ast,int posX,int posY){
    static int currentFrame = 0;
    static float frameTimer = 0;
    int maxFrames = 11;

    int frameWidth = ast->character.width/maxFrames;
    int frameHeight = ast->character.height;

    Rectangle source = {currentFrame * frameWidth,0,frameWidth,frameHeight};

    frameTimer += GetFrameTime();
    if(frameTimer >= 0.08f){

        frameTimer = 0;

        currentFrame++;

        if(currentFrame >= maxFrames){
            currentFrame = 0;
        }
    }
    DrawTextureRec(ast->character,source,(Vector2){posX,posY},WHITE);
    
}
void JumpIdle(GameAssets* ast,int posX,int posY){
    static int currentFrame = 0;
    static float frameTimer = 0;
    int maxFrames=8;

    int frameWidth = ast->Owlet.width/maxFrames;
    int frameHeight = ast->Owlet.height;
    Rectangle dest = {posX, posY,frameWidth * 2.1f,frameHeight * 2.1f};
    Rectangle source = {currentFrame * frameWidth,0,frameWidth,frameHeight};

    frameTimer += GetFrameTime();
    if(frameTimer >= 0.08f){

        frameTimer = 0;

        currentFrame++;

        if(currentFrame >= maxFrames){
            currentFrame = 0;
        }
    }
    DrawTexturePro(ast->Owlet,source, dest,(Vector2){0,0}, 0.0f, WHITE);
}
// SADECE BANKADAKİ PARAYI ANINDA DOSYAYA ÇAKAN ÖZEL FONKSİYON (Alt+F4 Koruması)
void SaveCoinsOnly(GameAssets* ast) {
    if (strlen(ast->world.playerName) == 0) return; // İsimsizse işlem yapma

    PlayerScore scores[MAX_TOTAL_SCORES];
    // Çöp değerleri temizle
    for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
        strcpy(scores[i].name, "---");
        scores[i].score = 0;
        scores[i].coins = 0;
        scores[i].unlockedLevel = 1;
    }

    LoadHighScores(scores); // Dosyadaki mevcut durumu çek

    int foundIndex = -1;
    for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
        if (strcmp(scores[i].name, ast->world.playerName) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex != -1) {
        // Skora veya TotalCoin'e ASLA dokunma! Sadece harcanmış güncel bakiyeyi dosyaya yaz.
        scores[foundIndex].coins = ast->_integers.savedCoins; 
    } else {
        // Eğer oyuncu yepyeni biriyse ve ilk elinde joker aldıysa, onu dosyaya hemen ekle
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            if (strcmp(scores[i].name, "---") == 0) {
                strcpy(scores[i].name, ast->world.playerName);
                scores[i].score = ast->_integers.score;
                scores[i].coins = ast->_integers.savedCoins;
                scores[i].unlockedLevel = ast->_integers.unlockedLevel;
                if (scores[i].unlockedLevel < 1) scores[i].unlockedLevel = 1;
                break;
            }
        }
    }

    // Dosyaya (PlayerInfo.txt) şimşek hızında yazdır [cite: 8, 9]
    FILE *file = fopen("PlayerInfo.txt", "w");
    if (file != NULL) {
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            if (strcmp(scores[i].name, "---") != 0) {
                fprintf(file, "%s %d %d %d\n", scores[i].name, scores[i].score, scores[i].coins, scores[i].unlockedLevel);
            }
        }
        fclose(file);
    }
}
void UpdateGameState(GameAssets* ast) {
    // Sadece oyun içindeyken (STATE_GAME), menü kapalıyken ve oyun bitmemişken zamanı say!
    if(ast->world.currentState == STATE_GAME && !ast->flags.isMenuOpen && !ast->flags.isGameOver){
        ast->_floats.TotalPlayTime += GetFrameTime();
    }
    
    if(ast->flags.levelJustSelected){
        ResetGame(ast);      // 1. Skorları ve eldeki taşları sıfırla
        ReLoadGame(ast);     // 2. Haritayı (Grid'i) baştan diz
        ast->flags.levelJustSelected = false;
    }

    // --- KAZANMA DURUMU KONTROLÜ ---
       // --- KAZANMA DURUMU KONTROLÜ ---
    // 1. ÖNCE HAVADAKİ ANİMASYONLARIN BİTMESİNİ BEKLE!
    bool animationsOngoing = false;
    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (ast->world.flyingHexes[i].isActive) {
            animationsOngoing = true;
            break;
        }
    }

    // 2. EĞER HAVADA TAŞ YOKSA (Animasyonlar bittiyse) KAZANMAYA BAK:
    if (!animationsOngoing) {
        bool isWin = false;
        
        if (ast->_integers.targetLockCount > 0) {
            if (ast->_integers.brokenLockCount >= ast->_integers.targetLockCount) isWin = true;
        } else if (ast->_integers.targetHexCount > 0) {
            if (ast->_integers.brokenHexCount >= ast->_integers.targetHexCount) isWin = true;
        }

        // EĞER KAZANDIYSA!
        if (isWin) {
            // --- SİHİRLİ DOKUNUŞ: EĞER GEÇTİĞİ BÖLÜM AÇTIĞI SON BÖLÜMSE, LİMİTİ BİR ARTIR! ---
            if (ast->_integers.selectedLevel == ast->_integers.unlockedLevel && ast->_integers.unlockedLevel < 5) {
                ast->_integers.unlockedLevel++;
            }
            SaveScore(ast); // EMEKLERİ VE ALTINLARI KAYDET!
            ast->world.currentState = STATE_GAME_WIN; // WIN EKRANINA GEÇ!
        }
    }
    
    
    if (!ast->flags.isGameOver && !ast->flags.isMenuOpen) {
        UpdateHoveredCell(ast);
        HandleDragAndDrop(ast);
        HandleHoverSound(ast);
        UpdateWaitSlotsCell(ast);
        SetColorAccDayCycle(ast);
        DayCycle(ast);
        DestroyJokerUse(ast);
        UpdateMoveJokerLogic(ast);
        ColorPaletteUse(ast);
        OpenCellWithMoney(ast);
        ComboMaker(ast);
        // ---Game Over ve Skor Kaydı ---
        if(!ast->flags.isGameOver && isGridFull(ast)){
            SaveScore(ast);
            ast->flags.isGameOver = true;
            ast->world.currentState = STATE_GAME_OVER;
        }
    }
    ResetJoker(ast);
    //ComboMaker(ast);
    
    // --- Menü ve Müzik Güncellemeleri ---
    UpdateGameMusic(ast);
    CheckMenuStatus(ast);
    HandleMenuButtonClicks(ast);
    Return(ast);
    SetSoundsVolume(ast);
    SetMusicsVolume(ast);
    

}
void ComboMaker(GameAssets* ast)
{
    // 1. EKRANDAKİ AKSİYONU (HAREKETİ) KONTROL ET
    bool isActionOngoing = false;
    
    // A) Havada uçan taş var mı?
    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (ast->world.flyingHexes[i].isActive) {
            isActionOngoing = true;
            break;
        }
    }

    // B) Yerde patlamayı bekleyen 10'lu var mı? (Havada taş yoksa bile kontrol et)
    if (!isActionOngoing) {
        for (int y = 0; y < ROWS; y++) {
            for (int x = 0; x < COLS; x++) {
                if (ast->world.platform[y][x].isActive && ast->world.platform[y][x].stackSize >= 10) {
                    int size = ast->world.platform[y][x].stackSize;
                    Color topColor = ast->world.platform[y][x].color[size - 1];
                    int sameColorCount = 0;
                    for(int c = size - 1; c >= 0; c--){
                        if (ColorIsEqual(ast->world.platform[y][x].color[c], topColor)) sameColorCount++;
                        else break;
                    }
                    if (sameColorCount >= 10) {
                        isActionOngoing = true;
                        break; 
                    }
                }
            }
            if (isActionOngoing) break;
        }
    }

    // 2. KOMBO ZAMANLAYICISI VE MESAJ BASMA
    if (ast->_integers.comboCount >= 1) 
    {
        if (isActionOngoing) {
            // 🚨 SİHİR BURADA: Eğer ekranda hareket varsa, süreyi hep yenile! (BEKLE)
            ast->_floats.comboTimer = 0.5f; 
        } 
        else {
            // Hareket durduysa, artık süreyi geriye doğru sayabiliriz
            ast->_floats.comboTimer -= GetFrameTime();

            if (ast->_floats.comboTimer <= 0.0f) 
            {
                int ty = ast->_integers.lastComboY;
                int tx = ast->_integers.lastComboX;

                Vector2 messagePos = { 
                    ast->world.platform[ty][tx].position.x - 50, 
                    ast->world.platform[ty][tx].position.y - 40 
                };

                if (ast->_integers.comboCount >= 4) TriggerFloatingMessage(ast, messagePos, "UNBELIEVABLE", RED);
                else if (ast->_integers.comboCount == 3) TriggerFloatingMessage(ast, messagePos, "LEGENDARY", GOLD);
                else if (ast->_integers.comboCount == 2) TriggerFloatingMessage(ast, messagePos, "AWESOME", ORANGE);
                else if (ast->_integers.comboCount == 1) TriggerFloatingMessage(ast, messagePos, "GREAT", GREEN);

                // Mesaj basıldıktan sonra her şeyi SIFIRLA
                ast->_integers.comboCount = 0;
                ast->_floats.comboTimer = 0.0f;
            }
        }
    }
}
// --- 2. OYUN ÇİZİMİ (Ekrana Basılan Her Şey) ---
void DrawGameState(GameAssets* ast) {

    BeginDrawing();
        // Gerçek ekranın dışındaki boşlukları (Letterbox) siyah yap
        ClearBackground(BLACK); 
        
        IncreaseScoreBar(ast);

        // --- 2. ADIM: SANAL DOKUYA (TARGET) ÇİZİM BAŞLAR ---
        BeginTextureMode(ast->target);
            ClearBackground(WHITE);
            SetTheme(ast); // Arka plan (Morning/Night)

            int barWidth = 450; 
            int barHeight = 35;
            int barX = (ast->_integers.screenWidth - barWidth) / 2; 
            int barY = 50; 

            // Level Başlığı
            const char* levelTitle = TextFormat("LEVEL %d", ast->_integers.selectedLevel);
            Vector2 titleSize = MeasureTextEx(ast->_Fonts.Font4, levelTitle, 40, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, levelTitle, 
                       (Vector2){(ast->_integers.screenWidth - titleSize.x) / 2, 10}, 
                       40, 1.0f, ast->_Colors.ScoreColor);

            // Barı Çiz
            DrawScoreBar(ast, ast->_floats.scoreBarValue, ast->_floats.targetScoreValue, barX, barY, barWidth, barHeight);

            // Bar İçi Sayılar (Örn: 10 / 50)
            const char* barText = TextFormat("%d / %d", (int)ast->_floats.scoreBarValue, (int)ast->_floats.targetScoreValue);
            Vector2 textSize = MeasureTextEx(ast->_Fonts.Font4, barText, 25, 1.0f);
            DrawTextEx(ast->_Fonts.Font4, barText, 
                       (Vector2){barX + (barWidth / 2) - (textSize.x / 2), barY + 5}, 
                       25, 1.0f, BLACK);

            // --- OYUN NESNELERİ ---
            DrawJoker(ast); // Joker ikonları ve fiyatları

            DrawTexture(ast->PlayIcon, ast->_rectangles.PlayIconBounds.x, ast->_rectangles.PlayIconBounds.y, ast->_Colors.playColor);
            DrawTexture(ast->PauseIcon, ast->_rectangles.PauseIconBounds.x, ast->_rectangles.PauseIconBounds.y, ast->_Colors.pauseColor);
            
            UpdateCellColors(ast); // Petek vurgu renkleri
            TimedMessage(ast, ast->_integers.screenWidth - 500, ast->_integers.screenHeight - 50, 35, 3.0f, "The place already occupied!");
            
            DrawGameGrid(ast);          // 5x5 Izgara
            DrawMoveJokerGhost(ast);    // Move jokeri seçiliyse hayalet taş
            DrawColorPalette(ast);      // Renk değiştirme paleti
            UpdateAndDrawFlyingHexes(ast); // Uçan altıgenler
            DrawWaitArea(ast);          // Aşağıdaki 3'lü bekleme slotu
            refreshGame(ast);           // Yenileme ikonu işlemi                             
            UpdateAndDrawFloatingTexts(ast);
            DrawDayCycle(ast); // Güneş/Ay ikonu
            
            // --- OYUN İÇİ ALTIN HUD ---
            int inGameCoinX = ast->_rectangles.dayCylceBtnBounds.x + ast->_rectangles.dayCylceBtnBounds.width + 15;
            int inGameCoinY = ast->_rectangles.dayCylceBtnBounds.y + 10; 
            DrawTexture(ast->CoinIcon, inGameCoinX, inGameCoinY, WHITE);
            DrawTextEx(ast->_Fonts.Font4, TextFormat("%d", ast->_integers.savedCoins), 
                       (Vector2){inGameCoinX + 38, inGameCoinY + 2}, 26, 1.0f, GOLD);

            if (ast->flags.isMenuOpen) DrawCircleToSelect(ast);
            RefillWaitSlots(ast);
            
            // DİKKAT: DrawMenuUI() BURADAN SİLİNDİ!
            MoveIdle(ast,barX+barWidth,barY-barHeight-50);
            DrawPlayerNameHUD(ast);
        EndTextureMode(); // Sanal doku çizimi bitti (Sadece oyun dünyası)

        // --- 3. ADIM: SANAL DOKUYU GERÇEK EKRANA YANSIT (VE BLURLA) ---
        if (ast->flags.isMenuOpen) {
            BeginShaderMode(ast->blurShader);
                DrawTexturePro(ast->target.texture, 
                    (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
                    ast->_rectangles.renderRec, (Vector2){ 0, 0 }, 0.0f, WHITE);
            EndShaderMode();
            DrawRectangleRec(ast->_rectangles.renderRec, Fade(RAYWHITE, 0.3f));
        } else {
            DrawTexturePro(ast->target.texture, 
                (Rectangle){ 0, 0, (float)ast->target.texture.width, (float)-ast->target.texture.height },
                ast->_rectangles.renderRec, (Vector2){ 0, 0 }, 0.0f, WHITE);
        }


        Camera2D uiCamera = { 0 };
        uiCamera.offset = (Vector2){ ast->_rectangles.renderRec.x, ast->_rectangles.renderRec.y }; // Kenar boşluklarını hesaba kat
        uiCamera.target = (Vector2){ 0.0f, 0.0f };
        uiCamera.rotation = 0.0f;
        uiCamera.zoom = ast->_rectangles.renderRec.width / ast->_floats.virtualScreenWidth; // Pencereye göre büyüt/küçült

        BeginMode2D(uiCamera);
            DrawMenuUI(ast); // UI her zaman blur'un üstünde, net ve doğru yerde çizilir!
        EndMode2D();
    EndDrawing();
}

// MOTORU BAŞLATAN ŞALTER
void InitializeGameSystem(void) {
    // PENCEREYİ RESIZABLE (Boyutlandırılabilir) OLARAK AÇIYORUZ
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1700, 950, "Hexa Sort - Platform");
    InitAudioDevice();   
    SetTargetFPS(144);
    SetExitKey(0);
    SetRandomSeed(time(NULL));
}
void TriggerFloatingMessage(GameAssets* ast,Vector2 pos,const char* message, Color color)
{
    for (int i = 0; i < MAX_FLOATING_TEXT; i++) {

        if (!ast->world.floatingTexts[i].isActive &&
            !ast->flags.isGameOver)
        {
            ast->world.floatingTexts[i].position = pos;

            strcpy(ast->world.floatingTexts[i].text, message);

            ast->world.floatingTexts[i].color = color;

            ast->world.floatingTexts[i].lifetime = 0.0f;

            ast->world.floatingTexts[i].maxLifetime = 2.5f;

            ast->world.floatingTexts[i].isActive = true;

            ast->world.floatingTexts[i].isText = true;

            break;
        }
    }
}

// 2. Animasyonu Oynatan ve Çizen Motor
void TriggerFloatingText(GameAssets* ast, Vector2 pos, int amount, Color color, bool isCoin) {
    for (int i = 0; i < MAX_FLOATING_TEXT; i++) {
        if (!ast->world.floatingTexts[i].isActive&&!ast->flags.isGameOver) {
            ast->world.floatingTexts[i].position = pos;
            ast->world.floatingTexts[i].value = amount;
            ast->world.floatingTexts[i].color = color;
            ast->world.floatingTexts[i].isCoin = isCoin;
            ast->world.floatingTexts[i].lifetime = 0.0f;
            ast->world.floatingTexts[i].maxLifetime = 2.0f; // Ekranda 2 saniye kalacak
            ast->world.floatingTexts[i].isActive = true;
            break;
        }
    }
}
// 2. Animasyonu Oynatan ve Çizen Hibrit Motor
void UpdateAndDrawFloatingTexts(GameAssets* ast) {
    for (int i = 0; i < MAX_FLOATING_TEXT; i++) {
        FloatingText* ft = &ast->world.floatingTexts[i];

        if (ft->isActive) {
            // Y ekseninde yukarı doğru süzülme efekti ve Ömür Güncellemesi
            ft->position.y -= 45.0f * GetFrameTime();
            ft->lifetime += GetFrameTime();

            // Şeffaflık (Fade Out) Matematiği
            float alpha = 1.0f - (ft->lifetime / ft->maxLifetime);
            if (alpha < 0.0f) alpha = 0.0f;
            
            Color shadowColor = Fade(BLACK, alpha);

            // =======================================================
            // A) EĞER BU SADECE BİR YAZI İSE (GREAT, AWESOME vb.)
            // =======================================================
            if (ft->isText) {
                Color textColor = Fade(ft->color, alpha);
                DrawTextEx(ast->_Fonts.Font4, ft->text, ft->position, 40, 1.0f, textColor);
            }
            
            // =======================================================
            // B) EĞER BU BİR SAYI VE İKON İSE (+10, +50 vb.)
            // =======================================================
            else {
                float iconX = ft->position.x - 20;
                float iconY = ft->position.y;
                float textX, textY;
                Color textColor;

                // B.1) Altın İse
                if (ft->isCoin) {
                    textColor = Fade(GOLD, alpha);
                    textX = iconX + ast->CoinIcon.width + 5; 
                    textY = iconY + (ast->CoinIcon.height / 2.0f) - 15; 
                    DrawTextureEx(ast->CoinIcon, (Vector2){iconX, iconY}, 0.0f, 1.0f, Fade(WHITE, alpha));
                } 
                //  B.2) KARIŞIK RENK ALTIGEN İSE (BLANK Şifresiyle gelmişse)
                else if (ColorIsEqual(ft->color, BLANK)) {
                    // Zamanla değişen muazzam bir GÖKKUŞAĞI efekti oluşturuyoruz
                    Color rainbow = ColorFromHSV(fmodf(GetTime() * 150.0f, 360.0f), 0.8f, 0.9f);
                    textColor = Fade(rainbow, alpha);
                    
                    float scale = 0.5f; 
                    textX = iconX + (ast->ScoreBarHexagon.width * scale) + 5;
                    textY = iconY + ((ast->ScoreBarHexagon.height * scale) / 2.0f) - 15;
                    
                    // ScoreBarHexagon kendi orijinal rengiyle çıksın diye WHITE ile çizilir
                    DrawTextureEx(ast->ScoreBarHexagon, (Vector2){iconX, iconY}, 0.0f, scale, Fade(WHITE, alpha));
                }
                // B.3) NORMAL TEK RENK ALTIGEN İSE
                else {
                    textColor = Fade(ft->color, alpha);
                    float scale = 0.5f; 
                    textX = iconX + (ast->hexaIcon.width * scale) + 5;
                    textY = iconY + ((ast->hexaIcon.height * scale) / 2.0f) - 15;
                    
                    // Altıgeni kendi patlayan renginde çiz
                    DrawTextureEx(ast->hexaIcon, (Vector2){iconX, iconY}, 0.0f, scale, textColor);
                }

                // Yazıyı çiz (+ ve Sayı Gölgeli Olarak)
                DrawTextEx(ast->_Fonts.Font4, TextFormat("+%d", ft->value), (Vector2){textX + 2, textY + 2}, 30, 1.0f, shadowColor);
                DrawTextEx(ast->_Fonts.Font4, TextFormat("+%d", ft->value), (Vector2){textX, textY}, 30, 1.0f, textColor);
            }

            // Ömür dolunca uykuya al
            if (ft->lifetime >= ft->maxLifetime) {
                ft->isActive = false;
            }
        }
    }
}
void DestroyRandomHexagons(GameAssets *ast,int count) {

    // 1. dolu olan tüm peteklerin adreslerini array de kaydedeceğiz
    int activeCells[ROWS * COLS][2];
    int activeCount = 0;

    // 2. ızgarayı tara ve aktif petekleri bul
    for(int y=0;y<ROWS;y++) {
        for(int x=0;x<COLS;x++) {
            if((ast->world.platform[y][x].isActive && ast->world.platform[y][x].stackSize > 0)) {
                activeCells[activeCount][0]=y; //y kordinatı
                activeCells[activeCount][1]=x; // x mkordinatı
                activeCount++;
            }
        }
    }
    // 3. rastgele seç ve patlat
    for(int i=0;i<count;i++) {

        // KRİTİK GÜVENLİK KİLİDİ: Eğer silinecek taş kalmadıysa, döngüyü derhal durdur!
        if (activeCount <= 0) {
            break; 
        }

        // kalan dolu petekler arasından rastgele bir indeks seç
        int randIndex = GetRandomValue(0, activeCount - 1);
        int ty = activeCells[randIndex][0];
        int tx = activeCells[randIndex][1];
        //seçilen peteği yok et(sıfırla)
    
        ast->world.platform[ty][tx].isActive = false;
        ast->world.platform[ty][tx].stackSize= 0;
        
        // Aynı peteği bir daha seçmemek için,sildiğimiz peteği listeden çıkarıp diziyi sıkıştırıyoruz
        activeCells[randIndex][0]=activeCells[activeCount-1][0];
        activeCells[randIndex][1]=activeCells[activeCount-1][1];
        activeCount--;
    }
    // patlatma sesi çalmalı
    PlaySound(ast->refreshGameSound);

}
// OYUNCU İSMİ VE CANLI SKOR GÖSTERGESİ (Akıllı ve Çift Renkli Kapsül)
void DrawPlayerNameHUD(GameAssets* ast) {
    // Eğer oyuncu ismi boşsa boşuna çizme
    if (strlen(ast->world.playerName) == 0) return;

    // SİHİRLİ DOKUNUŞ: Win ve Game Over ekranlarında bu paneli GİZLE!
    // Çünkü o ekranlarda zaten kendi devasa skor tabelalarımız var, ekranı boğmaya gerek yok.
    if (ast->world.currentState == STATE_GAME_WIN || ast->world.currentState == STATE_GAME_OVER) {
        return; 
    }

    // 1. DURUMA GÖRE SKORU BELİRLE (Oyun içi anlık skor vs Menüdeki toplam skor)
    int displayScore = 0;
    const char* scorePrefix = "";

    if (ast->world.currentState == STATE_GAME) {
        // Oyundayken anlık artan skoru göster
        displayScore = ast->_integers.score;
        scorePrefix = "SCORE";
    } 
    else {
        // Score List veya diğer menülerdeyken TOPLAM skoru göster
        scorePrefix = "TOTAL SCORE";
        
        // RAM'e yüklenmiş olan skor tablosunda oyuncuyu arayıp toplam skorunu çekiyoruz
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            if (strcmp(ast->world.highScores[i].name, ast->world.playerName) == 0) {
                displayScore = ast->world.highScores[i].score;
                break;
            }
        }
    }

    int fontSize = 28;
    
    // 2. YAZILARI HAZIRLA
    const char* nameText = TextFormat("PLAYER: %s", ast->world.playerName);
    const char* scoreText = TextFormat("  |  %s: %d", scorePrefix, displayScore); 
    
    // 3. ÖLÇÜLERİ HESAPLA (Kutu metne göre otomatik uzayıp kısalır)
    Vector2 nameSize = MeasureTextEx(ast->_Fonts.Font4, nameText, fontSize, 1.0f);
    Vector2 scoreSize = MeasureTextEx(ast->_Fonts.Font4, scoreText, fontSize, 1.0f);
    
    float totalTextWidth = nameSize.x + scoreSize.x;
    float paddingX = 30.0f; 
    float paddingY = 8.0f;
    float boxWidth = totalTextWidth + (paddingX * 2.0f);
    float boxHeight = nameSize.y + (paddingY * 2.0f);
    
    // 4. EKRANIN ALT ORTASINA HİZALA VE ÇİZ
    float startX = (ast->_floats.virtualScreenWidth - boxWidth) / 2.0f;
    float startY = ast->_floats.virtualScreenHeight - boxHeight - 15.0f;
    
    Rectangle hudRec = { startX, startY, boxWidth, boxHeight };
    DrawRectangleRounded(hudRec, 0.5f, 10, Fade(BLACK, 0.6f));       
    DrawRectangleRoundedLines(hudRec, 0.5f, 10, Fade(GOLD, 0.8f));   
    
    // Önce İsmi Beyaz çiz
    DrawTextEx(ast->_Fonts.Font4, nameText, (Vector2){startX + paddingX, startY + paddingY}, fontSize, 1.0f, GOLD);
    
    // Hemen peşine Skoru Altın Rengiyle çiz
    DrawTextEx(ast->_Fonts.Font4, scoreText, (Vector2){startX + paddingX + nameSize.x, startY + paddingY}, fontSize, 1.0f, GOLD);
}
// EKRAN ESNEMELERİNİ VE LETTERBOX (SİYAH KENAR) HESAPLARINI YAPAN MOTOR
void UpdateRenderRectangle(GameAssets* ast) {
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    
    // Ekrana sığacak maksimum ölçek oranını (Scale) bul
    float scale = fminf(sw / ast->_floats.virtualScreenWidth, sh / ast->_floats.virtualScreenHeight);
    
    // renderRec'in genişlik ve yüksekliğini bu ölçeğe göre büyüt/küçült
    ast->_rectangles.renderRec.width = ast->_floats.virtualScreenWidth * scale;
    ast->_rectangles.renderRec.height = ast->_floats.virtualScreenHeight * scale;
    
    // Oyun alanını tam ortaya hizalamak için X ve Y boşluklarını (Siyah kenarlar) hesapla
    ast->_rectangles.renderRec.x = (sw - ast->_rectangles.renderRec.width) / 2.0f;
    ast->_rectangles.renderRec.y = (sh - ast->_rectangles.renderRec.height) / 2.0f;
}
void DrawLoadingScreen(float progress) {
    if (progress > 1.0f) progress = 1.0f; // %100'ü geçmesini engeller
    if (progress < 0.0f) progress = 0.0f; // Eksiye düşmesini engeller
    BeginDrawing();
    ClearBackground((Color){15,20,30,255}); //koyu arka plan
    const char* text="LOADING ASSETS...";
    int textWidth = MeasureText(text,40);
    DrawText(text,GetScreenWidth()/2 - textWidth/2,GetScreenHeight()/2 - 80,40,GOLD);

    //çubuk ayarları
    int barWidth=600;
    int barHeight=40;
    int barX=GetScreenWidth()/2 - barWidth/2;
    int barY=GetScreenHeight()/2;

   // Arka Plan (Boş Çubuk)
    DrawRectangleRounded((Rectangle){ (float)barX, (float)barY, (float)barWidth, (float)barHeight }, 0.5f, 10, DARKGRAY);
    
    // Dolu Kısım (İlerlemeye göre uzayan çubuk)
    DrawRectangleRounded((Rectangle){ (float)barX, (float)barY, barWidth * progress, (float)barHeight }, 0.5f, 10, GOLD);
    
    // Çerçeve
    DrawRectangleRoundedLines((Rectangle){ (float)barX, (float)barY, (float)barWidth, (float)barHeight }, 0.5f, 10,  WHITE);

    // Yüzde Yazısı
    const char* percentText = TextFormat("%% %d", (int)(progress * 100));
    DrawText(percentText, GetScreenWidth()/2 - MeasureText(percentText, 20)/2, barY + barHeight + 15, 20, RAYWHITE);

    EndDrawing();
    
}

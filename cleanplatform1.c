#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>

int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;
    int score = 0;
    float scoreBarValue = 0.0f;
    float targetScoreValue = 0.0f;
    float maxScoreBar = 100.0f; // barın dolacağı max değer
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");
    InitAudioDevice();   
    SetTargetFPS(60);
    SetRandomSeed(time(NULL));
    
    

    Sound mergeSound = LoadSound("SoundEffects\\mergeSound.mp3");
    Sound hoverSound = LoadSound("SoundEffects\\HoverSound.mp3");
    Sound holdSound = LoadSound("SoundEffects\\hold.wav");
    Sound releaseSound = LoadSound("SoundEffects\\release.wav");
    Sound settingsOpenSound = LoadSound("SoundEffects\\settingsOpen.wav");
    Sound settingsCloseSound = LoadSound("SoundEffects\\settingsClose.wav");
    Sound refreshGameSound = LoadSound("SoundEffects\\refreshGame.wav");
    Sound morningSound = LoadSound("SoundEffects\\SunSoundEffect.mp3");
    Sound nightSound = LoadSound("SoundEffects\\NightSoundEffect.wav");
    Sound errorSound = LoadSound("SoundEffects\\Error.mp3");
    Sound RIPSound = LoadSound("SoundEffects\\RIPSound.mp3");

    Music BackGroundMusic = AddMusic("Music\\Snowman.mp3");
    
    Texture2D MusicOff = LoadIcon("icon\\MusicOff.png",50,50);
    Texture2D MusicOn = LoadIcon("icon\\MusicOn.png",50,50);
    Texture2D MenuExitIcon = LoadIcon("icon\\ExitButton.png",130,130);
    Texture2D nightBG = LoadTexture("icon\\nightBG.jpg");
    Texture2D morningBG = LoadTexture("icon\\morningBG.jpg");
    Texture2D settingsIcon = LoadIcon("icon\\SettingIcon.png",60,60);
    Texture2D SoundIcon = LoadIcon("icon\\VolumeIcon.png",50,50);
    Texture2D previousIcon = LoadIcon("icon\\previousIcon.png",50,50);
    Texture2D refreshIcon = LoadIcon("icon\\refreshIcon.png",50,50);
    Texture2D hexagonnumberIcon = LoadIcon("icon\\hexagonnumberIcon.png",50,50);
    Texture2D falsehexagonnumberIcon = LoadIcon("icon\\falsehexagonnumberIcon.png",50,50);
    Texture2D MuteIcon = LoadIcon("icon\\mute.png",50,50);
    Texture2D SunIcon = LoadIcon("icon\\sun.png",50,50);
    Texture2D MoonIcon = LoadIcon("icon\\half-moon.png",50,50);
    Texture2D diamondIcon = LoadIcon("icon\\diamond.png",50,50);
    Texture2D swordIcon = LoadIcon("icon\\sword.png",50,50);
    Texture2D heartIcon = LoadIcon("icon\\heart.png",50,50);
    Texture2D lightningIcon = LoadIcon("icon\\flash.png",50,50);
    Texture2D skullIcon = LoadIcon("icon\\skull.png",50,50);
    Texture2D fireIcon = LoadIcon("icon\\fire.png",50,50);
    Texture2D levelMapIcon = LoadIcon("icon\\old-map.png",130,130);
    Texture2D gameOverIcon = LoadIcon("icon\\grave.png",250,250);
    Texture2D homeIcon = LoadIcon("icon\\home.png",125,125);
    Texture2D retryIcon = LoadIcon("icon\\retry.png",125,125);
    Texture2D LevelSelectionPage = LoadTexture("icon\\LevelSelectionPage2.png");
    Texture2D level1 = LoadIcon("icon\\level1.png",130,130);
    Texture2D level2 = LoadIcon("icon\\level2.png",130,130);
    Texture2D level3 = LoadIcon("icon\\level3.png",130,130);
    Texture2D level4 = LoadIcon("icon\\level4.png",130,130);
    Texture2D level5 = LoadIcon("icon\\level5.png",130,130);
    
    Texture2D ScoreListIcon = LoadIcon("icon\\ScoreListIcon.png",130,130);
    Texture2D ScoreList_1_st=LoadIcon("icon\\rank1.png",36,36);
    Texture2D ScoreList_2_nd=LoadIcon("icon\\rank2.png",36,36);
    Texture2D ScoreList_3_rd=LoadIcon("icon\\rank3.png",36,36);
    
    // 3. Tıklama alanlarını (Hitbox) belirliyoruz
    Rectangle settingsBtnBounds = { screenWidth - 80, 30, 60, 60 };
    Rectangle MusicOnOffBtnBounds = {screenWidth - 75, 100, 50, 50};
    Rectangle soundBtnBounds = { screenWidth - 75, 160, 50, 50 }; 
    Rectangle previousBtnBounds = { screenWidth - 75, 220, 50, 50 };  
    Rectangle refreshBtnBounds = { screenWidth - 75, 280, 50, 50 };
    Rectangle hexagonnumberBtnBounds = { screenWidth - 75, 340, 50, 50 };
    Rectangle WholeMenuBounds = {screenWidth-80, 100, 80, 300};
    Rectangle dayCylceBtnBounds = { screenWidth - 1670, 30, MoonIcon.width,MoonIcon.height };

    float MessageTimer = 10.0f;
    float MessageTimerD = 10.0f;

    float gameAreaHeight = screenHeight * 0.65f;
    float padding = 0.15f;

    float usableWidth = screenWidth * (1.0f - padding);
    float usableHeight = gameAreaHeight * (1.0f - padding);

    float hexRadiusX = usableWidth / (COLS * 2.5f);
    float hexRadiusY = usableHeight / (ROWS * 2.2f);
    float hexRadius = (hexRadiusX < hexRadiusY ? hexRadiusX : hexRadiusY)*1.2; 

    float hexSpacingX = hexRadius * 1.51f;
    float hexSpacingY = hexRadius * 1.795f;

    GridCell platform[ROWS][COLS];
    
    Color GridColor;
    Color ScoreColor=DARKBLUE;

    float gridWidth = (COLS - 1) * hexSpacingX;
    float gridHeight = (ROWS - 1) * hexSpacingY + hexSpacingY / 2.0f;

    float startX = (screenWidth - gridWidth) / 2.0f;
    float startY = (screenHeight * 0.40f) - (gridHeight / 2.0f);

    bool levelJustSelected = false;
    bool PageSwitch        = false;
    bool isGameOver        = false;
    bool isGameOverRetry   = false;
    bool MenuOpen          = false;
    bool isMusicPlay       = true;
    bool isHGNIconSelected = false;
    bool isPREIconSelected = false;
    bool isSNDIconSelected = false;
    bool isREFIconSelected = false;
    bool isMorning         = true;
    bool PrevDayState      = isMorning;

    InitGameGrid(platform, startX, startY, hexSpacingX, hexSpacingY, hexRadius);
    int selectedLevel = -1;

    GridCell waitSlots[3];

    HexStack activeHexagons[3];

    InitWaitArea(waitSlots, activeHexagons, screenWidth, screenHeight, hexRadius);

    int hoverX = -1;
    int hoverY = -1;    
    
    int lastHoveredX = -1;
    int lastHoveredY = -1;

    int selectedSlotIndex = -1;
    float thickness = 5.0f;  

    Color playColor  = ColorAlpha(DARKBLUE,0.7f);
    Color pauseColor = GRAY;
    
    Texture2D hexaIcon  = LoadIcon("icon\\3dhexagon.png", (int)(hexRadius * 2.0f), (int)(hexRadius * 1.8f));
    Texture2D PlayIcon  = LoadIcon("icon\\play.png",36,36);
    Texture2D PauseIcon = LoadIcon("icon\\pause.png",36,36);

    Vector2 PlayIconPos = {5,905};
    Vector2 PauseIconPos= {45,905};
    
    Rectangle PlayIconBounds = {
        PlayIconPos.x,
        PlayIconPos.y,
        (float)PlayIcon.width,
        (float)PlayIcon.height
    };
    Rectangle PauseIconBounds = {
        PauseIconPos.x,
        PauseIconPos.y,
        (float)PauseIcon.width,
        (float)PauseIcon.height
    };
    
    // Oyun dünyasını içine çizeceğimiz, ekran boyutunda sanal bir tuval oluşturuyoruz
    RenderTexture2D target = LoadRenderTexture(screenWidth, screenHeight);
    
    // Bulanıklık (Blur) shader dosyamızı ekran kartına (GPU) yüklüyoruz
    // İlk parametre 0'dır çünkü sadece fragment shader yüklüyoruz.
    FlyingHex flyingHexes[MAX_FLYING_HEX] = {0};
    Shader blurShader = LoadShader(0, "resources\\blur.fs.txt");



    GameState currentState=STATE_MAIN_MENU;


    currentState = STATE_NAME_INPUT; // Oyun artık isim girerek başlar
    char playerName[17] = "\0"; // Kullanıcının ismini tutacak dizi
    int letterCount = 0;
    PlayerScore highScores[MAX_TOTAL_SCORES]; // İlk 10'u tutacak liste



    while (!WindowShouldClose())
    {
        
        switch (currentState)
        {
            case STATE_NAME_INPUT:
                // 1. Ekran: İsim girme
                DrawNameInputScreen(&currentState, playerName, &letterCount);
                break;

            case STATE_MAIN_MENU:
            DrawMainMenu(&currentState,MenuExitIcon,levelMapIcon,ScoreListIcon, platform,activeHexagons,&PageSwitch, &score, &isGameOver,&BackGroundMusic);
            break;

            case STATE_LEVEL_SELECTION:
            BeginDrawing();
                ClearBackground(RAYWHITE);
                LevelSelection(platform,&PageSwitch,LevelSelectionPage,previousIcon,&currentState,&selectedLevel,&levelJustSelected,level1,level2,level3,level4,level5);
            EndDrawing();
            break;

           case STATE_HIGHSCORE:
            LoadHighScores(highScores, MAX_TOTAL_SCORES);
            DrawHighScoreScreen(&currentState, highScores, MAX_TOTAL_SCORES,previousIcon,ScoreList_1_st,ScoreList_2_nd,ScoreList_3_rd);
            break;
        
            case STATE_GAME:
                if(levelJustSelected){
        
                    ResetGame(platform, activeHexagons, &score, &isGameOver, &BackGroundMusic,&scoreBarValue, &targetScoreValue);

                    switch(selectedLevel){
                        case 1: LoadLevelFromFile(platform,"levels\\level1.txt"); break;
                        case 2: LoadLevelFromFile(platform,"levels\\level2.txt"); break;
                        case 3: LoadLevelFromFile(platform,"levels\\level3.txt"); break;
                        case 4: LoadLevelFromFile(platform,"levels\\level4.txt"); break;
                        case 5: LoadLevelFromFile(platform,"levels\\level5.txt"); break;
                    }
                
                        levelJustSelected = false;
                }
            if (!isGameOver&&MenuOpen == false) {
            UpdateHoveredCell(platform, hexRadius, &hoverX, &hoverY);
            HandleDragAndDrop(waitSlots, activeHexagons, platform, &selectedSlotIndex, thickness, hoverX, hoverY, &MessageTimer, holdSound, releaseSound,errorSound,flyingHexes,&score);
            HandleHoverSound(platform, hoverX, hoverY,  &lastHoveredX, &lastHoveredY, hoverSound);
            UpdateWaitSlotsCell(waitSlots);
            // SCORE BAR SMOOTH UPDATE
            float speed = 5.0f;
            scoreBarValue += (targetScoreValue - scoreBarValue) * speed * GetFrameTime();
            SetColorAccDayCycle(&playColor,&pauseColor,&ScoreColor,&isMusicPlay,PlayIconBounds,PauseIconBounds,isMorning,&GridColor);
            DayCycle(&isMorning,dayCylceBtnBounds,&MessageTimerD);
        
            // ---Game Over ve Skor Kaydı ---
            if(!isGameOver && isGridFull(platform)){
                
                // 1. Önce skoru güvenle kaydet (Oyun bitişi tetiklendiği AN sadece 1 kere çalışır)
                SaveScore(playerName, score);
                
                // 2. Oyunu bitir ve durumu değiştir
                isGameOver = true;
                currentState = STATE_GAME_OVER;
            }
        }
       // --- Müzik Güncellemeleri ---
        UpdateGameMusic(BackGroundMusic, MenuOpen, isMusicPlay);
        
        CheckMenuStatus(WholeMenuBounds,settingsBtnBounds,&MenuOpen,settingsOpenSound,settingsCloseSound,isGameOver);

        // Menü butonlarının tıklama kontrolleri
        HandleMenuButtonClicks(&MenuOpen, previousBtnBounds, &isPREIconSelected, soundBtnBounds, &isSNDIconSelected, refreshBtnBounds, &isREFIconSelected, hexagonnumberBtnBounds, &isHGNIconSelected,MusicOnOffBtnBounds,&isMusicPlay);
        ReturnMenu(previousBtnBounds,&currentState);
        SetSoundsVolume(isSNDIconSelected,RIPSound,mergeSound,hoverSound,holdSound,releaseSound,settingsCloseSound,settingsOpenSound,refreshGameSound,morningSound,nightSound,errorSound);
        SetMusicsVolume(isMusicPlay,BackGroundMusic);
        // --- ÇİZİM AŞAMASI ---
        BeginDrawing();
            BeginTextureMode(target);
            SetTheme(platform,isMorning,morningBG,nightBG);
           // DrawText(TextFormat("SCORE:%d",score),30,100,80,ScoreColor);
            Color barColor=GREEN;
            if(scoreBarValue>maxScoreBar*0.7f)
            barColor=ORANGE;
            if(scoreBarValue>=maxScoreBar)
            barColor=RED;
            DrawScoreBar(scoreBarValue,maxScoreBar,30,200,400,30,barColor);
            // TÜM OYUN ÇİZİMLERİN (Menü butonları HARİÇ her şey!)
            DrawTexture(PlayIcon, PlayIconBounds.x, PlayIconBounds.y, playColor);
            DrawTexture(PauseIcon, PauseIconBounds.x, PauseIconBounds.y, pauseColor);
            UpdateCellColors(platform, hoverX, hoverY, GridColor,isMorning);
            TimedMessage("The place already occupied!", RED, 35, screenWidth-500, screenHeight-50, 3.0f, &MessageTimer);
            DrawGameGrid(platform, hexaIcon, thickness, isMorning, &isHGNIconSelected,swordIcon,heartIcon,lightningIcon,fireIcon,diamondIcon,skullIcon);
            UpdateAndDrawFlyingHexes(flyingHexes, platform, hexaIcon, mergeSound, thickness,&score);
            targetScoreValue=(float)score;
            scoreBarValue += 2.0f; // küçük “pop” hissi
            DrawWaitArea(waitSlots, activeHexagons, hexaIcon, &selectedSlotIndex, thickness, &isHGNIconSelected,swordIcon,heartIcon,lightningIcon,fireIcon,diamondIcon,skullIcon);
            refreshGame(platform, activeHexagons, &isREFIconSelected, refreshGameSound);

            DrawDayCycle(isMorning,MoonIcon,SunIcon,dayCylceBtnBounds);
            PlayDayCycle(isMorning,PrevDayState,morningSound,nightSound);
            PrevDayState = isMorning;
            
            if (!MenuOpen) DrawCircleToSelect(waitSlots, activeHexagons, thickness);
            RefillWaitSlots(activeHexagons, hexRadius);
            EndTextureMode();

            // --- 2. AŞAMA: SANAL TUVALİ GERÇEK EKRANA BAS ---
            
            if (MenuOpen) {
                // EĞER MENÜ AÇIKSA: Blur (Bulanıklık) Shader'ını çalıştır!
                BeginShaderMode(blurShader);
                // Not: OpenGL'de RenderTexture Y ekseninde terstir, bu yüzden yüksekliğe eksi (-) koyarak ters çeviriyoruz.
                DrawTextureRec(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2){ 0, 0 }, WHITE);
                EndShaderMode();

                // Kusursuz "Buzlu Cam" hissi için blurun üzerine çok hafif kırık beyaz bir perde at
                DrawRectangle(0, 0, screenWidth, screenHeight, Fade(RAYWHITE, 0.3f));
            }
            else {
                // Menü kapalıysa oyunu normal (net) şekilde ekrana bas
                DrawTextureRec(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2){ 0, 0 }, WHITE);
            }

            // --- 3. AŞAMA: ARAYÜZ (UI) BUTONLARINI ÇİZ ---
            // Arayüz en son çizilir ki blur'dan etkilenmesin, ekranda cam gibi net kalsın.
            DrawMenuUI(MenuOpen,isMusicPlay,MusicOn,MusicOff, settingsIcon,MusicOnOffBtnBounds, settingsBtnBounds, previousIcon, previousBtnBounds, refreshIcon, refreshBtnBounds, SoundIcon, MuteIcon, soundBtnBounds, isSNDIconSelected, hexagonnumberIcon, falsehexagonnumberIcon, hexagonnumberBtnBounds, isHGNIconSelected);
            
            EndDrawing();
            break;
            case STATE_GAME_OVER:
            BeginDrawing();
                GameOverScreen(&currentState,flyingHexes,score, &isGameOverRetry, &isMusicPlay, isGameOver, blurShader, target, gameOverIcon, RIPSound, homeIcon, retryIcon);
            EndDrawing();
             if (isGameOverRetry) {
               
                StartGameAgainGO(&currentState, platform, activeHexagons, &isGameOverRetry, &isGameOver,&score,&BackGroundMusic,&scoreBarValue,&targetScoreValue);
               
           }
        }
        
    }
    //ICON
    UnloadTexture(PlayIcon);
    UnloadTexture(PauseIcon);
    UnloadTexture(settingsIcon);
    UnloadTexture(previousIcon);
    UnloadTexture(SoundIcon);
    UnloadTexture(hexagonnumberIcon);
    UnloadTexture(hexaIcon);
    UnloadTexture(refreshIcon);
    UnloadTexture(falsehexagonnumberIcon);
    UnloadTexture(SunIcon);
    UnloadTexture(MoonIcon);
    UnloadTexture(swordIcon);
    UnloadTexture(diamondIcon);
    UnloadTexture(fireIcon);
    UnloadTexture(skullIcon);
    UnloadTexture(lightningIcon);
    UnloadTexture(heartIcon);
    UnloadTexture(MenuExitIcon);
    UnloadTexture(levelMapIcon);
    UnloadTexture(MusicOff);
    UnloadTexture(MusicOn);
    UnloadTexture(morningBG);    
    UnloadTexture(nightBG);      
    UnloadTexture(gameOverIcon); 
    UnloadTexture(homeIcon); 
    UnloadTexture(retryIcon); 
    UnloadTexture(level1); 
    UnloadTexture(level2); 
    UnloadTexture(level3); 
    UnloadTexture(level4); 
    UnloadTexture(level5); 
    UnloadTexture(LevelSelectionPage);
    UnloadTexture(ScoreListIcon);
    UnloadTexture(ScoreList_1_st);
    UnloadTexture(ScoreList_2_nd);
    UnloadTexture(ScoreList_3_rd);
    
    //SOUND
    UnloadSound(hoverSound);
    UnloadSound(holdSound);
    UnloadSound(releaseSound);
    UnloadSound(settingsCloseSound);
    UnloadSound(settingsOpenSound);
    UnloadSound(refreshGameSound);
    UnloadSound(morningSound);
    UnloadSound(nightSound);
    UnloadSound(errorSound);
    UnloadSound(mergeSound);
    UnloadSound(RIPSound);

    //MUSIC
    UnloadMusicStream(BackGroundMusic);
    
    CloseAudioDevice();
    //BLUR
    UnloadShader(blurShader);
    UnloadRenderTexture(target);
    
    CloseWindow();
    return 0;
}

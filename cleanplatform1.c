#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"



int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;
    
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");
    InitAudioDevice();   
    SetTargetFPS(60);

    float BackGroundMusicVolume = 0.7f;
    float MenuMusicVolume       = 0.7f;

    Sound hoverSound = LoadSound("audio\\HoverSound.mp3");
    Sound holdSound = LoadSound("SoundEffects\\hold.wav");
    Sound releaseSound = LoadSound("SoundEffects\\release.wav");
    Sound settingsOpenSound = LoadSound("SoundEffects\\settingsOpen.wav");
    Sound settingsCloseSound = LoadSound("SoundEffects\\settingsClose.wav");
    Sound refreshGameSound = LoadSound("SoundEffects\\refreshGame.wav");
    Sound morningSound = LoadSound("SoundEffects\\SunSoundEffect.mp3");
    Sound nightSound = LoadSound("SoundEffects\\NightSoundEffect.wav");

    Music BackGroundMusic = AddMusic("audio\\Snowman.mp3");
    Music MenuMusic = AddMusic("audio\\Says.mp3");

    SetSoundVolume(morningSound,0.5f);
    SetSoundVolume(nightSound,0.3f);
    SetSoundVolume(settingsCloseSound,0.55f);
    SetSoundVolume(settingsOpenSound,0.55f);
    SetSoundVolume(releaseSound, 0.2f);
    SetSoundVolume(holdSound, 0.2f);
    SetSoundVolume(hoverSound, 0.1f);
    SetMusicVolume(BackGroundMusic, BackGroundMusicVolume);
    SetMusicVolume(MenuMusic,MenuMusicVolume);

    Texture2D settingsIcon = LoadIcon("icon\\SettingIcon.png",60,60);
    Texture2D SoundIcon = LoadIcon("icon\\VolumeIcon.png",50,50);
    Texture2D previousIcon = LoadIcon("icon\\previousIcon.png",50,50);
    Texture2D vibrationIcon = LoadIcon("icon\\vibrationIcon.png",50,50);
    Texture2D refreshIcon = LoadIcon("icon\\refreshIcon.png",50,50);
    Texture2D hexagonnumberIcon = LoadIcon("icon\\hexagonnumberIcon.png",50,50);
    Texture2D falsehexagonnumberIcon = LoadIcon("icon\\falsehexagonnumberIcon.png",50,50);
    Texture2D MuteIcon = LoadIcon("icon\\mute.png",50,50);
    Texture2D SunIcon = LoadIcon("icon\\sun.png",50,50);
    Texture2D MoonIcon = LoadIcon("icon\\half-moon.png",50,50);

    // 2. Menü durumunu tutacak değişken

    // 3. Tıklama alanlarını (Hitbox) belirliyoruz
    Rectangle settingsBtnBounds = { screenWidth - 80, 30, 60, 60 };
    Rectangle soundBtnBounds = { screenWidth - 75, 100, 50, 50 }; 
    Rectangle previousBtnBounds = { screenWidth - 75, 160, 50, 50 };  
    Rectangle vibrationBtnBounds = { screenWidth - 75, 220, 50, 50 };
    Rectangle refreshBtnBounds = { screenWidth - 75, 280, 50, 50 };
    Rectangle hexagonnumberBtnBounds = { screenWidth - 75, 340, 50, 50 };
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
    
    Color GridColor = (Color){235, 235, 235, 255};
    

    float gridWidth = (COLS - 1) * hexSpacingX;
    float gridHeight = (ROWS - 1) * hexSpacingY + hexSpacingY / 2.0f;

    float startX = (screenWidth - gridWidth) / 2.0f;
    float startY = (screenHeight * 0.40f) - (gridHeight / 2.0f);

    InitGameGrid(platform, startX, startY, hexSpacingX, hexSpacingY, hexRadius);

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

          
    bool isMorning         = true;
    bool PrevDayState      = isMorning;
    bool MusicPlay         = true;
    bool MenuOpen          = false;
    bool isHGNIconSelected = false;
    bool isPREIconSelected = false;
    bool isSNDIconSelected = false;
    bool isREFIconSelected = false;
    bool isVIBIconSelected = false;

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
    
    while (!WindowShouldClose())
    {

        UpdateHoveredCell(platform,hexRadius,&hoverX,&hoverY);

        // ---SÜRÜKLE VE BIRAK SİSTEMİ ---
        HandleDragAndDrop(waitSlots, activeHexagons, platform, &selectedSlotIndex, thickness, hoverX, hoverY, &MessageTimer,holdSound,releaseSound);
        UpdateMusicStream(BackGroundMusic);
        UpdateMusicStream(MenuMusic);
        if(MenuOpen){
            if(MusicPlay==true){
                ResumeMusicStream(MenuMusic);
            }
            else{
                PauseMusicStream(MenuMusic);
            }
            
            PauseMusicStream(BackGroundMusic);  
        }
        else{
            if(MusicPlay==true){
                ResumeMusicStream(BackGroundMusic);
            }
            else{
                PauseMusicStream(BackGroundMusic);
            }
            
            PauseMusicStream(MenuMusic);
        }
        
        
        PlayPause(&playColor,&pauseColor,&MusicPlay,PlayIconBounds,PauseIconBounds);

        //CheckSelectWaitSlots(waitSlots,activeHexagons,&selectedSlotIndex,thickness);

        // --- UI ETKİLEŞİM (TIKLAMA) KONTROLLERİ ---

        CheckMenuStatus(settingsBtnBounds,&MenuOpen,settingsOpenSound,settingsCloseSound);

        // 2. Eğer menü açıksa alt butonların tıklanmasını kontrol et
        {
        CheckIconClickUI(previousBtnBounds, &MenuOpen, &isPREIconSelected);
        CheckIconClickUI(soundBtnBounds, &MenuOpen, &isSNDIconSelected);
        CheckIconClickUI(refreshBtnBounds, &MenuOpen, &isREFIconSelected);
        CheckIconClickUI(vibrationBtnBounds, &MenuOpen, &isVIBIconSelected);
        CheckIconClickUI(hexagonnumberBtnBounds, &MenuOpen, &isHGNIconSelected);
        }

        DayCycle(&isMorning,dayCylceBtnBounds,&MessageTimerD);
        
        BeginDrawing();
            ClearBackground(LIGHTGRAY);

            DrawDayCycle(isMorning,MoonIcon,SunIcon,dayCylceBtnBounds);

            DrawTexture(PlayIcon,PlayIconBounds.x,PlayIconBounds.y,playColor);

            DrawTexture(PauseIcon,PauseIconBounds.x,PauseIconBounds.y,pauseColor);

            PlayDayCycle(isMorning,PrevDayState,morningSound,nightSound);

            PrevDayState = isMorning;

            //CheckGridClick(platform, hoverX, hoverY, &MessageTimer, activeHexagons,&selectedSlotIndex)

            UpdateCellColors(platform,hoverX,hoverY,GridColor);

            TimedMessage("The place  already occupied!",RED,25,50,50,3.0f,&MessageTimer);

            DrawGameGrid(platform, hexaIcon,thickness,&isHGNIconSelected);

            DrawWaitArea(waitSlots, activeHexagons,hexaIcon,&selectedSlotIndex,thickness,&isHGNIconSelected);

            refreshGame(platform,activeHexagons,&isREFIconSelected,refreshGameSound);
            
            VolumeOnOff(soundBtnBounds,&isSNDIconSelected,BackGroundMusic,&MenuMusicVolume);

            DrawCircleToSelect(waitSlots,activeHexagons,thickness);

            RefillWaitSlots(activeHexagons,hexRadius);

            HandleHoverSound(platform, hexRadius, &lastHoveredX, &lastHoveredY, hoverSound);

            DrawTexture(settingsIcon, settingsBtnBounds.x, settingsBtnBounds.y, WHITE);

            if(MenuOpen) {
            DrawTexture(previousIcon, previousBtnBounds.x, previousBtnBounds.y, WHITE);
            DrawTexture(vibrationIcon, vibrationBtnBounds.x, vibrationBtnBounds.y, WHITE);
            DrawTexture(refreshIcon,refreshBtnBounds.x,refreshBtnBounds.y,WHITE);
            if(isSNDIconSelected==false){
                DrawTexture(SoundIcon,soundBtnBounds.x,soundBtnBounds.y,WHITE);
            }
            else{
                DrawTexture(MuteIcon,soundBtnBounds.x,soundBtnBounds.y,WHITE);
            }
            if(isHGNIconSelected==false){
                DrawTexture(hexagonnumberIcon, hexagonnumberBtnBounds.x, hexagonnumberBtnBounds.y, WHITE);
            } 
            else{
                DrawTexture(falsehexagonnumberIcon, hexagonnumberBtnBounds.x, hexagonnumberBtnBounds.y, WHITE);
            }
        }
        EndDrawing();
    }
    UnloadTexture(PlayIcon);
    UnloadTexture(PauseIcon);
    UnloadSound(hoverSound);
    UnloadSound(holdSound);
    UnloadSound(releaseSound);
    UnloadSound(settingsCloseSound);
    UnloadSound(settingsOpenSound);
    UnloadSound(refreshGameSound);
    UnloadSound(nightSound);
    UnloadSound(morningSound);
    UnloadMusicStream(BackGroundMusic);
    UnloadMusicStream(MenuMusic);
    UnloadTexture(settingsIcon);
    UnloadTexture(previousIcon);
    UnloadTexture(SoundIcon);
    UnloadTexture(hexagonnumberIcon);
    UnloadTexture(vibrationIcon);
    UnloadTexture(refreshIcon);
    UnloadTexture(falsehexagonnumberIcon);
    UnloadTexture(SunIcon);
    UnloadTexture(MoonIcon);
    CloseAudioDevice();

    CloseWindow();
    return 0;
}

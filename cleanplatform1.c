#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>

int main(void)
{
    int screenWidth = 1700;
    int screenHeight = 950;
    
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Hexa Sort - Platform");
    InitAudioDevice();   
    SetTargetFPS(60);
    SetExitKey(0);

    GameAssets ast={0};
    LoadGameAssets(&ast);

    SetRandomSeed(time(NULL));
    int score = 0;
    Rectangle settingsBtnBounds = { screenWidth - 80, 30, 60, 60 };
    Rectangle MusicOnOffBtnBounds = {screenWidth - 75, 100, 50, 50};
    Rectangle soundBtnBounds = { screenWidth - 75, 160, 50, 50 }; 
    Rectangle previousBtnBounds = { screenWidth - 75, 220, 50, 50 };  
    Rectangle refreshBtnBounds = { screenWidth - 75, 280, 50, 50 };
    Rectangle hexagonnumberBtnBounds = { screenWidth - 75, 340, 50, 50 };
    Rectangle WholeMenuBounds = {screenWidth-80, 100, 80, 300};
    Rectangle dayCylceBtnBounds = { screenWidth - 1670, 30, ast.MoonIcon.width,ast.MoonIcon.height };


    float MessageTimer = 10.0f;
    float MessageTimerD = 10.0f;

    float gameAreaHeight = screenHeight * 0.65f;
    float padding = 0.15f;

    float scoreBarValue = 0.0f;
    float targetScoreValue = 0.0f;
    float maxScoreBar = 100.0f;

    float speed = 5.0f;

    float usableWidth = screenWidth * (1.0f - padding);
    float usableHeight = gameAreaHeight * (1.0f - padding);

    float hexRadiusX = usableWidth / (COLS * 2.5f);
    float hexRadiusY = usableHeight / (ROWS * 2.2f);
    float hexRadius = (hexRadiusX < hexRadiusY ? hexRadiusX : hexRadiusY)*1.2; 

    float hexSpacingX = hexRadius * 1.51f;
    float hexSpacingY = hexRadius * 1.795f;

    GridCell platform[ROWS][COLS];
    

    float gridWidth = (COLS - 1) * hexSpacingX;
    float gridHeight = (ROWS - 1) * hexSpacingY + hexSpacingY / 2.0f;

    float startX = (screenWidth - gridWidth) / 2.0f;
    float startY = (screenHeight * 0.40f) - (gridHeight / 2.0f);


    InitGameGrid(&ast,platform, startX, startY, hexSpacingX, hexSpacingY,hexRadius);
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

    Vector2 PlayIconPos = {5,905};
    Vector2 PauseIconPos= {45,905};
    Rectangle PlayIconBounds = {PlayIconPos.x,PlayIconPos.y,(float)ast.PlayIcon.width,(float)ast.PlayIcon.height};
    Rectangle PauseIconBounds = {PauseIconPos.x,PauseIconPos.y,(float)ast.PauseIcon.width,(float)ast.PauseIcon.height};

    FlyingHex flyingHexes[MAX_FLYING_HEX] = {0};
   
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
                DrawMainMenu(&ast,&currentState,platform,activeHexagons,&score);
                break;

            case STATE_LEVEL_SELECTION:
                BeginDrawing();
                    ClearBackground(RAYWHITE);
                    LevelSelection(&ast,platform,&currentState,&selectedLevel);
                EndDrawing();
                break;

            case STATE_HIGHSCORE:
                LoadHighScores(highScores, MAX_TOTAL_SCORES);
                DrawHighScoreScreen(&ast,&currentState, highScores, MAX_TOTAL_SCORES);
                break;
        
            case STATE_GAME:
                if(ast.flags.levelJustSelected){
        
                    ResetGame(&ast,platform, activeHexagons, &score,&scoreBarValue,&targetScoreValue);

                    switch(selectedLevel){
                        case 1: LoadLevelFromFile(platform,"levels\\level1.txt"); break;
                        case 2: LoadLevelFromFile(platform,"levels\\level2.txt"); break;
                        case 3: LoadLevelFromFile(platform,"levels\\level3.txt"); break;
                        case 4: LoadLevelFromFile(platform,"levels\\level4.txt"); break;
                        case 5: LoadLevelFromFile(platform,"levels\\level5.txt"); break;
                    }
                
                        ast.flags.levelJustSelected = false;
                }
                if (!ast.flags.isGameOver&&!ast.flags.isMenuOpen) {
                UpdateHoveredCell(platform, hexRadius, &hoverX, &hoverY);
                HandleDragAndDrop(&ast,waitSlots, activeHexagons, platform, &selectedSlotIndex, thickness, hoverX, hoverY, &MessageTimer,flyingHexes,&score);
                HandleHoverSound(&ast,platform, hoverX, hoverY,  &lastHoveredX, &lastHoveredY);
                UpdateWaitSlotsCell(waitSlots);
                SetColorAccDayCycle(&ast,PlayIconBounds,PauseIconBounds);
                DayCycle(&ast,dayCylceBtnBounds,&MessageTimerD);
        
                    // ---Game Over ve Skor Kaydı ---
                    if(!ast.flags.isGameOver && isGridFull(platform)){

                        // 1. Önce skoru güvenle kaydet (Oyun bitişi tetiklendiği AN sadece 1 kere çalışır)
                        SaveScore(playerName, score);

                        // 2. Oyunu bitir ve durumu değiştir
                        ast.flags.isGameOver = true;
                        currentState = STATE_GAME_OVER;
                    }
                }
                // --- Müzik Güncellemeleri ---
                UpdateGameMusic(&ast);

                CheckMenuStatus(&ast,WholeMenuBounds,settingsBtnBounds);

                // Menü butonlarının tıklama kontrolleri
                HandleMenuButtonClicks(&ast, previousBtnBounds, soundBtnBounds, refreshBtnBounds, hexagonnumberBtnBounds,MusicOnOffBtnBounds);
                ReturnMenu(&ast,previousBtnBounds,&currentState);
                SetSoundsVolume(&ast);
                SetMusicsVolume(&ast);
                // --- ÇİZİM AŞAMASI ---
                BeginDrawing();
                IncreaseScoreBar(&ast,&scoreBarValue,maxScoreBar,speed,score);
                    BeginTextureMode(ast.target);
                    //BAR ISLEMLERI
                    SetTheme(&ast,platform);
                    DrawScoreBar(&ast,scoreBarValue,maxScoreBar,30,200,400,30);
                    DrawText(TextFormat("%d/%d",(int)scoreBarValue,(int)maxScoreBar),200,205,30,BLACK);
                    // TÜM OYUN ÇİZİMLERİN (Menü butonları HARİÇ her şey!)
                    DrawTexture(ast.PlayIcon, PlayIconBounds.x, PlayIconBounds.y, ast._Colors.playColor);
                    DrawTexture(ast.PauseIcon, PauseIconBounds.x, PauseIconBounds.y, ast._Colors.pauseColor);
                    UpdateCellColors(&ast,platform, hoverX, hoverY);
                    TimedMessage(&ast,"The place already occupied!", 35, screenWidth-500, screenHeight-50, 3.0f, &MessageTimer);
                    DrawGameGrid(&ast,platform, thickness);
                    UpdateAndDrawFlyingHexes(&ast,flyingHexes, platform,thickness,&score);
                    DrawWaitArea(&ast,waitSlots, activeHexagons, &selectedSlotIndex, thickness);
                    refreshGame(&ast,platform,activeHexagons,&score);

                    DrawDayCycle(&ast,dayCylceBtnBounds);
                    PlayDayCycle(&ast);
                    ast.flags.prevDayState = ast.flags.isMorning;

                    if (ast.flags.isMenuOpen) DrawCircleToSelect(waitSlots, activeHexagons, thickness);
                    RefillWaitSlots(activeHexagons, hexRadius);
                    EndTextureMode();
                    // --- 2. AŞAMA: SANAL TUVALİ GERÇEK EKRANA BAS ---
                    if (ast.flags.isMenuOpen) {
                        // EĞER MENÜ AÇIKSA: Blur (Bulanıklık) Shader'ını çalıştır!
                        BeginShaderMode(ast.blurShader);
                        // Not: OpenGL'de RenderTexture Y ekseninde terstir, bu yüzden yüksekliğe eksi (-) koyarak ters çeviriyoruz.
                        DrawTextureRec(ast.target.texture, (Rectangle){ 0, 0, (float)ast.target.texture.width, (float)-ast.target.texture.height }, (Vector2){ 0, 0 }, WHITE);
                        EndShaderMode();
                    
                        // Kusursuz "Buzlu Cam" hissi için blurun üzerine çok hafif kırık beyaz bir perde at
                        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(RAYWHITE, 0.3f));
                    }
                    else {
                        // Menü kapalıysa oyunu normal (net) şekilde ekrana bas
                        DrawTextureRec(ast.target.texture, (Rectangle){ 0, 0, (float)ast.target.texture.width, (float)-ast.target.texture.height }, (Vector2){ 0, 0 }, WHITE);
                    }
                    // --- 3. AŞAMA: ARAYÜZ (UI) BUTONLARINI ÇİZ ---
                    // Arayüz en son çizilir ki blur'dan etkilenmesin, ekranda cam gibi net kalsın.
                    DrawMenuUI(&ast,MusicOnOffBtnBounds,settingsBtnBounds,previousBtnBounds,refreshBtnBounds,soundBtnBounds,hexagonnumberBtnBounds);

                    EndDrawing();
                    break;
            case STATE_GAME_OVER:
                BeginDrawing();
                    GameOverScreen(&ast,&currentState,flyingHexes,score);
                EndDrawing();
                if (ast.flags.isGameOverRetry) {
                   StartGameAgainGO(&ast,&currentState, platform, activeHexagons,&score,&scoreBarValue,&targetScoreValue); 
                }
        }
    } 
    CloseAudioDevice();
    UnloadGameAssets(&ast);
    CloseWindow();
    return 0;
}

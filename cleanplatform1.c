#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>

int main(void)
{
    GameAssets ast={0};
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1700, 950, "Hexa Sort - Platform");
    InitAudioDevice();   
    SetTargetFPS(60);
    SetExitKey(0);
    
    LoadGameAssets(&ast);
    
    

    SetRandomSeed(time(NULL));
    
    Rectangle settingsBtnBounds = { ast._integers.screenWidth - 80, 30, 60, 60 };
    Rectangle MusicOnOffBtnBounds = {ast._integers.screenWidth - 75, 100, 50, 50};
    Rectangle soundBtnBounds = { ast._integers.screenWidth - 75, 160, 50, 50 }; 
    Rectangle previousBtnBounds = { ast._integers.screenWidth - 75, 220, 50, 50 };  
    Rectangle refreshBtnBounds = { ast._integers.screenWidth - 75, 280, 50, 50 };
    Rectangle hexagonnumberBtnBounds = { ast._integers.screenWidth - 75, 340, 50, 50 };
    Rectangle WholeMenuBounds = {ast._integers.screenWidth-80, 100, 80, 300};
    Rectangle dayCylceBtnBounds = { ast._integers.screenWidth - 1670, 30, ast.MoonIcon.width,ast.MoonIcon.height };
    
    GridCell platform[ROWS][COLS];
    InitGameGrid(&ast,platform);

    GridCell waitSlots[3];

    HexStack activeHexagons[3];

    InitWaitArea(&ast,waitSlots, activeHexagons);


    Vector2 PlayIconPos = {5,905};
    Vector2 PauseIconPos= {45,905};
    Rectangle PlayIconBounds = {PlayIconPos.x,PlayIconPos.y,(float)ast.PlayIcon.width,(float)ast.PlayIcon.height};
    Rectangle PauseIconBounds = {PauseIconPos.x,PauseIconPos.y,(float)ast.PauseIcon.width,(float)ast.PauseIcon.height};

    FlyingHex flyingHexes[MAX_FLYING_HEX] = {0};
   
    GameState currentState=STATE_MAIN_MENU;
    int letterCount = 0;
    currentState = STATE_NAME_INPUT; // Oyun artık isim girerek başlar
    char playerName[17] = "\0"; // Kullanıcının ismini tutacak dizi
    PlayerScore highScores[MAX_TOTAL_SCORES]; // İlk 10'u tutacak liste

    while (!WindowShouldClose())
    {
        
        switch (currentState)
        {
            case STATE_NAME_INPUT:
                // 1. Ekran: İsim girme
                DrawNameInputScreen(&currentState, playerName,&letterCount);
                break;

            case STATE_MAIN_MENU:
                DrawMainMenu(&ast,&currentState,platform,activeHexagons);
                break;

            case STATE_LEVEL_SELECTION:
                BeginDrawing();
                    ClearBackground(RAYWHITE);
                    LevelSelection(&ast,platform,&currentState);
                EndDrawing();
                break;

            case STATE_HIGHSCORE:
                LoadHighScores(highScores, MAX_TOTAL_SCORES);
                DrawHighScoreScreen(&ast,&currentState, highScores, MAX_TOTAL_SCORES);
                break;
        
            case STATE_GAME:
                if(ast.flags.levelJustSelected){
        
                    ResetGame(&ast,platform, activeHexagons);

                    switch(ast._integers.selectedLevel){
                        case 1: LoadLevelFromFile(platform,"levels\\level1.txt"); break;
                        case 2: LoadLevelFromFile(platform,"levels\\level2.txt"); break;
                        case 3: LoadLevelFromFile(platform,"levels\\level3.txt"); break;
                        case 4: LoadLevelFromFile(platform,"levels\\level4.txt"); break;
                        case 5: LoadLevelFromFile(platform,"levels\\level5.txt"); break;
                    }
                
                        ast.flags.levelJustSelected = false;
                }
                if (!ast.flags.isGameOver&&!ast.flags.isMenuOpen) {
                UpdateHoveredCell(&ast,platform);
                HandleDragAndDrop(&ast,waitSlots, activeHexagons, platform,flyingHexes);
                HandleHoverSound(&ast,platform);
                UpdateWaitSlotsCell(waitSlots);
                SetColorAccDayCycle(&ast,PlayIconBounds,PauseIconBounds);
                DayCycle(&ast,dayCylceBtnBounds);
        
                    // ---Game Over ve Skor Kaydı ---
                    if(!ast.flags.isGameOver && isGridFull(platform)){

                        // 1. Önce skoru güvenle kaydet (Oyun bitişi tetiklendiği AN sadece 1 kere çalışır)
                        SaveScore(&ast,playerName);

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
                IncreaseScoreBar(&ast);
                    BeginTextureMode(ast.target);
                    //BAR ISLEMLERI
                    SetTheme(&ast,platform);
                    DrawScoreBar(&ast, ast._floats.scoreBarValue, ast._floats.maxScoreBar, 30, 200, 400, 30);
                    DrawText(TextFormat("%d/%d",(int)ast._floats.scoreBarValue,(int)ast._floats.maxScoreBar),200,205,30,BLACK);
                    // TÜM OYUN ÇİZİMLERİN (Menü butonları HARİÇ her şey!)
                    DrawTexture(ast.PlayIcon, PlayIconBounds.x, PlayIconBounds.y, ast._Colors.playColor);
                    DrawTexture(ast.PauseIcon, PauseIconBounds.x, PauseIconBounds.y, ast._Colors.pauseColor);
                    UpdateCellColors(&ast,platform);
                    TimedMessage(&ast, ast._integers.screenWidth - 500, ast._integers.screenHeight - 50, 35, 3.0f, "The place already occupied!");
                    DrawGameGrid(&ast,platform);
                    UpdateAndDrawFlyingHexes(&ast,flyingHexes, platform);
                    DrawWaitArea(&ast,waitSlots, activeHexagons);
                    refreshGame(&ast,platform,activeHexagons);

                    DrawDayCycle(&ast,dayCylceBtnBounds);
                    PlayDayCycle(&ast);
                    ast.flags.prevDayState = ast.flags.isMorning;

                    if (ast.flags.isMenuOpen) DrawCircleToSelect(&ast,waitSlots,activeHexagons);
                    RefillWaitSlots(&ast, activeHexagons);
                    EndTextureMode();
                    // --- 2. AŞAMA: SANAL TUVALİ GERÇEK EKRANA BAS ---
                    if (ast.flags.isMenuOpen) {
                        // EĞER MENÜ AÇIKSA: Blur (Bulanıklık) Shader'ını çalıştır!
                        BeginShaderMode(ast.blurShader);
                        // Not: OpenGL'de RenderTexture Y ekseninde terstir, bu yüzden yüksekliğe eksi (-) koyarak ters çeviriyoruz.
                        DrawTextureRec(ast.target.texture, (Rectangle){ 0, 0, (float)ast.target.texture.width, (float)-ast.target.texture.height }, (Vector2){ 0, 0 }, WHITE);
                        EndShaderMode();
                    
                        // Kusursuz "Buzlu Cam" hissi için blurun üzerine çok hafif kırık beyaz bir perde at
                         DrawRectangle(0, 0, 1700, 950, Fade(RAYWHITE, 0.3f));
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
                    GameOverScreen(&ast,&currentState,flyingHexes);
                EndDrawing();
                if (ast.flags.isGameOverRetry) {
                   StartGameAgainGO(&ast,&currentState, platform, activeHexagons); 
                }
        }
    } 
    CloseAudioDevice();
    UnloadGameAssets(&ast);
    CloseWindow();
    return 0;
}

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
    SetTargetFPS(144);
    SetExitKey(0);
    LoadGameAssets(&ast);
    SetRandomSeed(time(NULL));
    InitGameGrid(&ast);
    InitWaitArea(&ast);
    ast.world.currentState = STATE_NAME_INPUT; // Oyun artık isim girerek başlar

    while (!WindowShouldClose())
    {
        
        switch (ast.world.currentState)
        {
            case STATE_NAME_INPUT:
                // 1. Ekran: İsim girme
                DrawNameInputScreen(&ast,&ast.world.currentState);
                break;

            case STATE_MAIN_MENU:
                DrawMainMenu(&ast,&ast.world.currentState);
                break;

            case STATE_LEVEL_SELECTION:
                BeginDrawing();
                    ClearBackground(RAYWHITE);
                    LevelSelection(&ast,&ast.world.currentState);
                EndDrawing();
                break;

            case STATE_HIGHSCORE:
                LoadHighScores(ast.world.highScores, MAX_TOTAL_SCORES);
                DrawHighScoreScreen(&ast,&ast.world.currentState, MAX_TOTAL_SCORES);
                break;
        
            case STATE_GAME:
                
                if(!ast.flags.isMenuOpen&&!ast.flags.isGameOver){
                    ast._floats.TotalPlayTime+=GetFrameTime();
                }
                if(ast.flags.levelJustSelected){
                    ResetGame(&ast); // 1. Skorları ve eldeki taşları sıfırla
                    ReLoadGame(&ast);      // 2. Haritayı (Grid'i) baştan diz
                    ast.flags.levelJustSelected = false;
                }
                if (!ast.flags.isGameOver&&!ast.flags.isMenuOpen) {
                UpdateHoveredCell(&ast);
                HandleDragAndDrop(&ast);
                HandleHoverSound(&ast);
                UpdateWaitSlotsCell(&ast);
                SetColorAccDayCycle(&ast);
                DayCycle(&ast);
        
                    // ---Game Over ve Skor Kaydı ---
                    if(!ast.flags.isGameOver && isGridFull(&ast)){

                        // 1. Önce skoru güvenle kaydet (Oyun bitişi tetiklendiği AN sadece 1 kere çalışır)
                        SaveScore(&ast);

                        // 2. Oyunu bitir ve durumu değiştir
                        ast.flags.isGameOver = true;
                        ast.world.currentState = STATE_GAME_OVER;
                    }
                }
                // --- Müzik Güncellemeleri ---
                UpdateGameMusic(&ast);

                CheckMenuStatus(&ast);

                // Menü butonlarının tıklama kontrolleri
                HandleMenuButtonClicks(&ast);
                ReturnMenu(&ast,&ast.world.currentState);
                SetSoundsVolume(&ast);
                SetMusicsVolume(&ast);
                // --- ÇİZİM AŞAMASI ---
                BeginDrawing();
                IncreaseScoreBar(&ast);
                    BeginTextureMode(ast.target);
                    //BAR ISLEMLERI
                    SetTheme(&ast);
                    DrawScoreBar(&ast, ast._floats.scoreBarValue, ast._floats.maxScoreBar, 30, 200, 400, 30);
                    DrawText(TextFormat("%d/%d",(int)ast._floats.scoreBarValue,(int)ast._floats.maxScoreBar),200,205,30,BLACK);
                    // TÜM OYUN ÇİZİMLERİN (Menü butonları HARİÇ her şey!)
                    DrawTexture(ast.PlayIcon, ast._rectangles.PlayIconBounds.x, ast._rectangles.PlayIconBounds.y, ast._Colors.playColor);
                    DrawTexture(ast.PauseIcon,ast._rectangles. PauseIconBounds.x, ast._rectangles.PauseIconBounds.y, ast._Colors.pauseColor);
                    UpdateCellColors(&ast);
                    TimedMessage(&ast, ast._integers.screenWidth - 500, ast._integers.screenHeight - 50, 35, 3.0f, "The place already occupied!");
                    DrawGameGrid(&ast);
                    UpdateAndDrawFlyingHexes(&ast);
                    DrawWaitArea(&ast);
                    refreshGame(&ast);

                    DrawDayCycle(&ast);
                    PlayDayCycle(&ast);
                    ast.flags.prevDayState = ast.flags.isMorning;

                    if (ast.flags.isMenuOpen) DrawCircleToSelect(&ast);
                    RefillWaitSlots(&ast);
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
                    DrawMenuUI(&ast);

                    EndDrawing();
                    break;
            case STATE_GAME_OVER:
                BeginDrawing();
                    GameOverScreen(&ast,&ast.world.currentState);
                EndDrawing();
                if (ast.flags.isGameOverRetry) {
                   StartGameAgainGO(&ast,&ast.world.currentState); 
                }
        }
    } 
    CloseAudioDevice();
    UnloadGameAssets(&ast);
    CloseWindow();
    return 0;
}

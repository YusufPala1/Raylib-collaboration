#include <stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>
#include <math.h>

int main(void)
{
    // ---  SİSTEM BAŞLATMA ---
    GameAssets ast = {0};
    
    // PENCEREYİ RESIZABLE (Boyutlandırılabilir) OLARAK AÇIYORUZ
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE | FLAG_WINDOW_ALWAYS_RUN);
    InitWindow(1700, 950, "Hexa Sort - Platform");

   // --- EKRANA ANINDA "LOADING" BAS (ÇİFT ÇİZİM HİLESİ) ---
    for(int i = 0; i < 2; i++) {
        BeginDrawing();
            ClearBackground(DARKBLUE);
            DrawText("LOADING ASSETS...", 650, 450, 40, RAYWHITE);
            DrawText("Please wait...", 730, 500, 20, LIGHTGRAY);
        EndDrawing();
    }
    // ---------------------------------------------------

    InitAudioDevice();   
    SetTargetFPS(144);
    SetExitKey(0);
    SetRandomSeed(time(NULL));
    
    // ---  OYUN DÜNYASINI YÜKLEME ---
    LoadGameAssets(&ast);
    InitGameGrid(&ast);
    InitWaitArea(&ast);
     
    // ---  ANA OYUN DÖNGÜSÜ ---
    while (!WindowShouldClose())
    {
        // =====================================================================
        // KRİTİK EKSİK BURASIYDI: EKRAN BOYUTU DEĞİŞTİKÇE RENDERREC'İ GÜNCELLE
        // =====================================================================
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        
        // Ekrana sığacak maksimum ölçek oranını (Scale) bul
        float scale = fminf(sw / ast._floats.virtualScreenWidth, sh / ast._floats.virtualScreenHeight);
        
        // renderRec'in genişlik ve yüksekliğini bu ölçeğe göre büyüt/küçült
        ast._rectangles.renderRec.width = ast._floats.virtualScreenWidth * scale;
        ast._rectangles.renderRec.height = ast._floats.virtualScreenHeight * scale;
        
        // Oyun alanını tam ortaya hizalamak için X ve Y boşluklarını (Siyah kenarlar) hesapla
        ast._rectangles.renderRec.x = (sw - ast._rectangles.renderRec.width) / 2.0f;
        ast._rectangles.renderRec.y = (sh - ast._rectangles.renderRec.height) / 2.0f;
        // --- STATE YÖNETİMİ ---
        switch (ast.world.currentState)
        {
            case STATE_START_SCREEN:
                DrawStartScreen(&ast);
                break;
            case STATE_NAME_INPUT:
                DrawNameInputScreen(&ast);
                break;
            case STATE_MAIN_MENU:
                DrawMainMenu(&ast);
                break;
            case STATE_LEVEL_SELECTION:
                LevelSelection(&ast);
                break;
            case STATE_HIGHSCORE:
                LoadHighScores(ast.world.highScores);
                DrawHighScoreScreen(&ast);
                break;
            case STATE_GAME:
                UpdateGameState(&ast);
                DrawGameState(&ast);
                break;
            case STATE_GAME_OVER:
                GameOverScreen(&ast);
                
                if (ast.flags.isGameOverRetry) {
                    StartGameAgainGO(&ast);     
                }
                break;
            case STATE_GAME_WIN:
                GameWinScreen(&ast);
                break;
        }
    } 
    // --- 4. TEMİZLİK ---
    CloseAudioDevice();
    UnloadGameAssets(&ast);
    CloseWindow();
    return 0;
}

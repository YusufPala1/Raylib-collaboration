#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>

int main(void)
{
    // ---  SİSTEM BAŞLATMA --
    GameAssets ast = {0};
    SetConfigFlags(FLAG_MSAA_4X_HINT);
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
                BeginDrawing();
                ClearBackground(RAYWHITE);
                LevelSelection(&ast);
                EndDrawing();
                break;

            case STATE_HIGHSCORE:
                LoadHighScores(ast.world.highScores);
                DrawHighScoreScreen(&ast);
                break;
        
            case STATE_GAME:
                //Dev kod yığını iki tertemiz satıra dönüştü!
                UpdateGameState(&ast);
                DrawGameState(&ast);
                break;

            case STATE_GAME_OVER:
                BeginDrawing();
                GameOverScreen(&ast);
                EndDrawing();
                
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

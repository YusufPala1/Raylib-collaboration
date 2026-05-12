#include <stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>
#include <math.h>

int main(void)
{
    // ---  SİSTEM BAŞLATMA --
    GameAssets ast = {0};
    
    // PENCEREYİ RESIZABLE (Boyutlandırılabilir) OLARAK AÇIYORUZ
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1700, 950, "Hexa Sort - Platform");

   // --- EKRANA ANINDA "LOADING" BAS (ÇİFT ÇİZİM HİLESİ) ---
   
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

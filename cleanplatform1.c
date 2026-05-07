#include<stdio.h>
#include "raylib.h"
#include "ourLibrary.h"
#include <time.h>

int main(void)
{
    // ---  SİSTEM BAŞLATMA ---
    GameAssets ast = {0};
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1700, 950, "Hexa Sort - Platform");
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
                LoadHighScores(ast.world.highScores, MAX_TOTAL_SCORES);
                DrawHighScoreScreen(&ast,MAX_TOTAL_SCORES);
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
        }
    } 
    // --- 4. TEMİZLİK ---
    CloseAudioDevice();
    UnloadGameAssets(&ast);
    CloseWindow();
    return 0;
}

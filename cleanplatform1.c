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
    ast.world.currentState = STATE_NAME_INPUT; 

    // ---  ANA OYUN DÖNGÜSÜ ---
    while (!WindowShouldClose())
    {
        switch (ast.world.currentState)
        {
            case STATE_NAME_INPUT:
                DrawNameInputScreen(&ast, &ast.world.currentState);
                break;

            case STATE_MAIN_MENU:
                DrawMainMenu(&ast, &ast.world.currentState);
                break;

            case STATE_LEVEL_SELECTION:
                BeginDrawing();
                ClearBackground(RAYWHITE);
                LevelSelection(&ast, &ast.world.currentState);
                EndDrawing();
                break;

            case STATE_HIGHSCORE:
                LoadHighScores(ast.world.highScores, MAX_TOTAL_SCORES);
                DrawHighScoreScreen(&ast, &ast.world.currentState, MAX_TOTAL_SCORES);
                break;
        
            case STATE_GAME:
                //Dev kod yığını iki tertemiz satıra dönüştü!
                UpdateGameState(&ast);
                DrawGameState(&ast);
                break;

            case STATE_GAME_OVER:
                BeginDrawing();
                GameOverScreen(&ast, &ast.world.currentState);
                EndDrawing();
                
                if (ast.flags.isGameOverRetry) {
                    StartGameAgainGO(&ast, &ast.world.currentState); 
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

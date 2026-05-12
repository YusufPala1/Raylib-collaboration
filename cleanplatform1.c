#include <stdio.h>
#include "raylib.h"
#include "ourLibrary.h"

int main(void)
{

// --- SİSTEM MOTORUNU BAŞLAT ---

    InitializeGameSystem();

// --- OYUN VARLIKLARINI OLUŞTUR ---
    GameAssets ast = {0};
    
// ---  OYUN DÜNYASINI YÜKLEME ---
    LoadGameAssets(&ast);
    InitGameGrid(&ast);
    InitWaitArea(&ast);
     
// ---  ANA OYUN DÖNGÜSÜ ---
    while (!WindowShouldClose())
    {
    //KAMERA VE EKRAN ESNEME MOTORU
        UpdateRenderRectangle(&ast);
        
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
    // --- TEMİZLİK ---
    UnloadGameAssets(&ast);
    CloseWindow();
    return 0;
}

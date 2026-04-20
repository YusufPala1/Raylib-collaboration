#include "ourLibrary.h"
void TimedMessage(const char *Message,Color MessageColor,int FontSize,int PosX,int PosY,float Time,float *MessageTimer){
    
    if(*MessageTimer<=Time){
        *MessageTimer+=GetFrameTime();
        DrawText(Message,PosX,PosY,FontSize,MessageColor);
    }

}
void InitGameGrid(GridCell platform[ROWS][COLS], float startX, float startY, float hexSpacingX, float hexSpacingY, float hexRadius){

// GRID oluşturma
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {

            float xOffset = x * hexSpacingX;

            if (y % 2 != 0) {
                xOffset += hexSpacingX / 2.0f;
            }

            float yOffset = y * hexSpacingY;

            platform[y][x].position = (Vector2){ startX + xOffset, startY + yOffset };
            platform[y][x].radius = hexRadius;
            platform[y][x].color = (Color){235, 235, 235, 255};
            platform[y][x].isSelected=false;
           
        }
    }
}
void InitWaitArea(GridCell waitSlots[], HexStack activeHexagons[], float screenWidth, float screenHeight, float hexRadius){
     
    // WAIT SLOTS
     float waitSlotGap = hexRadius * 3.0f;
    float totalWidth = 2 * waitSlotGap;

    float waitSlotStartX = (screenWidth - totalWidth) / 2.0f;
    float waitSlotY = screenHeight * 0.82f;

    for (int i = 0; i < 3; i++) {
        waitSlots[i].position = (Vector2){
            waitSlotStartX + (i * waitSlotGap),
            waitSlotY
        };
        waitSlots[i].radius = hexRadius * 1.1f;
        waitSlots[i].color = DARKGRAY;
    }

    Color waitColors[3] = { RED, BLUE, ORANGE };

    for (int i = 0; i < 3; i++) {
        activeHexagons[i].isActive = true;
        activeHexagons[i].color = waitColors[i];
        activeHexagons[i].offset = (Vector2){ 0, -hexRadius * 0.2f };
    }
}
void DrawGameGrid(GridCell platform[ROWS][COLS]){
    // GRID  (2.5D)
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            Vector2 p = platform[y][x].position;
            // shadow (tek yönlü)
            DrawPoly((Vector2){p.x + 6, p.y + 10}, 6, platform[y][x].radius, 90, (Color){120,120,120,120});
            // depth (alt katman)
            DrawPoly((Vector2){p.x, p.y + 5}, 6, platform[y][x].radius, 90, (Color){200,200,200,255});
            // main
            DrawPoly(p, 6, platform[y][x].radius, 90, platform[y][x].color);
            // outline
            DrawPolyLinesEx(
                p,
                6,
                platform[y][x].radius,
                90,
                1.0f,
                (Color){100,100,100,120}
            );
            
        }
    }
}
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[]){
    
    // WAIT AREA 
        for (int i = 0; i < 3; i++) {

            Vector2 p = waitSlots[i].position;

            // shadow
            DrawPoly((Vector2){p.x+6, p.y+10}, 6, waitSlots[i].radius, 90, (Color){0,0,0,120});

            // depth
            DrawPoly((Vector2){p.x, p.y+5}, 6, waitSlots[i].radius, 90, (Color){60,60,60,255});

            // main
            DrawPoly(p, 6, waitSlots[i].radius, 90, waitSlots[i].color);

            DrawPolyLinesEx(p, 6, waitSlots[i].radius, 90, 2.0f, BLACK);

            if (activeHexagons[i].isActive) {

                Vector2 baseHexPos = {
                    p.x + activeHexagons[i].offset.x,
                    p.y + activeHexagons[i].offset.y
                };

                int stackSize = 3;

                for (int s = 0; s < stackSize; s++) {

                    Vector2 currentLayerPos = { baseHexPos.x, baseHexPos.y - (s * 6.0f) };

                    Color darkColor = {
                        activeHexagons[i].color.r / 2,
                        activeHexagons[i].color.g / 2,
                        activeHexagons[i].color.b / 2,
                        255
                    };

                    // shadow
                    DrawPoly((Vector2){currentLayerPos.x+4, currentLayerPos.y+6}, 6, waitSlots[i].radius - 2.0f, 90, darkColor);

                    // main
                    DrawPoly(currentLayerPos, 6, waitSlots[i].radius - 2.0f, 90, activeHexagons[i].color);

                    DrawPolyLinesEx(
                        currentLayerPos,
                        6,
                        waitSlots[i].radius - 2.0f,
                        90,
                        1.2f,
                        RAYWHITE
                    );
                }
            }
        }
}
void UpdateCellColors(GridCell platform[ROWS][COLS], int hoverX, int hoverY, Color defaultColor) {
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (platform[i][j].isSelected) {
                // 1. ÖNCELİK: Seçiliyse her zaman altın rengi (hover olsa bile değişmez)
                platform[i][j].color = Fade(GOLD, 0.6f);
            } 
            else if (hoverX == i && hoverY == j) {
                // 2. ÖNCELİK: Seçili DEĞİLSE ve üzerine gelindiyse beyaz
                platform[i][j].color = ColorBrightness(WHITE, 0.8f);
            } 
            else {
                // 3. ÖNCELİK: Hiçbiri değilse varsayılan
                platform[i][j].color = defaultColor;
            }
        }
    }
}
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY) {
    *outHoverX = -1;
    *outHoverY = -1;
    
    Vector2 mousePos = GetMousePosition();

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // İstersen burada CheckCollisionPointPoly kullanabilirsin
            if (CheckCollisionPointCircle(mousePos, platform[i][j].position, radius)) {
                *outHoverX = i;
                *outHoverY = j;
            }
        }
    }
}
void CheckGridClick(GridCell platform[ROWS][COLS], int outHoverX, int outHoverY, float *MessageTimer)
{
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        if (outHoverX != -1 && outHoverY != -1)
        {
            // DURUM 1: Hücre zaten seçili mi?
            if (platform[outHoverX][outHoverY].isSelected == true)
            {
                // Zaten seçili, uyarıyı tetikle
                *MessageTimer = 0.0f;
            }
            // DURUM 2: Hücre seçili değil, şimdi seç
            else 
            {
                platform[outHoverX][outHoverY].isSelected = true;
                // İstersen burada yerleştirme sesini (ClickSound) çalabilirsin
            }
    
            
        }
    }
    if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON))
    {
        if (outHoverX != -1 && outHoverY != -1)
        {
            platform[outHoverX][outHoverY].isSelected = false;
            
            
        }
    }
}
void HandleHoverSound(GridCell platform[ROWS][COLS], float radius, int *lastX, int *lastY, Sound hoverSound)
{
    Vector2 mouse = GetMousePosition();

    int currentX = -1;
    int currentY = -1;

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {

            if (CheckCollisionPointCircle(mouse, platform[y][x].position, radius)) {
                currentX = y;
                currentY = x;
            }
        }
    }

    // yeni hücreye girince ses çal
    if (currentX != -1 && currentY != -1)
    {
        if (currentX != *lastX || currentY != *lastY)
        {
            PlaySound(hoverSound);

            *lastX = currentX;
            *lastY = currentY;
        }
    }
    else
    {
        *lastX = -1;
        *lastY = -1;
    }
}
void PlayPause(Color *playColor,Color *pauseColor,bool IsMusicPlay,Rectangle PlayIconBounds,Rectangle PauseIconBounds,Music music){
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)!=0){
            if(CheckCollisionPointRec(GetMousePosition(),PlayIconBounds)){
                IsMusicPlay = true;
                ResumeMusicStream(music);
                *playColor = RED;
                *pauseColor = GRAY;
            }
            else if(CheckCollisionPointRec(GetMousePosition(),PauseIconBounds)){
                IsMusicPlay = false;
                PauseMusicStream(music);
                *playColor = GRAY;
                *pauseColor = RED;
            }
        }

}
Texture2D LoadIcon(const char* FileName, int width, int height){
    Image image= LoadImage(FileName);
    ImageResize(&image,width,height);
    Texture2D texture = LoadTextureFromImage(image);
    UnloadImage(image);
    return texture;
}
Music AddMusic(const char* FileName){
    Music music = LoadMusicStream(FileName);
    PlayMusicStream(music);
    
    return music;
}


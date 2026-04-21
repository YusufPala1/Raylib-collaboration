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
    float waitSlotGap = hexRadius * 4.5f;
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
    for (int i = 0; i < 3; i++) {
        activeHexagons[i].isSelected = false; 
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
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[],int *selectedSlotIndex,float thickness) {
    for (int i = 0; i < 3; i++) {
        Vector2 p = waitSlots[i].position;
        
        // Yuvayı (Slot) çiz (Siyah hat yerine yumuşak gri)
        DrawPoly(p, 6, waitSlots[i].radius, 90, (Color){80, 80, 80, 255});

        if (activeHexagons[i].isActive) {
            waitSlots[i].stackSize = 10;      
            
            // Altıgenleri biraz daha büyük çizmek için radius çarpanı ekledik (1.1f)
            float currentRadius = waitSlots[i].radius * 1.1f; 

            for (int s = 0; s < waitSlots->stackSize; s++) {
                Vector2 currentPos = { p.x, p.y - (s * thickness) };

                //- SİYAH ÇİZGİLERİ KALDIRAN RENKLER ---
                // Yan yüzey için siyah yerine ana rengin koyusu:
                Color sideColor = ColorBrightness(activeHexagons[i].color, -0.4f); 
                
                // 1. Yan yüzeyi çiz (Sert çizgi yok, sadece dolgu!)
                DrawPoly((Vector2){currentPos.x, currentPos.y + 2}, 6, currentRadius, 90, sideColor);

                // 2. Üst yüzeyi çiz
                DrawPoly(currentPos, 6, currentRadius, 90, activeHexagons[i].color);

                // 3. SADECE EN ÜST KATMANA İNCE BİR HAT (Siyah değil, beyazımsı)
                if (s == waitSlots->stackSize - 1) {
                    DrawPolyLinesEx(currentPos, 6, currentRadius, 90, 1.0f, Fade(RAYWHITE, 0.4f));
                }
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
void CheckSelectWaitSlots(GridCell waitSlots[], HexStack activeHexagons[], int* selectedSlotIndex, float thickness)
{
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        for (int i = 0; i < 3; i++)
        {
            // ÇİZİM İLE AYNI FORMÜLÜ KULLANIYORUZ:
            // Yığının en üstündeki altıgenin Y koordinatı = Y - ( (Toplam - 1) * thickness )
            float topStackY = waitSlots[i].position.y - ((waitSlots[i].stackSize - 1) * thickness);
            Vector2 hitboxCenter = { waitSlots[i].position.x, topStackY };

            if (CheckCollisionPointCircle(GetMousePosition(), hitboxCenter, waitSlots[i].radius * 1.5f))
            {
                // Seçim mantığı aynı
                for (int k = 0; k < 3; k++) activeHexagons[k].isSelected = false;
                *selectedSlotIndex = i;
                activeHexagons[i].isSelected = true;
            }
        }
    }
}
void DrawCircleToSelect(GridCell waitSlots[], HexStack activeHexagons[], float thickness)
{
    for (int i = 0; i < 3; i++)
    {
        if (activeHexagons[i].isSelected)
        {
            float topStackY = waitSlots[i].position.y - ((waitSlots[i].stackSize - 1) * thickness);
            Vector2 hitboxCenter = { waitSlots[i].position.x, topStackY };

            float dotRadius = waitSlots[i].radius * 0.25f;
            DrawCircleV(hitboxCenter, dotRadius, BLACK);
        }
    }
}
void MenuIconLines(Rectangle MenuIconBounds,bool *IsMenuOpen,Color color){
    if(*IsMenuOpen==true){
        DrawRectangleLines(MenuIconBounds.x,MenuIconBounds.y,MenuIconBounds.width,MenuIconBounds.height,color);
    }
}
void WindowLines(Rectangle WINDOWBORDERS,float roundness,int segments,Color color,bool *IsMenuOpen){
    if(*IsMenuOpen==true){
        DrawRectangleRoundedLines(WINDOWBORDERS,roundness,segments,color);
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

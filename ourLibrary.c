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
            float yOffset = y * hexSpacingY;

             if (x % 2 != 0) {
                yOffset += hexSpacingY / 2.0f;
            }
            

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
    for (int i = 0; i < 3; i++) {
        activeHexagons[i].isSelected = false; 
    }
}
void DrawGameGrid(GridCell platform[ROWS][COLS], Texture2D hexIcon) {
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            Vector2 p = platform[y][x].position;
            
            // İkonu tam merkeze hizalamak için ofset hesaplaması
            int iconX = (int)(p.x - (hexIcon.width / 2.0f));
            int iconY = (int)(p.y - (hexIcon.height / 2.0f));

            // Artık sivri DrawPoly YOK! Yumuşak dokumuzu kendi rengiyle çiziyoruz
            DrawTexture(hexIcon, iconX, iconY, platform[y][x].color);
        }
    }
}
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[],Texture2D hexIcon,int *selectedSlotIndex,float thickness){
    for (int i = 0; i < 3; i++) {
        Vector2 p = waitSlots[i].position;

        // 1. DÜZELTME: İkonun merkeze oturması için iconX ve iconY hesaplaması eklendi
        int iconX = (int)(p.x - (hexIcon.width / 2.0f));
        int iconY = (int)(p.y - (hexIcon.height / 2.0f));

        // 2. DÜZELTME: platform[y][x] yerine waitSlots[i].color kullanıldı
        // Alttaki boş bekleme yuvasını çiziyoruz
        DrawTexture(hexIcon, iconX, iconY, waitSlots[i].color);

        if (activeHexagons[i].isActive) {
            waitSlots[i].stackSize = 10;      
            

            for (int s = 0; s < waitSlots->stackSize; s++) {
                Vector2 currentPos = { p.x, p.y - (s * thickness) };
                
                // Her katmanın X ve Y koordinatını kendi yüksekliğine göre hesaplıyoruz
                int currentIconX = (int)(currentPos.x - (hexIcon.width / 2.0f));
                int currentIconY = (int)(currentPos.y - (hexIcon.height / 2.0f));

                // Yan yüzey için siyah yerine ana rengin koyusu:
                Color layerColor = activeHexagons[i].color; 
                
                if (s < waitSlots[i].stackSize - 1) {
                    layerColor = ColorBrightness(activeHexagons[i].color, -0.4f); 
                }

                // 3. DÜZELTME: Sivri DrawPoly yerine, yumuşak PNG ikonumuzu (DrawTexture) çizdiriyoruz!
                DrawTexture(hexIcon, currentIconX, currentIconY, layerColor);
                
                // İsteğe bağlı: Senin eklediğin o üst katman parlama efektini çizgilerle değil, yine iconla üstüne çok hafif beyazlık atarak yapabiliriz
                if (s == waitSlots[i].stackSize - 1) {
                   DrawTexture(hexIcon, currentIconX, currentIconY, Fade(RAYWHITE, 0.2f));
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
                platform[i][j].color = ColorBrightness(GOLD, 0.6f);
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
void CheckSelectWaitSlots(GridCell waitSlots[], HexStack activeHexagons[], int* selectedSlotIndex, float thickness) 
{
    int i = 0;
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        for (; i < 3; i++)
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
        if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)!=0){
        for(int i = 0;i<3;i++){
            float topStackY = waitSlots[i].position.y - (( activeHexagons[i].stackSize - 1) * thickness);
            Vector2 hitboxCenter = { waitSlots[i].position.x, topStackY };
            if(CheckCollisionPointCircle(GetMousePosition(),hitboxCenter,waitSlots[i].radius*1.5f)){
                *selectedSlotIndex=-1;
                activeHexagons[i].isSelected=false;
            }
        }
    }
    }
    if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)!=0){
        for(;i<3;i++){
            float topStackY = waitSlots[i].position.y - ((waitSlots[i].stackSize - 1) * thickness);
            Vector2 hitboxCenter = { waitSlots[i].position.x, topStackY };
            if(CheckCollisionPointCircle(GetMousePosition(),hitboxCenter,waitSlots[i].radius*1.5f)){
                *selectedSlotIndex=-1;
                activeHexagons[i].isSelected=false;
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

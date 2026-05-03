#include "ourLibrary.h"
#include<math.h>
#include <string.h> // İsim kopyalamak için gerekli
#include <stdio.h>


void DrawMainMenu(GameState *currentState,Texture2D MenuExitIcon,Texture2D levelMapIcon,Texture2D ScoreListIcon,GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* PageSwitch,int *score,bool *isGameOver,Music* BackGroundMusic){
    int MenuScreenWidth=GetScreenWidth();
    int MenuScreenHeight=GetScreenHeight();
    Vector2 Mouse = GetMousePosition();
    const char* title = "HEXA SORT";
    int titleFont = 135;
    Color titleColor = RED;
    Rectangle MenuExitIconBounds = {MenuScreenWidth-700,MenuScreenHeight-575,130,130};
    Rectangle ScoreListBounds = {MenuScreenWidth-900,MenuScreenHeight-575,130,130};
    Rectangle MenuLevelIconBounds = {MenuScreenWidth-1100,MenuScreenHeight-575,130,130};
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText(title,MenuScreenWidth-1225,MenuScreenHeight-750,titleFont,titleColor);
        DrawTexture(MenuExitIcon,MenuExitIconBounds.x,MenuExitIconBounds.y,WHITE);
        DrawTexture(levelMapIcon,MenuLevelIconBounds.x,MenuLevelIconBounds.y,WHITE);
        DrawTexture(ScoreListIcon,ScoreListBounds.x,ScoreListBounds.y,WHITE);
    EndDrawing();
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(Mouse,MenuExitIconBounds)){
            CloseWindow();
        }
        else if(CheckCollisionPointRec(Mouse,MenuLevelIconBounds)){
            *currentState = STATE_LEVEL_SELECTION;
            *PageSwitch = true;
        }
        else if(CheckCollisionPointRec(Mouse, ScoreListBounds)){
        *currentState = STATE_HIGHSCORE;
        }
    }
}
void TimedMessage(const char *Message,Color MessageColor,int FontSize,int PosX,int PosY,float Time,float *MessageTimer){  
    if(*MessageTimer<Time){
        DrawText(Message,PosX,PosY,FontSize,MessageColor);
        *MessageTimer += GetFrameTime();
    }

}
void InitGameGrid(GridCell platform[ROWS][COLS],bool* isMorning, float startX, float startY, float hexSpacingX, float hexSpacingY, float hexRadius){

// GRID oluşturma
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            platform[y][x].isAvailable = true;
            float xOffset = x * hexSpacingX;
            float yOffset = y * hexSpacingY;

             if (x % 2 != 0) {
                yOffset += hexSpacingY / 2.0f;
            }
            

            platform[y][x].position = (Vector2){ startX + xOffset, startY + yOffset };
            platform[y][x].radius = hexRadius;
            for (int i = 0; i < 10; i++){
                platform[y][x].color[i] = (Color){235, 235, 235, 255};
            } 
            platform[y][x].isSelected=false;
            // --- KRİTİK EKSİKLERİ BURAYA EKLİYORUZ ---
            platform[y][x].isActive = false;   // 1. Başlangıçta tüm petekler BOŞ olmalı!
            platform[y][x].stackSize = 0;      // 2. Başlangıçta hiçbir petekte katman (yığın) olmamalı!
           
            
           
        }
    }
}
void InitWaitArea(GridCell waitSlots[], HexStack activeHexagons[], float screenWidth, float screenHeight, float hexRadius) {
    
    // WAIT SLOTS (Sabit kalıyor)
    float waitSlotGap = hexRadius * 3.0f;
    float totalWidth = 2 * waitSlotGap;
    float waitSlotStartX = (screenWidth - totalWidth) / 2.0f;
    float waitSlotY = screenHeight * 0.82f;

    for (int i = 0; i < 3; i++) {
        waitSlots[i].position = (Vector2){ waitSlotStartX + (i * waitSlotGap), waitSlotY };
        waitSlots[i].radius = hexRadius * 1.1f;
        waitSlots[i].color[0] = DARKGRAY; // Dizi yapısına uygun hale getirildi
        waitSlots[i].basePosition = waitSlots[i].position;
    }   

    // HEXAGONS (Dizisel yapıya uygun güncelleme)
    for (int i = 0; i < 3; i++) {
        activeHexagons[i].isActive = true;
        activeHexagons[i].offset = (Vector2){ 0, -hexRadius * 0.2f };
        activeHexagons[i].stackSize = GetBalancedStackSize();
        activeHexagons[i].isSelected = false;

        // DİZİSEL RENK ATAMASI
        if (activeHexagons[i].stackSize >= 5) {
            int split = GetRandomValue(1, activeHexagons[i].stackSize - 1);
            Color c1 = GetRandomColor();
            Color c2 = GetRandomColor();
            while (ColorIsEqual(c1, c2)) c2 = GetRandomColor();

            for (int j = 0; j < activeHexagons[i].stackSize; j++) {
                activeHexagons[i].color[j] = (j < split) ? c1 : c2;
            }
        } else {
            Color c = GetRandomColor();
            for (int j = 0; j < activeHexagons[i].stackSize; j++) {
                activeHexagons[i].color[j] = c;
            }
        }
    }
}
int GetBalancedStackSize() {
    int r = GetRandomValue(0, 99);

    if (r < 40) return 3;      // %40
    else if (r < 70) return 4; // %30
    else if (r < 85) return 5; // %15
    else if (r < 93) return 6; // %8
    else if (r < 98) return 7; // %5
    else return 8;             // %2
}
void RefillWaitSlots(HexStack activeHexagons[], float hexRadius) {
    int counter = 0;
    for (int k = 0; k < 3; k++) {
        if (!activeHexagons[k].isActive) counter++;
    }

    if (counter == 3) {
        for (int i = 0; i < 3; i++){
            activeHexagons[i].isActive = true;
            activeHexagons[i].offset = (Vector2){ 0, -hexRadius * 0.2f };
            activeHexagons[i].stackSize = GetBalancedStackSize();
            activeHexagons[i].isSelected = false;

            
            if (activeHexagons[i].stackSize > 10) activeHexagons[i].stackSize = 10;

            if (activeHexagons[i].stackSize >= 5) {
                // Bölünme noktasını [1, stackSize-1] aralığında tut ki her iki renk de görünsün
                int split = GetRandomValue(1, activeHexagons[i].stackSize - 1);
                
                Color c1 = GetRandomColor();
                Color c2 = GetRandomColor();
                while (ColorIsEqual(c1, c2)) c2 = GetRandomColor();

                // DÖNGÜ DÜZELTMESİ: j < stackSize (<= değil!)
                for (int j = 0; j < activeHexagons[i].stackSize; j++) {
                    activeHexagons[i].color[j] = (j < split) ? c1 : c2;
                }
            } else {
                // StackSize 5'ten küçükse tek renk ata
                Color c = GetRandomColor();
                for (int j = 0; j < activeHexagons[i].stackSize; j++) {
                    activeHexagons[i].color[j] = c;
                }
            }
        }
    }
}
void DrawGameGrid(GridCell platform[ROWS][COLS], Texture2D hexIcon, float thickness,bool isMorning, bool* isHGNIconSelected, Texture2D swordIcon,Texture2D heartIcon,Texture2D lightningIcon,Texture2D fireIcon,Texture2D diamondIcon,Texture2D skullIcon,Texture2D hexLock) {
    for (int y = 0; y < ROWS; y++) {
        for (int pass = 0; pass < 2; pass++) {
            for (int x = pass; x < COLS; x += 2) {
                if (!platform[y][x].isAvailable) continue;
                Vector2 p = platform[y][x].position;
                int iconX = (int)(p.x - (hexIcon.width / 2.0f));
                int iconY = (int)(p.y - (hexIcon.height / 2.0f));

                // 1. ZEMİNİ ÇİZME
                // Düzeltme: Artık dizi olduğu için, boş peteğin zemin rengini [0] indisinden alıyoruz
                Color baseColor = platform[y][x].color[0];
                if(isMorning){
                    DrawTexture(hexIcon, iconX, iconY,  ColorAlpha(baseColor,0.85f));
                    
                }
                else{
                    DrawTexture(hexIcon, iconX, iconY, ColorAlpha(baseColor,0.83f));
                }
                if(platform[y][x].isLocked){
                    int lockX = platform[y][x].position.x - (hexLock.width/2);
                    int lockY = platform[y][x].position.y - (hexLock.height/2);

                    DrawTexture(hexLock,lockX,lockY,WHITE);

                    int remaining = platform[y][x].lockCounter;
                    if(remaining<0)remaining=0;

                    const char* text = TextFormat("%d",remaining);
                    int textWidth = MeasureText(text,25);

                    DrawText(text,(int)(platform[y][x].position.x - (textWidth / 2.0f)),lockY+hexLock.height+5,25,MAROON);
                    platform[y][x].isActive = true;
                }

                // 2. YIĞINI (STACK) ÇİZME
                if (platform[y][x].isActive) {
                    int currentStackSize = platform[y][x].stackSize;

                    for (int s = 0; s < currentStackSize; s++) {
                        Vector2 currentPos = { p.x, p.y - (s * thickness) };
                        int currentIconX = (int)(currentPos.x - (hexIcon.width / 2.0f));
                        int currentIconY = (int)(currentPos.y - (hexIcon.height / 2.0f));

                        // Düzeltme: Doğru katmanın rengini alıyoruz
                        Color layerColor = platform[y][x].color[s];

                        if (s < currentStackSize - 1) {
                            // Düzeltme: Gölgelendirme artık o anki katman rengine uygulanıyor
                            layerColor = ColorBrightness(layerColor, -0.4f); 
                        }

                        DrawTexture(hexIcon, currentIconX, currentIconY, layerColor);

                        // En üst katmana parlama

                        if (s == currentStackSize - 1) {
                            DrawTexture(hexIcon, currentIconX, currentIconY, Fade(RAYWHITE, 0.2f));

                            if(*isHGNIconSelected == false) {
                            DrawText(TextFormat("%d", currentStackSize),
                            currentIconX + hexIcon.width/2 - 5,
                            currentIconY + hexIcon.height/2 - 10,
                            23.6f, BLACK);
                            }
                            else{
                                if(ColorIsEqual(platform[y][x].color[s],RED)){
                                    DrawTexture(heartIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + hexIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(platform[y][x].color[s],ColorBrightness(DARKGRAY,0.3f))){
                                    DrawTexture(skullIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + hexIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(platform[y][x].color[s],BLUE)){
                                    DrawTexture(diamondIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + hexIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(platform[y][x].color[s],YELLOW)){
                                    DrawTexture(fireIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + hexIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(platform[y][x].color[s],MAGENTA)){
                                    DrawTexture(lightningIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + hexIcon.height/2 - 25, WHITE);
                                }
                                else if(ColorIsEqual(platform[y][x].color[s],GREEN)){
                                    DrawTexture(swordIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                            currentIconY + hexIcon.height/2 - 25, WHITE);
                                }
                            }
                        }
                        
                        // İkon/Sayı çizimi
                        
                    }
                }
            }
        }
    }
}
void DrawWaitArea(GridCell waitSlots[], HexStack activeHexagons[], Texture2D hexIcon, int *selectedSlotIndex, float thickness,bool* isHGNIconSelected, Texture2D swordIcon,Texture2D heartIcon,Texture2D lightningIcon,Texture2D fireIcon,Texture2D diamodIcon,Texture2D skullIcon) {        
    for (int i = 0; i < 3; i++) {
        Vector2 slotPos = waitSlots[i].position;
        // YUVAYI ÇİZ (Her zaman sabit yerinde çizilir)
        int iconX = (int)(slotPos.x - (hexIcon.width / 2.0f));
        int iconY = (int)(slotPos.y - (hexIcon.height / 2.0f));
        DrawTexture(hexIcon, iconX, iconY, waitSlots[i].color[0]);

        // EĞER ÜZERİNDE BİR YIĞIN VARSA ONU ÇİZ
        if (activeHexagons[i].isActive) {
            
            // --- SÜREKLE BIRAK MANTIĞI BURADA ---
            // Varsayılan pozisyon yuvanın pozisyonudur.
            Vector2 p = slotPos; 
            
            // Eğer bu yığın şu an fareyle SÜRÜKLENİYORSA, pozisyonu farenin konumu yap!
            if (activeHexagons[i].isSelected) {
                p = GetMousePosition();
                // Fare imlecinin yığının en altına değil, ortasına gelmesi için ufak bir düzeltme:
                p.y += (activeHexagons[i].stackSize * thickness) / 2.0f; 
            }

            // Yığını çizme döngüsü (Senin eski kodunla tamamen aynı)
            for (int s = 0; s < activeHexagons[i].stackSize; s++) {
                float yOffset = s * 2.5f;   
                Vector2 currentPos = { p.x,  -yOffset + p.y - (s * thickness) };
                
                int currentIconX = (int)(currentPos.x - (hexIcon.width / 2.0f));
                int currentIconY = (int)(currentPos.y - (hexIcon.height / 2.0f));

                Color layerColor = activeHexagons[i].color[s]; 
                
                if (s < activeHexagons[i].stackSize - 1) {
                    layerColor = ColorBrightness(layerColor, -0.1f); 
                }

                DrawTexture(hexIcon, currentIconX, currentIconY, layerColor);
                
                if (s == activeHexagons[i].stackSize - 1) {
                   DrawTexture(hexIcon, currentIconX, currentIconY, Fade(RAYWHITE, 0.2f));
                   if(*isHGNIconSelected==false)
                {
                    DrawText(TextFormat("%d", activeHexagons[i].stackSize),
                    currentIconX + hexIcon.width/2 - 5,
                    currentIconY + hexIcon.height/2 - 10,
                    23.6f,
                    BLACK
                    );
                }
                else{
                    if(ColorIsEqual(activeHexagons[i].color[s],RED)){
                        DrawTexture(heartIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + hexIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(activeHexagons[i].color[s],ColorBrightness(DARKGRAY,0.3f))){
                        DrawTexture(skullIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + hexIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(activeHexagons[i].color[s],BLUE)){
                        DrawTexture(diamodIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + hexIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(activeHexagons[i].color[s],YELLOW)){
                        DrawTexture(fireIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + hexIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(activeHexagons[i].color[s],MAGENTA)){
                        DrawTexture(lightningIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + hexIcon.height/2 - 25, WHITE);
                    }
                    else if(ColorIsEqual(activeHexagons[i].color[s],GREEN)){
                        DrawTexture(swordIcon, currentIconX + hexIcon.width/2 - 25, // İkon ortalama ayarı
                                currentIconY + hexIcon.height/2 - 25, WHITE);
                    }
                }
                }
                
            }
        }
    }
}
void UpdateCellColors(GridCell platform[ROWS][COLS], int hoverX, int hoverY, Color defaultColor, bool isMorning) {
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            
            // 1. DURUM: Petek doluysa (yığın varsa), rengine dokunma
            if (platform[y][x].isActive) {
                continue; 
            }

            // 2. DURUM: Petek boşsa, zemin rengini güncelle
            // Boş peteklerde stackSize 0 olduğu için döngüye gerek yok, 
            // sadece 0. indeksi (zemin) güncellememiz yeterli.
            if (x == hoverX && y == hoverY) {
                // Fare üzerindeyse
                platform[y][x].color[0] = isMorning ? LIGHTGRAY : ColorBrightness(DARKBLUE, 0.35f);
            } else {
                // Fare üzerinde değilse varsayılan renk
                platform[y][x].color[0] = defaultColor;
            }
        }
    }
}
void UpdateHoveredCell(GridCell platform[ROWS][COLS], float radius, int *outHoverX, int *outHoverY) {
    *outHoverX = -1;
    *outHoverY = -1;
    
    Vector2 mousePos = GetMousePosition();

    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            // İstersen burada CheckCollisionPointPoly kullanabilirsin
            if (!platform[y][x].isAvailable) continue;
            if (CheckCollisionPointCircle(mousePos, platform[y][x].position, radius)) {
                *outHoverX = x;
                *outHoverY = y;
            }
        }
    }
}
void CheckGridClick(GridCell platform[ROWS][COLS], int outHoverX, int outHoverY, float *MessageTimer, HexStack activeHexagons[], int *selectedSlotIndex) {
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (outHoverX != -1 && outHoverY != -1) {
            if (!platform[outHoverY][outHoverX].isAvailable) {
                return;
            }
            // DURUM 1: Tıklanan grid peteği zaten dolu mu?
            if (platform[outHoverY][outHoverX].isActive == true) {
                // Zaten dolu, uyarı mesajını tetikle
                *MessageTimer = 0.0f; 
            }
            
            // DURUM 2: Petek boş. Peki bekleme alanından bir yığın seçilmiş mi?
            else if (*selectedSlotIndex != -1) { 
                int idx = *selectedSlotIndex;

                // 1. Bekleme alanındaki veriyi Grid'e kopyala
                platform[outHoverY][outHoverX].isActive = true;
                for (int s = 0; s < activeHexagons[idx].stackSize; s++){
                    platform[outHoverY][outHoverX].color[s] = activeHexagons[idx].color[s];
                }
                // Eğer bekleme alanında stackSize ataması yaptıysan onu al, yoksa varsayılan katman sayısını (örn: 5) ver
                platform[outHoverY][outHoverX].stackSize = activeHexagons[idx].stackSize;

                // 2. Bekleme alanındaki o yığını (stack) tamamen boşalt
                activeHexagons[idx].isActive = false; 
                activeHexagons[idx].isSelected = false;
                
                // 3. Seçim değişkenini sıfırla (Artık elimizde altıgen yok)
                *selectedSlotIndex = -1;
            }
        }
    }
}
void HandleHoverSound(GridCell platform[ROWS][COLS],int hoverX,int hoverY, int *lastX, int *lastY, Sound hoverSound)
{
    if (hoverX != -1 && hoverY != -1)
    {
        if ((hoverX != *lastX || hoverY != *lastY) &&
            platform[hoverY][hoverX].isActive != true)
        {
            PlaySound(hoverSound);

            *lastX = hoverX;
            *lastY = hoverY;
        }
    }
    else
    {
        *lastX = -1;
        *lastY = -1;
    }
}
void SetColorAccDayCycle(Color *playColor,Color *pauseColor,Color *ScoreColor,bool* isMusicPlay,Rectangle PlayIconBounds,Rectangle PauseIconBounds,bool isMorning,Color* GridColor){
    Color NightClicked = ColorBrightness(GOLD,0.25f);
    Color MorningClicked = ColorBrightness(DARKGREEN,0.2f);
    Color Unclicked = GRAY;
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
        if(CheckCollisionPointRec(GetMousePosition(),PlayIconBounds)){
            *isMusicPlay = true;
        }
        else if(CheckCollisionPointRec(GetMousePosition(),PauseIconBounds)){
            *isMusicPlay = false;
        }
    }
    if(isMorning&&*isMusicPlay){
        *playColor = MorningClicked;
        *pauseColor = Unclicked;
    }
    else if(isMorning&&!*isMusicPlay){
        *playColor = Unclicked;
        *pauseColor = MorningClicked;
    }
    else if(!isMorning&&*isMusicPlay){
        *playColor = NightClicked;
        *pauseColor = GRAY;
    }
    else if(!isMorning&&!*isMusicPlay){
        *playColor = GRAY;
        *pauseColor = NightClicked;
    }
    if(!isMorning){
        *ScoreColor = NightClicked;
        *GridColor = (Color){140, 200, 255, 120};
    }
    else{
        *ScoreColor = DARKBLUE;
        *GridColor = (Color){235, 235, 235, 255};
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
Color GetRandomColor(){
    
    static int lastColor = -1;
    int newColor;

    do {
        newColor = GetRandomValue(0,5);
    } while(newColor == lastColor);

    lastColor = newColor;

    Color colors[]={RED,BLUE,GREEN,YELLOW,ColorBrightness(DARKGRAY,0.3f),MAGENTA};
    return colors[newColor];
}
void CheckSelectWaitSlots(GridCell waitSlots[], HexStack activeHexagons[], int* selectedSlotIndex, float thickness) 
{
    
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
    {
        
        for (int i =0; i < 3; i++)
        {
                if(activeHexagons[i].isActive==true){
                // ÇİZİM İLE AYNI FORMÜLÜ KULLANIYORUZ:
                // Yığının en üstündeki altıgenin Y koordinatı = Y - ( (Toplam - 1) * thickness )
                float topStackY = waitSlots[i].position.y - ((activeHexagons[i].stackSize - 1) * thickness);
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
     if(IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)){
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
void HandleDragAndDrop(GridCell waitSlots[], HexStack activeHexagons[], GridCell platform[ROWS][COLS], int *selectedSlotIndex, float thickness, int hoverX, int hoverY, float *MessageTimer,Sound holdSound,Sound releaseSound,Sound errorSound,FlyingHex flyingHexes[],int* score) {
    
    Vector2 mousePos = GetMousePosition();

    //  (TUTMA İŞLEMİ)
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (*selectedSlotIndex == -1) { 
            for (int i = 0; i < 3; i++) {
                if (activeHexagons[i].isActive) {
                    float topStackY = waitSlots[i].position.y - ((activeHexagons[i].stackSize - 1) * thickness);
                    Vector2 hitboxCenter = { waitSlots[i].position.x, topStackY };
                    
                    if (CheckCollisionPointCircle(mousePos, hitboxCenter, waitSlots[i].radius * 1.5f)) {
                        *selectedSlotIndex = i; 
                        activeHexagons[i].isSelected = true;
                        PlaySound(holdSound);
                        break; 
                    }
                }
            }
        }
    }

    // (BIRAKMA İŞLEMİ)
    if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON)) {
        if (*selectedSlotIndex != -1) { 
            int idx = *selectedSlotIndex;

            
            if (hoverX != -1 && hoverY != -1 && !platform[hoverY][hoverX].isLocked) {
                
                if (!platform[hoverY][hoverX].isAvailable) {
                    PlaySound(errorSound);
                    activeHexagons[idx].isSelected = false;
                    *selectedSlotIndex = -1;
                    return;
                }
                if (platform[hoverY][hoverX].isActive == true) {
                    
                    *MessageTimer = 0.0f; 
                    PlaySound(errorSound);
                } 
                else {
                    
                    platform[hoverY][hoverX].isActive = true;
                    for(int s = 0; s < activeHexagons[idx].stackSize; s++) {
                        platform[hoverY][hoverX].color[s] = activeHexagons[idx].color[s];
                    }
                    platform[hoverY][hoverX].stackSize = activeHexagons[idx].stackSize;
                    PlaySound(releaseSound);
                    MergeBlocks(platform, hoverY, hoverX, flyingHexes, thickness);
                    
                    activeHexagons[idx].isActive = false; 
                }
            }

            
            activeHexagons[idx].isSelected = false;
            *selectedSlotIndex = -1;
        }
    }
    

    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
        if (*selectedSlotIndex != -1) {
            activeHexagons[*selectedSlotIndex].isSelected = false;
            *selectedSlotIndex = -1;
        }
    }
}
void DrawCircleToSelect(GridCell waitSlots[], HexStack activeHexagons[], float thickness)
{
    for (int i = 0; i < 3; i++)
    {
        if (activeHexagons[i].isSelected)
        {
            float topStackY = waitSlots[i].position.y - ((activeHexagons[i].stackSize - 1) * thickness);
            Vector2 hitboxCenter = { waitSlots[i].position.x, topStackY };

            float dotRadius = waitSlots[i].radius * 0.25f;
            DrawCircleV(hitboxCenter, dotRadius, ColorAlpha(WHITE,0.3f));
        }
    }
}
void CheckIconClickUI(Rectangle iconRec,bool *isMenuOpen,bool *isIconSelected){
    if(*isMenuOpen==true && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)!=0){
        if(CheckCollisionPointRec(GetMousePosition(),iconRec)){
            *isIconSelected=!*isIconSelected;
        }
    }
}
bool CheckMenuStatus(Rectangle WholeMenuBounds,Rectangle settingsBtnBounds,bool *isMenuOpen,Sound settingsOpenSound,Sound settingsCloseSound,bool isGameOver){
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (CheckCollisionPointRec(GetMousePosition(), settingsBtnBounds)&&*isMenuOpen==false&&!isGameOver) {
            *isMenuOpen = true;
            if(*isMenuOpen==true)PlaySound(settingsOpenSound);
            if(*isMenuOpen==false)PlaySound(settingsCloseSound);
        }
        else if(!CheckCollisionPointRec(GetMousePosition(), WholeMenuBounds)&&*isMenuOpen==true){
            *isMenuOpen=false;
        }
        
    }
    return *isMenuOpen;
}
void refreshGame(GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* isREFIconSelected,Sound refreshGameSound,int* score){
    if(*isREFIconSelected==true){
        PlaySound(refreshGameSound);
        for(int y=0;y<ROWS;y++){
            for(int x=0;x<COLS;x++){
                platform[y][x].stackSize=0;
                platform[y][x].isActive=false;
                platform[y][x].isSelected=false;
            }
        }
        for(int i=0;i<3;i++){
            activeHexagons[i].isActive=false;
            activeHexagons[i].isSelected=false;
            activeHexagons[i].stackSize=0;
        }
        *score=0;
        *isREFIconSelected=false;
    }
}
bool DayCycle(bool* isMorning,Rectangle dayCylceBtnBounds,float* MessageTimerD){
    *MessageTimerD+=GetFrameTime();
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)&&CheckCollisionPointRec(GetMousePosition(),dayCylceBtnBounds)&&*MessageTimerD>=3.0f){  
            *isMorning =!(*isMorning);// becomes night or morning
            
            *MessageTimerD = 0.0f;
            return true;
    }
    return false;
}
void DrawDayCycle(bool isMorning,Texture2D MoonIcon,Texture2D SunIcon,Rectangle dayCycleBtnBounds){
    if(isMorning){
        DrawTexture(SunIcon,dayCycleBtnBounds.x,dayCycleBtnBounds.y,WHITE);
    }
    else{
        DrawTexture(MoonIcon,dayCycleBtnBounds.x,dayCycleBtnBounds.y,WHITE);
    }
}
void PlayDayCycle(bool isMorning,bool prevState,Sound morningSound,Sound nightSound){
        if (isMorning != prevState)
        {
            if (isMorning){
                PlaySound(morningSound);
            } 
            else{
                PlaySound(nightSound);
            } 
        }
}
void UpdateGameMusic(Music BackGroundMusic, bool MenuOpen, bool MusicPlay) {   
    UpdateMusicStream(BackGroundMusic);
    if(MenuOpen){
       
        PauseMusicStream(BackGroundMusic);  
    }
    else{
        if(MusicPlay == true){
            ResumeMusicStream(BackGroundMusic);
        }
        else{
            PauseMusicStream(BackGroundMusic);
        }
    }   
}
void HandleMenuButtonClicks(bool *MenuOpen, Rectangle previousBtnBounds, bool *isPREIconSelected, Rectangle soundBtnBounds, bool *isSNDIconSelected, Rectangle refreshBtnBounds, bool *isREFIconSelected, Rectangle hexagonnumberBtnBounds, bool *isHGNIconSelected,Rectangle MusicOnOffbtnBounds,bool *isMusicPlay){
    // Menü altındaki tüm ikonların tıklama kontrolleri burada toplandı
    CheckIconClickUI(previousBtnBounds, MenuOpen, isPREIconSelected);
    CheckIconClickUI(soundBtnBounds, MenuOpen, isSNDIconSelected);
    CheckIconClickUI(refreshBtnBounds, MenuOpen, isREFIconSelected);
    CheckIconClickUI(hexagonnumberBtnBounds, MenuOpen, isHGNIconSelected);
    CheckIconClickUI(MusicOnOffbtnBounds,MenuOpen,isMusicPlay);
}
void DrawMenuUI(bool MenuOpen,bool isMusicPlay,Texture2D MusicOn,Texture2D MusicOff, Texture2D settingsIcon,Rectangle MusicOnOffBtnBounds, Rectangle settingsBtnBounds, Texture2D previousIcon, Rectangle previousBtnBounds, Texture2D refreshIcon, Rectangle refreshBtnBounds, Texture2D SoundIcon, Texture2D MuteIcon, Rectangle soundBtnBounds, bool isSNDIconSelected, Texture2D hexagonnumberIcon, Texture2D falsehexagonnumberIcon, Rectangle hexagonnumberBtnBounds, bool isHGNIconSelected){
            
        // 1. Ayarlar ikonu her zaman çizilir
    DrawTexture(settingsIcon, settingsBtnBounds.x, settingsBtnBounds.y, WHITE);

    // 2. Eğer menü açıksa alt ikonları durumlarına göre çiz
    if (MenuOpen) {
        DrawTexture(previousIcon, previousBtnBounds.x, previousBtnBounds.y, WHITE);
        DrawTexture(refreshIcon, refreshBtnBounds.x, refreshBtnBounds.y, WHITE);
        
        // Ses açık/kapalı durumu
        if (isSNDIconSelected == false) {
            DrawTexture(SoundIcon, soundBtnBounds.x, soundBtnBounds.y, WHITE);
        } else {
            DrawTexture(MuteIcon, soundBtnBounds.x, soundBtnBounds.y, WHITE);
        }
        
        // Altıgen numaraları açık/kapalı durumu
        if (isHGNIconSelected == false) {
            DrawTexture(hexagonnumberIcon, hexagonnumberBtnBounds.x, hexagonnumberBtnBounds.y, WHITE);
        } else {
            DrawTexture(falsehexagonnumberIcon, hexagonnumberBtnBounds.x, hexagonnumberBtnBounds.y, WHITE);
        }

        //Muzikler acik kapali
        if(isMusicPlay == false){
            DrawTexture(MusicOff,MusicOnOffBtnBounds.x,MusicOnOffBtnBounds.y,WHITE);
        }
        else{
            DrawTexture(MusicOn,MusicOnOffBtnBounds.x,MusicOnOffBtnBounds.y,WHITE);
        }
    }
}
void UpdateWaitSlotsCell(GridCell waitSlots[]) {
    float speed = 150.0f; 
    float hoverOffset = 15.0f;

    for (int i = 0; i < 3; i++) {
        bool isMouseOn = CheckCollisionPointCircle(GetMousePosition(), waitSlots[i].position, waitSlots[i].radius * 1.5f);
        float targetY = isMouseOn ? (waitSlots[i].basePosition.y - hoverOffset) : waitSlots[i].basePosition.y;
        
        if (waitSlots[i].position.y > targetY) {
            waitSlots[i].position.y -= speed * GetFrameTime();
            if (waitSlots[i].position.y < targetY) waitSlots[i].position.y = targetY;
        } 
        else if (waitSlots[i].position.y < targetY) {
            waitSlots[i].position.y += speed * GetFrameTime(); 
            if (waitSlots[i].position.y > targetY) waitSlots[i].position.y = targetY;
        }
    }
}
void GetHexNeighbors(int y, int x, int neighbors[6][2]) {
    // 0: Satır (y), 1: Sütun (x)
    
    // Üst ve Alt (Sütun değişmez)
    neighbors[0][0] = y - 1; neighbors[0][1] = x;     // Üst
    neighbors[1][0] = y + 1; neighbors[1][1] = x;     // Alt

    if (x % 2 == 0) { // ÇİFT SÜTUN
        neighbors[2][0] = y - 1; neighbors[2][1] = x - 1; // Sol Üst Çapraz
        neighbors[3][0] = y - 1; neighbors[3][1] = x + 1; // Sağ Üst Çapraz
        neighbors[4][0] = y;     neighbors[4][1] = x - 1; // Sol Alt Çapraz
        neighbors[5][0] = y;     neighbors[5][1] = x + 1; // Sağ Alt Çapraz
    } else { // TEK SÜTUN
        neighbors[2][0] = y;     neighbors[2][1] = x - 1; // Sol Üst
        neighbors[3][0] = y;     neighbors[3][1] = x + 1; // Sağ Üst
        neighbors[4][0] = y + 1; neighbors[4][1] = x - 1; // Sol Alt
        neighbors[5][0] = y + 1; neighbors[5][1] = x + 1; // Sağ Alt
    }
}
void MergeBlocks(GridCell platform[ROWS][COLS], int y, int x, FlyingHex flyingHexes[], float thickness) {
    if (!platform[y][x].isActive || platform[y][x].stackSize <= 0) return;

    int topIdx = platform[y][x].stackSize - 1;
    Color topColor = platform[y][x].color[topIdx];

    int neighbors[6][2];
    GetHexNeighbors(y, x, neighbors);

    for (int i = 0; i < 6; i++) {
        // C Dili için güvenli Matris okuması
        int ny = neighbors[i][0];
        int nx = neighbors[i][1];

        if (ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS) {
            if (platform[ny][nx].isActive && platform[ny][nx].stackSize > 0 && platform[ny][nx].isAvailable) {
                
                int neighborTopIdx = platform[ny][nx].stackSize - 1;
                Color neighborTopColor = platform[ny][nx].color[neighborTopIdx];

                if (ColorIsEqual(neighborTopColor, topColor)) {
                    TriggerMergeAnimation(platform, ny, nx, y, x, flyingHexes, thickness);
                }
            }
        }
    }
}
void TriggerMergeAnimation(GridCell platform[ROWS][COLS], int sourceY, int sourceX, int targetY, int targetX, FlyingHex flyingHexes[], float thickness) {
    // Güvenlik kontrolü
    if (!platform[sourceY][sourceX].isActive || platform[sourceY][sourceX].stackSize <= 0) return;

    // --- KARGO KİLİDİ (DELIVERY LOCK) ---
    // Eğer bu peteğe doğru havada uçan başka hexler varsa, işlem bitene kadar bekle
    for (int k = 0; k < MAX_FLYING_HEX; k++) {
        if (flyingHexes[k].isActive && flyingHexes[k].targetY == sourceY && flyingHexes[k].targetX == sourceX) {
            return; 
        }
    }

    // 1. ADIM: SADECE EN ÜSTTEKİ AYNI RENKLİ GRUBU TESPİT ET
    int topIdx = platform[sourceY][sourceX].stackSize - 1;
    Color colorToMove = platform[sourceY][sourceX].color[topIdx];
    int moveCount = 0;

    // Üstten aşağıya doğru bak, farklı renk gördüğün an DUR
    for (int i = topIdx; i >= 0; i--) {
        if (ColorIsEqual(platform[sourceY][sourceX].color[i], colorToMove)) {
            moveCount++;
        } else {
            // Videodaki bug'ı çözen kritik yer burası: 
            // Farklı renkli katmana (örneğin griye) ulaştık, saymayı bırak!
            break; 
        }
    }
    // 2. ADIM: HEDEFTEKİ MEVCUT DOLULUĞU HESAPLA
    // (Uçuşlar bindiğinde yüksekliklerin doğru olması için)
    int incoming = 0;
    for (int k = 0; k < MAX_FLYING_HEX; k++) {
        if (flyingHexes[k].isActive && flyingHexes[k].targetY == targetY && flyingHexes[k].targetX == targetX) {
            incoming++;
        }
    }

    // 3. ADIM: BELİRLENEN ADET KADAR HEX'İ HAVAYA KALDIR
    for (int s = 0; s < moveCount; s++) {
        for (int i = 0; i < MAX_FLYING_HEX; i++) {
            if (!flyingHexes[i].isActive) {
                flyingHexes[i].isActive = true;
                flyingHexes[i].color = colorToMove;

                // Kaynak Pozisyonu: En üstten başlayarak sırayla
                int currentSourceStackIdx = topIdx - s;
                flyingHexes[i].startPos = (Vector2){ 
                    platform[sourceY][sourceX].position.x, 
                    platform[sourceY][sourceX].position.y - (currentSourceStackIdx * thickness) 
                };

                // Hedef Pozisyonu: Hedefteki yığının üstüne gelecek şekilde
                int targetStackIndex = platform[targetY][targetX].stackSize + incoming + s;
                flyingHexes[i].targetPos = (Vector2){ 
                    platform[targetY][targetX].position.x, 
                    platform[targetY][targetX].position.y - (targetStackIndex * thickness) 
                };

                flyingHexes[i].progress = 0.0f;
                // Kuyruk sistemi: Her hex bir öncekinden biraz sonra kalkar
                flyingHexes[i].delay = (incoming + s) * 0.12f; 
                
                flyingHexes[i].targetY = targetY;
                flyingHexes[i].targetX = targetX;
                break;
            }
        }
    }

    // 4. ADIM: KAYNAK HÜCREYİ GÜNCELLE
    // Sadece taşıdığımız miktar kadar azaltıyoruz
    platform[sourceY][sourceX].stackSize -= moveCount;

    if (platform[sourceY][sourceX].stackSize <= 0) {
        platform[sourceY][sourceX].stackSize = 0;
        platform[sourceY][sourceX].isActive = false;
    } else {
        // Kaynakta yeni bir renk grubu açığa çıktıysa, onun da etrafını kontrol et (Zincirleme reaksiyon)
        MergeBlocks(platform, sourceY, sourceX, flyingHexes, thickness);
    }
}
void UpdateAndDrawFlyingHexes(FlyingHex flyingHexes[], GridCell platform[ROWS][COLS], Texture2D hexIcon, Sound mergeSound, float thickness, int* score) {
    float dt = GetFrameTime();
    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (flyingHexes[i].isActive) {
            
            // --- DEĞİŞİKLİK BURADA BAŞLIYOR ---
            if (flyingHexes[i].delay > 0.0f) {
                flyingHexes[i].delay -= dt;
                
                // Bekleyenleri (kuyruktakileri) görünmez yapmak yerine,
                // eski yerlerinde (kalkış noktasında) çizmeye devam et!
                // Böylece aniden kaybolmazlar, sırası gelen en üstten kalkar.
                int iconX = (int)(flyingHexes[i].startPos.x - (hexIcon.width / 2.0f));
                int iconY = (int)(flyingHexes[i].startPos.y - (hexIcon.height / 2.0f));
                DrawTexture(hexIcon, iconX, iconY, flyingHexes[i].color);
                
                continue; // Çizdikten sonra devam et, henüz uçurma
            }
            // --- DEĞİŞİKLİK BURADA BİTİYOR ---

            flyingHexes[i].progress += dt * 3.5f; 
            
            if (flyingHexes[i].progress >= 1.0f) {
                flyingHexes[i].isActive = false;
                int ty = flyingHexes[i].targetY;
                int tx = flyingHexes[i].targetX;

                if (!platform[ty][tx].isActive) platform[ty][tx].isActive = true;

                // Altıgeni hedefe ekle 
                if (platform[ty][tx].stackSize < 50) {
                    platform[ty][tx].color[platform[ty][tx].stackSize] = flyingHexes[i].color;
                    platform[ty][tx].stackSize++;
                }
                
                float pitch = 1.0f + (platform[ty][tx].stackSize * 0.05f);
                SetSoundPitch(mergeSound, pitch);
                PlaySound(mergeSound);

                // Havadaki Tüm Uçuşların Bitmesini Bekle!
                bool stillIncoming = false;
                for (int k = 0; k < MAX_FLYING_HEX; k++) {
                    if (flyingHexes[k].isActive && flyingHexes[k].targetY == ty && flyingHexes[k].targetX == tx) {
                        stillIncoming = true;
                        break;
                    }
                }

                if (!stillIncoming) {
                    
                    // ... (Buradan sonrası senin o kusursuz patlama ve mıknatıs kodlarınla aynı kalıyor)
                    if (platform[ty][tx].stackSize > 0)
                    {
                        MergeBlocks(platform, ty, tx, flyingHexes, thickness);
                    }

                    bool newIncoming = false;
                    for (int k = 0; k < MAX_FLYING_HEX; k++) {
                        if (flyingHexes[k].isActive && flyingHexes[k].targetY == ty && flyingHexes[k].targetX == tx) {
                            newIncoming = true;
                            break;
                        }
                    }

                    if (!newIncoming) {
                        int top = platform[ty][tx].stackSize - 1;
                        Color topColor = platform[ty][tx].color[top];
                        int count = 1;

                        for (int k = top - 1; k >= 0; k--) {
                            if (ColorIsEqual(platform[ty][tx].color[k], topColor)) count++;
                            else break;
                        }

                        if (count >= 10) {
                            platform[ty][tx].stackSize -= count;
                            *score += (count * 1);

                            int neighbors[6][2];
                            GetHexNeighbors(ty,tx,neighbors);

                            for(int n = 0; n < 6; n++){
                                int ny= neighbors[n][0];
                                int nx= neighbors[n][1];

                                if(ny >= 0 && ny < ROWS && nx >= 0 && nx < COLS){
                                    if(platform[ny][nx].isLocked){
                                        platform[ny][nx].lockCounter-=count;
                                        if(platform[ny][nx].lockCounter<0)platform[ny][nx].lockCounter=0;

                                        if(platform[ny][nx].lockCounter<=0){
                                            platform[ny][nx].isLocked = false;
                                            platform[ny][nx].isActive = false;
                                        } 
                                    }
                                }
                            }
                            if (platform[ty][tx].stackSize <= 0) {
                                platform[ty][tx].stackSize = 0;
                                platform[ty][tx].isActive = false;
                            } else {
                                MergeBlocks(platform, ty, tx, flyingHexes, thickness);
                            }
                        }
                    }
                }
            } else {
                float p = flyingHexes[i].progress;

                flyingHexes[i].currentPos.x = flyingHexes[i].startPos.x + (flyingHexes[i].targetPos.x - flyingHexes[i].startPos.x) * p;
                float linearY = flyingHexes[i].startPos.y + (flyingHexes[i].targetPos.y - flyingHexes[i].startPos.y) * p;
                float arcY = sinf(p * PI) * 60.0f; 
                flyingHexes[i].currentPos.y = linearY - arcY;

                int iconX = (int)(flyingHexes[i].currentPos.x - (hexIcon.width / 2.0f));
                int iconY = (int)(flyingHexes[i].currentPos.y - (hexIcon.height / 2.0f));
                DrawTexture(hexIcon, iconX, iconY, flyingHexes[i].color);
            }
        }
    }
}
void SetTheme(GridCell platform[ROWS][COLS],bool isMorning,Texture2D morningBG,Texture2D nightBG){
    if(isMorning){  
        DrawTexturePro(morningBG, 
                       (Rectangle){ 0, 0, (float)morningBG.width, (float)morningBG.height }, 
                       (Rectangle){ 0, 0, 1700, 950 }, 
                       (Vector2){ 0, 0 }, 0.0f, WHITE);   
    }
    else{
        DrawTexturePro(nightBG, 
                       (Rectangle){ 0, 0, (float)nightBG.width, (float)nightBG.height }, 
                       (Rectangle){ 0, 0, 1700, 950 }, 
                       (Vector2){ 0, 0 }, 0.0f, WHITE);   
    }
    
}
void ReturnMenu(Rectangle previousIcon,GameState* currentState){
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(GetMousePosition(),previousIcon)){
            *currentState = STATE_LEVEL_SELECTION;
        }
    }
}
void SetSoundsVolume(bool isSNDIconSelected,Sound RIPSound,Sound mergeSound,Sound hoverSound,Sound holdSound,Sound releaseSound,Sound settingsCloseSound,Sound settingsOpenSound,Sound refreshGameSound,Sound morningSound,Sound nightSound,Sound errorSound){
    if(isSNDIconSelected){
        SetSoundVolume(mergeSound,0);
        SetSoundVolume(hoverSound,0);
        SetSoundVolume(holdSound,0);
        SetSoundVolume(releaseSound,0);
        SetSoundVolume(settingsCloseSound,0);
        SetSoundVolume(settingsOpenSound,0);
        SetSoundVolume(errorSound,0);
        SetSoundVolume(morningSound,0);
        SetSoundVolume(nightSound,0);
        SetSoundVolume(refreshGameSound,0);
        SetSoundVolume(RIPSound,0);
    }
    else{
        SetSoundVolume(morningSound,0.6f);
        SetSoundVolume(nightSound,0.35f);
        SetSoundVolume(settingsCloseSound,0.55f);
        SetSoundVolume(settingsOpenSound,0.55f);
        SetSoundVolume(releaseSound, 0.2f);
        SetSoundVolume(holdSound, 0.2f);
        SetSoundVolume(hoverSound, 0.1f);
        SetSoundVolume(refreshGameSound, 0.6f);
        SetSoundVolume(errorSound, 0.8f);
        SetSoundVolume(mergeSound, 0.6f);
        SetSoundVolume(RIPSound,0.8f);
    }
}
void SetMusicsVolume(bool isMusicPlay,Music BackGroundMusic){
    if(isMusicPlay){
        SetMusicVolume(BackGroundMusic,0.7f);
    }
    else{
        SetMusicVolume(BackGroundMusic,0.0f);
    }
}
bool isGridFull(GridCell platform[ROWS][COLS]){
    for(int y = 0; y < ROWS; y++){
        for(int x = 0; x < COLS; x++){

            // SADECE kullanılabilir hücreleri kontrol et
            if(platform[y][x].isAvailable && !platform[y][x].isLocked){
                
                if(!platform[y][x].isActive || platform[y][x].stackSize == 0){
                    return false;
                }
            }
        }
    }
    return true;
}
void GameOverScreen(GameState *currentState, FlyingHex flyingHexes[], int score, bool* isGameOverRetry, bool* isMusicPlay, bool isGameOver, Shader blurShader, RenderTexture2D target, Texture2D gameOverIcon, Sound RIPSound, Texture2D homeIcon, Texture2D retryIcon) {
    static bool soundPlayed = false;
    static float startHeight = -300.0f; // Başlangıç değerini sabit tutalım

    // --- 1. SIFIRLAMA MANTIĞI ---
    // Oyun bitmemişse değerleri sürekli sıfırla ki bir sonraki Game Over için hazır beklesin
    if (!isGameOver) {
        soundPlayed = false;
        startHeight = -300.0f; 
        return;
    }
    // --- 2. ANİMASYON BEKLEME ---
    // Eğer hala uçan altıgenler varsa çizime geçme ama 'return' yerine 'geç' diyelim
    // Bu sayede statik değişkenler üzerindeki baskı kalkar
    bool animationsOngoing = false;
    for (int i = 0; i < MAX_FLYING_HEX; i++) {
        if (flyingHexes[i].isActive) {
            animationsOngoing = true;
            break;
        }
    }
    if (animationsOngoing) return; // Animasyonlar bitene kadar ekranı çizme
    // --- 3. ÇİZİM VE HAREKET ---
    BeginShaderMode(blurShader);
        DrawTextureRec(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2){ 0, 0 }, WHITE);
    EndShaderMode();

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));
    DrawText("GAME OVER !", GetScreenWidth()/2 - 400, 125, 120, RED);

    int finalHeight = GetScreenHeight() / 2 - 150;
    // Mezartaşı hareketi
    if (startHeight < (float)finalHeight) {
        startHeight += 2500.0f * GetFrameTime();
        if (startHeight >= (float)finalHeight) {
            startHeight = (float)finalHeight;
            if (!soundPlayed) {
                PlaySound(RIPSound);
                soundPlayed = true;
            }
        }
    }
    DrawTexture(gameOverIcon, GetScreenWidth()/2 - 125, (int)startHeight, WHITE);
    // --- 4. BUTONLAR VE SKOR ---
    if (startHeight >= (float)finalHeight) {
        Rectangle homeBtn = { GetScreenWidth()/2 - 250, (float)finalHeight + 350, (float)homeIcon.width, (float)homeIcon.height };
        Rectangle retryBtn = { GetScreenWidth()/2 + 100, (float)finalHeight + 350, (float)retryIcon.width, (float)retryIcon.height };

        DrawText(TextFormat("YOUR SCORE:%d", score), GetScreenWidth()/2 - 250, finalHeight - 75, 60, BLUE);
        DrawTexture(homeIcon, homeBtn.x, homeBtn.y, WHITE);
        DrawTexture(retryIcon, retryBtn.x, retryBtn.y, WHITE);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (CheckCollisionPointRec(GetMousePosition(), homeBtn)) {
                *currentState = STATE_MAIN_MENU;
                startHeight = -300.0f;
                soundPlayed = false;
            }
            if (CheckCollisionPointRec(GetMousePosition(), retryBtn)) {
                *isGameOverRetry = true;
                startHeight = -300.0f;
                soundPlayed = false;
            }
        }
    }
}
void StartGameAgainGO(GameState *currentState,GridCell platform[ROWS][COLS],HexStack activeHexagons[],bool* isGameOverRetry,bool* isGameOver,int* score,Music* BackGroundMusic,float *scoreBarValue, float *targetScoreValue){ // start game again after game over
    if(*isGameOverRetry){
        ResetGame(platform,activeHexagons,score,isGameOver,BackGroundMusic,scoreBarValue,targetScoreValue);
        *isGameOverRetry = false;
        
        *currentState = STATE_GAME;
    }
    
}
void ResetGame(GridCell platform[ROWS][COLS], HexStack activeHexagons[], int *score, bool *isGameOver, Music* BackGroundMusic,float *scoreBarValue, float *targetScoreValue)
{
    for(int y = 0; y < ROWS; y++){
        for(int x = 0; x < COLS; x++){
            platform[y][x].stackSize = 0;
            platform[y][x].isActive = false;
            platform[y][x].isSelected = false;
            
            // Sadece boş hücrelerin zemin rengini ayarla
            if(platform[y][x].isAvailable) {
                platform[y][x].color[0] = (Color){235, 235, 235, 255};
            }
            
            // Üst katmanları temizle (0 hariç)
            for(int s = 1; s < 10; s++){
                platform[y][x].color[s] = (Color){0,0,0,0};
            }
        }
    }

    for(int i = 0; i < 3; i++){
        activeHexagons[i].isActive = false;
        activeHexagons[i].isSelected = false;
        activeHexagons[i].stackSize = 0;
    }
    *scoreBarValue = 0.0f;
    *targetScoreValue = 0.0f;
    *score = 0;
    *isGameOver = false;
    StopMusicStream(*BackGroundMusic);
    PlayMusicStream(*BackGroundMusic);
}
void LevelSelection(GridCell platform[ROWS][COLS],bool* PageSwitch,Texture2D LevelSelectionPage,Texture2D previousIcon,GameState *currentState, int *selectedLevel, bool *levelJustSelected,Texture2D level1,Texture2D level2,Texture2D level3,Texture2D level4,Texture2D level5){
    Rectangle previousIconLvlSectionBtnBounds = {10,10,previousIcon.width,previousIcon.height};
    Rectangle level1Bounds = {GetScreenWidth()/2-235,5*GetScreenHeight()/5-290,200,200};
    Rectangle level2Bounds = {GetScreenWidth()/2+70,3*GetScreenHeight()/5-90,200,200};
    Rectangle level3Bounds = {GetScreenWidth()/2-190,2*GetScreenHeight()/4-175,200,200};
    Rectangle level4Bounds = {GetScreenWidth()/2+105,1*GetScreenHeight()/4-45,200,200};
    Rectangle level5Bounds = {GetScreenWidth()/2-17,GetScreenHeight()/4-235,200,200};
    DrawTexturePro(LevelSelectionPage, 
                     (Rectangle){ 0, 0, (float)LevelSelectionPage.width, (float)LevelSelectionPage.height }, 
                     (Rectangle){ 0, 0, 1700, 950 }, 
                     (Vector2){ 0, 0 }, 0.0f, WHITE);
    DrawTexture(previousIcon,previousIconLvlSectionBtnBounds.x,previousIconLvlSectionBtnBounds.y,WHITE);
    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)&&!*PageSwitch){
        if(CheckCollisionPointRec(GetMousePosition(),previousIconLvlSectionBtnBounds)){
            *currentState = STATE_MAIN_MENU;
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level1Bounds)) {
            *selectedLevel = 1;
            *levelJustSelected = true;
            *currentState = STATE_GAME;      
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level2Bounds)) {
            *selectedLevel = 2;
            *levelJustSelected = true;            
            *currentState = STATE_GAME;  
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level3Bounds)) {
            *selectedLevel = 3;
            *levelJustSelected = true;           
            *currentState = STATE_GAME; 
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level4Bounds)) {
            *selectedLevel = 4;
            *levelJustSelected = true;           
            *currentState = STATE_GAME; 
        }
        else if (CheckCollisionPointRec(GetMousePosition(), level5Bounds)) {
            *selectedLevel = 5;
            *levelJustSelected = true;           
            *currentState = STATE_GAME;
        }
        
    }
    *PageSwitch=false;
    DrawTexture(level1,GetScreenWidth()/2-235,5*GetScreenHeight()/5-290,WHITE);
    DrawTexture(level2,GetScreenWidth()/2+70,3*GetScreenHeight()/5-90,WHITE);
    DrawTexture(level3,GetScreenWidth()/2-190,2*GetScreenHeight()/4-175,WHITE);
    DrawTexture(level4,GetScreenWidth()/2+105,1*GetScreenHeight()/4-45,WHITE);
    DrawTexture(level5,GetScreenWidth()/2-17,GetScreenHeight()/4-235,WHITE);

}
// 1. SKORLARI DOSYADAN OKUMA (Load)
void LoadHighScores(PlayerScore highScores[], int maxScores) {
    // Başlangıçta hepsini temizle (Eğer dosya boşsa listede çöp değer görünmesin)
    for (int i = 0; i < maxScores; i++) {
        strcpy(highScores[i].name, "---");
        highScores[i].score = 0;
    }

    FILE *file = fopen("highscores.txt", "r");
    if (file != NULL) {
        for (int i = 0; i < maxScores; i++) {
            // İsim ve skoru boşlukla ayırarak dosyadan oku
            if (fscanf(file, "%s %d", highScores[i].name, &highScores[i].score) == EOF) break;
        }
        fclose(file);
    }
}
// 2. SKORU DOSYAYA KAYDETME (Save & Sort)
void SaveScore(const char* name, int score) {
    if (score <= 0) return; // 0 veya daha düşük puanı kaydetmeye gerek yok
    if (strlen(name) == 0) return;

    int totalElements = MAX_TOTAL_SCORES + 1; // 100 eski skor + 1 yeni skor = 101
    PlayerScore scores[totalElements]; 
    
    // Eski skorları yükle
    LoadHighScores(scores, MAX_TOTAL_SCORES);

    // Yeni skoru dizinin en sonuna ekle
    strcpy(scores[MAX_TOTAL_SCORES].name, name);
    scores[MAX_TOTAL_SCORES].score = score;

    // Bubble Sort
    for (int i = 0; i < totalElements - 1; i++) {
        for (int j = 0; j < totalElements - i - 1; j++) {
            if (scores[j].score < scores[j + 1].score) {
                PlayerScore temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }

    // Sıralanmış listenin sadece ilk 100'ünü (MAX_TOTAL_SCORES) dosyaya yazdır
    FILE *file = fopen("highscores.txt", "w");
    if (file != NULL) {
        for (int i = 0; i < MAX_TOTAL_SCORES; i++) {
            if (scores[i].score > 0) {
                fprintf(file, "%s %d\n", scores[i].name, scores[i].score);
            }
        }
        fclose(file);
    }
}
// 3. KULLANICI ADI GİRİŞ EKRANI
void DrawNameInputScreen(GameState *currentState, char *playerName, int *letterCount) {
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawText("ENTER YOUR USERNAME", GetScreenWidth()/2 - 250, GetScreenHeight()/2 - 100, 40, DARKBLUE);
    
    // Metin Kutusu
    DrawRectangle(GetScreenWidth()/2 - 200, GetScreenHeight()/2 - 20, 400, 60, LIGHTGRAY);
    DrawText(playerName, GetScreenWidth()/2 - 180, GetScreenHeight()/2, 40, MAROON);

    DrawText("Press ENTER to begin...", GetScreenWidth()/2 - 120, GetScreenHeight()/2 + 80, 20, DARKGRAY);
    EndDrawing();

    // Klavyeden harf alma 
    int key = GetCharPressed();
    while (key > 0) {
        // Sadece harf, rakam vb. (ASCII 32-125) ve maksimum 15 karakter
        if ((key >= 33) && (key <= 125) && (*letterCount < 15)) {
            playerName[*letterCount] = (char)key;
            playerName[*letterCount + 1] = '\0';
            (*letterCount)++;
        }
        key = GetCharPressed(); // Sonraki tuşu kontrol et
    }

    // Silme (Backspace) işlemi
    if (IsKeyPressed(KEY_BACKSPACE)) {
        (*letterCount)--;
        if (*letterCount < 0) *letterCount = 0;
        playerName[*letterCount] = '\0';
    }

    // İsim yazıldıysa ENTER ile ana menüye geç
    if (IsKeyPressed(KEY_ENTER) && *letterCount > 0) {
        *currentState = STATE_MAIN_MENU; 
    }
}
// 4. LİDERLİK TABLOSU (HIGH SCORE) EKRANI
void DrawHighScoreScreen(GameState *currentState, PlayerScore highScores[], int maxScores,Texture2D previousIcon,Texture2D ScoreList_1_st,Texture2D ScoreList_2_nd,Texture2D ScoreList_3_rd) {

    static int currentPage = 0;
    
    
    
    BeginDrawing();
    ClearBackground(DARKBLUE);  

    Vector2 Mouse = GetMousePosition();

    Rectangle previousIconBounds = {20, 20, 80, 40};
    DrawTexture(previousIcon ,20,20, WHITE);

    if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){
        if(CheckCollisionPointRec(Mouse,previousIconBounds)){
            *currentState = STATE_MAIN_MENU;
        }
    }

    DrawText("HIGHEST SCORES", GetScreenWidth()/2 - 200, 100, 40, GOLD);

    //SAYFALAMA HESABI
    int start = currentPage * SCORES_PER_PAGE;
    int end = start + SCORES_PER_PAGE;
    if (end > maxScores) end = maxScores;

    //SKORLARI ÇİZ
    int drawIndex = 0;

for(int i = start; i < end; i++) {

    if(highScores[i].score <= 0) continue;

    int yPos = 200 + (drawIndex * 45);

     // --- İLK 3 İÇİN KUPA/MADALYA İKONLARI ---
        // Sadece ilk sayfada ve ilk 3'te iseler ikonları çiz.
        // X koordinatını isimlerden (-150) biraz daha sola (-200) kaydırdım.
        // Y koordinatını (yPos - 5) yaparak yazıyla aynı hizaya getirdim. (İkon boyutuna göre -5'i değiştirebilirsin)
        if (i == 0) {
            DrawTexture(ScoreList_1_st, GetScreenWidth()/2 - 200, yPos - 5, WHITE);
        } 
        else if (i == 1) {
            DrawTexture(ScoreList_2_nd, GetScreenWidth()/2 - 200, yPos - 5, WHITE);
        } 
        else if (i == 2) {
            DrawTexture(ScoreList_3_rd, GetScreenWidth()/2 - 200, yPos - 5, WHITE);
        }

    DrawText(TextFormat("%d. %s", i+1, highScores[i].name),
             GetScreenWidth()/2 - 150,
             yPos,
             30, RAYWHITE);

    DrawText(TextFormat("%d", highScores[i].score),
             GetScreenWidth()/2 + 100,
             yPos,
             30, GREEN);

    drawIndex++;
}

    //BUTONLAR
    int lastY = 200 + (drawIndex * 45);

    Rectangle nextBtn = {GetScreenWidth()/2 + 60, lastY + 30, 120, 50};
    Rectangle prevBtn = {GetScreenWidth()/2 - 180, lastY + 30, 120, 50};

    DrawRectangleRec(nextBtn, GRAY);
    DrawText("NEXT", nextBtn.x + 25, nextBtn.y + 15, 20, WHITE);

    DrawRectangleRec(prevBtn, GRAY);
    DrawText("PREV", prevBtn.x + 25, prevBtn.y + 15, 20, WHITE);

    //SAYFA
    int maxPage = (maxScores - 1) / SCORES_PER_PAGE;

    //CLICK
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {

        if (CheckCollisionPointRec(Mouse, nextBtn)) {
            if (currentPage < maxPage)
                currentPage++;
        }

        if (CheckCollisionPointRec(Mouse, prevBtn)) {
            if (currentPage > 0)
                currentPage--;
        }
    }

    //SAYFA NUMARASI
    DrawText(TextFormat("Page %d / %d", currentPage + 1, maxPage + 1),
         GetScreenWidth()/2 - 60, lastY + 100, 25, YELLOW);

    EndDrawing();
}

void LoadLevelFromFile(GridCell platform[ROWS][COLS], const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Level file not found: %s\n", filename);
        return;  // Dosya yoksa hiçbir şeye dokunma, grid olduğu gibi kalsın
    }

    // Dosya bulunduysa şimdi temizle
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            platform[y][x].isAvailable = false;
            platform[y][x].isActive = false;
            platform[y][x].isLocked = false; // Kilidi kaldır
            platform[y][x].lockCounter = 0;
            platform[y][x].stackSize = 0;
            platform[y][x].color[0] = (Color){0,0,0,0};
        }
    }

    int value;
    for (int y = 0; y < ROWS; y++) {
        for (int x = 0; x < COLS; x++) {
            if (fscanf(file, "%d", &value) == 1) {
                if (value == 1) {
                    platform[y][x].isAvailable = true;
                    platform[y][x].color[0] = RED;
                }
                else if(value==2){
                    platform[y][x].isAvailable = true;
                    platform[y][x].lockCounter = 10;
                    platform[y][x].isLocked = true;
                    platform[y][x].isActive = true;
                    platform[y][x].color[0] = (Color){200, 200, 200, 255};
                }
            }
        }
    }

    fclose(file);
}
void DrawScoreBar(float value, float maxValue, int x, int y, int width, int height, Color color)
{
    float ratio = value / maxValue;
    if (ratio > 1.0f) ratio = 1.0f;

    DrawRectangle(x, y, width, height, GRAY);
    DrawRectangle(x, y, (int)(width * ratio), height, color);
    DrawRectangleLines(x, y, width, height, BLACK);
}
void IncreaseScoreBar(float* scoreBarValue,float maxScoreBar,float speed,Color* barColor,int score){
    *barColor=RED;
    
    *scoreBarValue += (score - *scoreBarValue) * speed * GetFrameTime(); //bar çubuğunu ilerlettiğimiz kısım burası
    if(score == 0) {
        *scoreBarValue=0.0f;
        score=0.0f;
    }
    if(*scoreBarValue>maxScoreBar*0.6f) *barColor=ORANGE;
    if(*scoreBarValue>=maxScoreBar*0.8f){
        *barColor=GREEN;
    }
    if(*scoreBarValue > maxScoreBar)*scoreBarValue=maxScoreBar;
   
   //score bar içerisindeki score gösteren sayı.
}

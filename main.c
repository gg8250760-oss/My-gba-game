#include <stdint.h>
#include <stdlib.h>

// GBA Hardware Registers
#define REG_DISPCNT  (*(volatile uint16_t*)0x04000000)
#define REG_VCOUNT   (*(volatile uint16_t*)0x04000006)
#define REG_KEYINPUT (*(volatile uint16_t*)0x04000130)
#define VRAM         ((volatile uint16_t*)0x06000000)

// Keys
#define KEY_A      (1 << 0)
#define KEY_B      (1 << 1)
#define KEY_SELECT (1 << 2)
#define KEY_START  (1 << 3)
#define KEY_RIGHT  (1 << 4)
#define KEY_LEFT   (1 << 5)
#define KEY_UP     (1 << 6)
#define KEY_DOWN   (1 << 7)
#define KEY_R      (1 << 8)
#define KEY_L      (1 << 9)

// Colors (15-bit BGR)
#define RGB15(r,g,b) ((r) | ((g)<<5) | ((b)<<10))
#define BLACK      RGB15(0,0,0)
#define WHITE      RGB15(31,31,31)
#define RED        RGB15(31,0,0)
#define GREEN      RGB15(4,24,4)
#define DARKGREEN  RGB15(2,14,2)
#define BLUE       RGB15(4,12,31)
#define SEA_BLUE   RGB15(2,18,28)
#define SAND       RGB15(30,27,16)
#define ROAD_GRAY  RGB15(10,10,11)
#define YELLOW     RGB15(31,28,0)
#define PINK       RGB15(31,8,22)
#define PURPLE     RGB15(18,4,24)
#define ORANGE     RGB15(31,15,0)
#define CYAN       RGB15(0,28,31)
#define ARMY_GREEN RGB15(8,12,6)
#define SKIN       RGB15(28,20,14)

// Map Dimensions (Big Map: 64x64 tiles, each tile 16x16 pixels = 1024x1024)
#define MAP_W 64
#define MAP_H 64
#define TILE_SIZE 16

// Tile Types
#define T_GRASS 0
#define T_ROAD  1
#define T_SEA   2
#define T_SAND  3
#define T_WALL  4
#define T_DOOR_BANK  5
#define T_DOOR_GUN   6
#define T_DOOR_DRESS 7
#define T_ARMY_ZONE  8

uint8_t worldMap[MAP_H][MAP_W];

// Simple 5x5 Bitmap Font for A-Z, 0-9
const uint16_t font5x5[38] = {
    0x7BE5,0xF79E,0xF21E,0xE63C,0xF39E,0xF390,0xF2BE,0x97E9,0xE92E,0x192C, // A-J
    0x95D9,0x842E,0x9FE9,0x9ED9,0x6496,0xF790,0x64BA,0xF7D9,0x710E,0xE924, // K-T
    0x9496,0x9494,0x94F9,0x9A59,0x9A24,0xF11E,                             // U-Z
    0x6496,0x4C2E,0xE18E,0xE19E,0x9792,0xF19E,0xF39E,0xE112,0xF79E,0xF79E, // 0-9
    0x0000,0x0404 // Space, !
};

void vsync() {
    while (REG_VCOUNT >= 160);
    while (REG_VCOUNT < 160);
}

void drawPixel(int x, int y, uint16_t c) {
    if (x >= 0 && x < 240 && y >= 0 && y < 160)
        VRAM[y * 240 + x] = c;
}

void drawRect(int x, int y, int w, int h, uint16_t c) {
    for (int r = 0; r < h; r++) {
        int py = y + r;
        if (py < 0 || py >= 160) continue;
        for (int col = 0; col < w; col++) {
            int px = x + col;
            if (px >= 0 && px < 240)
                VRAM[py * 240 + px] = c;
        }
    }
}

void drawChar(int x, int y, char ch, uint16_t c) {
    int idx = 36;
    if (ch >= 'A' && ch <= 'Z') idx = ch - 'A';
    else if (ch >= 'a' && ch <= 'z') idx = ch - 'a';
    else if (ch >= '0' && ch <= '9') idx = 26 + (ch - '0');
    else if (ch == '!') idx = 37;

    uint16_t bits = font5x5[idx];
    for (int r = 0; r < 5; r++) {
        for (int col = 0; col < 3; col++) {
            int bitPos = 14 - (r * 3 + col);
            if (bits & (1 << bitPos)) {
                drawPixel(x + col, y + r, c);
            }
        }
    }
}

void drawText(int x, int y, const char* str, uint16_t c) {
    while (*str) {
        drawChar(x, y, *str, c);
        x += 4;
        str++;
    }
}

void drawNum(int x, int y, int num, uint16_t c) {
    char buf[10];
    int i = 0;
    if (num == 0) { drawChar(x, y, '0', c); return; }
    while (num > 0) {
        buf[i++] = '0' + (num % 10);
        num /= 10;
    }
    while (i > 0) {
        drawChar(x, y, buf[--i], c);
        x += 4;
    }
}

// Draw Pixel-Art GTA 6 Poster
void drawPoster(int variant) {
    // Sunset Gradient Sky
    for (int y = 0; y < 120; y++) {
        uint16_t c = (variant == 0) ? RGB15(31, y/6, 18) : RGB15(16, y/8, 31);
        drawRect(0, y, 240, 1, c);
    }
    // Sun
    drawRect(95, 35, 50, 40, YELLOW);
    // Ocean & Beach
    drawRect(0, 110, 240, 25, SEA_BLUE);
    drawRect(0, 135, 240, 25, SAND);
    // Palm Tree Silhouette
    drawRect(30, 60, 5, 75, BLACK);
    drawRect(15, 55, 35, 5, DARKGREEN);
    drawRect(20, 50, 25, 5, DARKGREEN);
    // Character Silhouette
    drawRect(180, 75, 16, 45, BLACK);
    drawRect(183, 63, 10, 11, BLACK);

    // GTA VI Logo Box
    drawRect(75, 25, 90, 38, PURPLE);
    drawRect(77, 27, 86, 34, BLACK);
    drawText(96, 34, "GRAND THEFT", WHITE);
    drawText(104, 43, "AUTO VI", PINK);
    drawText(98, 52, "VICE PIXEL", CYAN);
}

void initMap() {
    for (int y = 0; y < MAP_H; y++) {
        for (int x = 0; x < MAP_W; x++) {
            if (x < 6) worldMap[y][x] = T_SEA;
            else if (x < 9) worldMap[y][x] = T_SAND;
            else worldMap[y][x] = T_GRASS;
        }
    }
    // Roads
    for (int i = 9; i < MAP_W; i++) {
        worldMap[15][i] = T_ROAD; worldMap[16][i] = T_ROAD;
        worldMap[35][i] = T_ROAD; worldMap[36][i] = T_ROAD;
    }
    for (int i = 0; i < MAP_H; i++) {
        worldMap[i][15] = T_ROAD; worldMap[i][16] = T_ROAD;
        worldMap[i][38] = T_ROAD; worldMap[i][39] = T_ROAD;
    }
    // Bank Building
    for (int y = 8; y <= 13; y++)
        for (int x = 18; x <= 24; x++) worldMap[y][x] = T_WALL;
    worldMap[13][21] = T_DOOR_BANK;

    // Gun Shop
    for (int y = 8; y <= 13; y++)
        for (int x = 28; x <= 33; x++) worldMap[y][x] = T_WALL;
    worldMap[13][30] = T_DOOR_GUN;

    // Dress Shop
    for (int y = 20; y <= 25; y++)
        for (int x = 18; x <= 23; x++) worldMap[y][x] = T_WALL;
    worldMap[25][20] = T_DOOR_DRESS;

    // Army Base (Bottom Right)
    for (int y = 42; y < 60; y++)
        for (int x = 42; x < 60; x++) worldMap[y][x] = T_ARMY_ZONE;
}

typedef struct { int x, y, active, isCop, isArmy; } NPC;
typedef struct { int x, y, dir; } Bullet;

int main() {
    REG_DISPCNT = 0x0403; // Mode 3 Bitmap

    // 1. Intro Screen: Develop by Dreams of Games
    drawRect(0, 0, 240, 160, BLACK);
    drawText(64, 70, "DEVELOP BY", CYAN);
    drawText(52, 82, "DREAMS OF GAMES", YELLOW);
    for (int i = 0; i < 120; i++) vsync();

    // 2. First GTA 6 Poster
    drawPoster(0);
    drawText(72, 148, "PRESS START", WHITE);
    while (~REG_KEYINPUT & KEY_START) vsync();
    while (!((~REG_KEYINPUT) & KEY_START)) vsync();

    // 3. Second GTA 6 Poster + Loading Page
    drawPoster(1);
    drawText(84, 138, "LOADING...", WHITE);
    for (int p = 0; p <= 160; p += 4) {
        drawRect(40, 147, p, 6, PINK);
        vsync();
    }

    initMap();

    // Player & Game State
    int px = 16 * 16, py = 16 * 16;
    int playerOutfit = PINK;
    int hasGun = 0;
    int inVehicle = 0; // 0=Foot, 1=Car, 2=Bike
    int carX = 18 * 16, carY = 16 * 16;
    int bikeX = 15 * 16, bikeY = 22 * 16;
    int money = 500;
    int stars = 0;
    int hp = 100;
    int insideBuilding = 0; // 0=Outside, 1=Bank, 2=Gun, 3=Dress
    int mission = 1; // 1=Rob Bank, 2=Army Base, 3=Free Roam
    int shootCooldown = 0;
    int cheatMsgTimer = 0;

    NPC npcs[8] = {
        {20*16, 16*16, 1, 0, 0},
        {30*16, 16*16, 1, 0, 0},
        {22*16, 35*16, 1, 1, 0}, // Cop
        {38*16, 20*16, 1, 1, 0}, // Cop
        {46*16, 46*16, 1, 0, 1}, // Army
        {52*16, 48*16, 1, 0, 1}, // Army
        {48*16, 54*16, 1, 0, 1}, // Army
        {55*16, 55*16, 1, 0, 1}  // Army
    };
    Bullet bullets[6] = {0};

    uint16_t prevKeys = 0;

    while (1) {
        vsync();
        uint16_t keys = ~REG_KEYINPUT;
        uint16_t pressed = keys & ~prevKeys;
        prevKeys = keys;

        if (shootCooldown > 0) shootCooldown--;
        if (cheatMsgTimer > 0) cheatMsgTimer--;

        // Mini Cheat (SELECT Button)
        if (pressed & KEY_SELECT) {
            hp = 100;
            stars = 0;
            money += 5000;
            hasGun = 1;
            cheatMsgTimer = 90;
        }

        // Switch Mini Mission (L or R)
        if (pressed & (KEY_L | KEY_R)) {
            mission = (mission % 3) + 1;
        }

        // INSIDE BUILDING MODE (Open all houses/shops!)
        if (insideBuilding > 0) {
            drawRect(0, 0, 240, 160, RGB15(6, 5, 8));
            drawRect(20, 20, 200, 120, RGB15(14, 12, 16));
            drawRect(105, 130, 30, 10, YELLOW); // Exit Mat

            if (insideBuilding == 1) {
                drawText(80, 30, "VICE BANK VAULT", YELLOW);
                drawText(55, 55, "PRESS A TO ROB BANK!", WHITE);
                if (pressed & KEY_A) {
                    money += 2500;
                    stars = 3;
                    if (mission == 1) mission = 2;
                }
            } else if (insideBuilding == 2) {
                drawText(85, 30, "AMMU-NATION", RED);
                drawText(50, 55, "PRESS A BUY GUN $300", WHITE);
                if ((pressed & KEY_A) && money >= 300) {
                    money -= 300;
                    hasGun = 1;
                }
            } else if (insideBuilding == 3) {
                drawText(85, 30, "DRESS SHOP", PINK);
                drawText(45, 55, "PRESS A CHANGE OUTFIT", WHITE);
                if (pressed & KEY_A) {
                    playerOutfit = (playerOutfit == PINK) ? CYAN : (playerOutfit == CYAN ? YELLOW : PINK);
                }
            }

            // Move inside room
            if (keys & KEY_UP) py -= 2;
            if (keys & KEY_DOWN) py += 2;
            if (keys & KEY_LEFT) px -= 2;
            if (keys & KEY_RIGHT) px += 2;

            drawRect(px, py, 12, 14, playerOutfit);
            drawRect(px+2, py-4, 8, 5, SKIN);

            // Exit Door
            if (py > 125) {
                insideBuilding = 0;
                px = (insideBuilding == 1) ? 21*16 : 30*16;
                py = 14 * 16;
            }
        }
        // OUTSIDE OPEN WORLD (Pokemon Emerald Top-Down Angle)
        else {
            int speed = (inVehicle == 1) ? 4 : (inVehicle == 2 ? 3 : 2);
            int nx = px, ny = py;

            if (keys & KEY_UP) ny -= speed;
            if (keys & KEY_DOWN) ny += speed;
            if (keys & KEY_LEFT) nx -= speed;
            if (keys & KEY_RIGHT) nx += speed;


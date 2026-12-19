#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"

// ---------- Settings ----------
const int FIRE_WIDTH  = 200;   // how many fire pixels across
const int FIRE_HEIGHT = 110;   // how many fire pixels down
const int PIXEL_SIZE  = 7;     // how big each fire pixel is on screen
const int MAX_HEAT    = 36;    // hottest value (palettes have 37 colors: 0 to 36)

// ---------- Fire data ----------
// One heat number per pixel. We store the 2D grid in a 1D list:
// the pixel at (column, row) is at position: column + FIRE_WIDTH * row
std::vector<int> fire;

int currentPalette = 0;

// ---------- Color palettes ----------

// Palette 0: Classic Doom Fire (orange / red / yellow)
Color classicPalette[] = {
    {0, 0, 0, 255},     {7, 7, 7, 255},       {31, 7, 7, 255},      {47, 15, 7, 255},     {71, 15, 7, 255},     {87, 23, 7, 255},     {103, 31, 7, 255},
    {119, 31, 7, 255},   {143, 39, 7, 255},    {159, 47, 7, 255},    {175, 63, 7, 255},    {191, 71, 7, 255},    {199, 71, 7, 255},    {223, 79, 7, 255},
    {223, 87, 7, 255},   {223, 87, 7, 255},    {215, 95, 7, 255},    {215, 95, 7, 255},    {215, 103, 15, 255},  {207, 111, 15, 255},  {207, 119, 15, 255},
    {207, 127, 15, 255}, {207, 135, 23, 255},  {199, 135, 23, 255},  {199, 143, 23, 255},  {199, 151, 31, 255},  {191, 159, 31, 255},
    {191, 159, 31, 255}, {191, 167, 39, 255},  {191, 167, 39, 255},  {191, 175, 47, 255},  {183, 175, 47, 255},  {183, 183, 47, 255},
    {183, 183, 55, 255}, {207, 207, 111, 255}, {223, 223, 159, 255}, {239, 239, 199, 255}, {255, 255, 255, 255}
};

// Palette 1: Matrix Green Fire
Color greenPalette[] = {
    {0, 0, 0, 255},       {0, 8, 3, 255},       {0, 20, 6, 255},      {0, 38, 10, 255},     {0, 58, 14, 255},     {0, 82, 18, 255},     {0, 108, 22, 255},
    {5, 132, 28, 255},    {10, 155, 34, 255},   {18, 178, 42, 255},   {26, 198, 50, 255},   {36, 215, 60, 255},   {48, 230, 72, 255},   {62, 242, 85, 255},
    {78, 250, 100, 255},  {96, 255, 118, 255},  {115, 255, 136, 255}, {135, 255, 154, 255}, {156, 255, 172, 255}, {178, 255, 190, 255}, {200, 255, 208, 255},
    {215, 255, 220, 255}, {225, 255, 228, 255}, {235, 255, 236, 255}, {242, 255, 242, 255}, {248, 255, 248, 255}, {252, 255, 252, 255},
    {190, 255, 230, 255}, {140, 255, 210, 255}, {90, 255, 185, 255},  {50, 245, 160, 255},  {20, 230, 135, 255},  {10, 210, 115, 255},
    {5, 190, 95, 255},    {30, 220, 130, 255},  {70, 240, 165, 255},  {120, 252, 200, 255}, {180, 255, 235, 255}
};

// Palette 2: Ghost Blue / Ice Fire
Color bluePalette[] = {
    {0, 0, 0, 255},     {0, 7, 7, 255},       {7, 31, 47, 255},     {7, 47, 71, 255},     {7, 63, 95, 255},     {15, 79, 119, 255},   {15, 95, 143, 255},
    {23, 111, 167, 255}, {31, 127, 191, 255},  {39, 143, 207, 255},  {47, 159, 223, 255},  {63, 175, 239, 255},  {79, 191, 247, 255},  {95, 207, 255, 255},
    {111, 215, 255, 255},{127, 223, 255, 255}, {143, 231, 255, 255}, {159, 235, 255, 255}, {175, 239, 255, 255}, {191, 243, 255, 255}, {207, 247, 255, 255},
    {215, 247, 255, 255},{223, 239, 255, 255}, {223, 231, 255, 255}, {223, 223, 255, 255}, {215, 215, 255, 255}, {207, 207, 255, 255},
    {199, 199, 255, 255},{191, 191, 255, 255}, {183, 183, 255, 255}, {175, 175, 255, 255}, {167, 167, 255, 255}, {159, 159, 255, 255},
    {191, 191, 255, 255},{215, 215, 255, 255}, {239, 239, 255, 255}, {255, 255, 255, 255}
};

// ---------- Helper functions ----------

// Returns the index of the first pixel in the bottom row
int bottomRowStart() {
    return FIRE_WIDTH * (FIRE_HEIGHT - 1);
}

// Turns a heat number into a color, using the active palette
Color getColor(int heat) {
    if (currentPalette == 0) {
        return classicPalette[heat];
    }
    else if (currentPalette == 1) {
        return greenPalette[heat];
    }
    else {
        return bluePalette[heat];
    }
}

// Returns the name of the active palette (shown on screen)
std::string getPaletteName() {
    if (currentPalette == 0) {
        return "Classic Fire";
    }
    else if (currentPalette == 1) {
        return "Matrix Green";
    }
    else {
        return "Ice Blue";
    }
}

// ---------- Fire logic ----------

// Make the grid, with every pixel starting at 0 (cold)
void createFire() {
    fire.resize(FIRE_WIDTH * FIRE_HEIGHT, 0);
}

// Set the whole bottom row to maximum heat (this is the fuel)
void lightBottomRow() {
    for (int column = 0; column < FIRE_WIDTH; column++) {
        fire[bottomRowStart() + column] = MAX_HEAT;
    }
}

// Update ONE pixel: it takes the heat from the pixel below it,
// loses 0 or 1 heat, and may drift one step to the left.
void spreadFire(int pixelIndex) {
    int belowIndex = pixelIndex + FIRE_WIDTH;

    // The bottom row has nothing below it, so skip it
    if (belowIndex >= FIRE_WIDTH * FIRE_HEIGHT) {
        return;
    }

    int randomLoss = GetRandomValue(0, 1);
    int newHeat = fire[belowIndex] - randomLoss;

    // Heat can't go below zero
    if (newHeat < 0) {
        newHeat = 0;
    }

    // Moving left by "randomLoss" makes the flames wobble sideways
    int targetIndex = pixelIndex - randomLoss;
    if (targetIndex >= 0) {
        fire[targetIndex] = newHeat;
    }
}

// Update every pixel in the grid
void updateFire() {
    for (int column = 0; column < FIRE_WIDTH; column++) {
        for (int row = 0; row < FIRE_HEIGHT; row++) {
            int pixelIndex = column + FIRE_WIDTH * row;
            spreadFire(pixelIndex);
        }
    }
}

// Make the bottom row hotter (random amount per pixel, up to MAX_HEAT)
void increaseHeat() {
    for (int column = 0; column < FIRE_WIDTH; column++) {
        int index = bottomRowStart() + column;
        fire[index] = fire[index] + GetRandomValue(0, 14);

        if (fire[index] > MAX_HEAT) {
            fire[index] = MAX_HEAT;
        }
    }
}

// Make the bottom row cooler (random amount per pixel, down to 0)
void decreaseHeat() {
    for (int column = 0; column < FIRE_WIDTH; column++) {
        int index = bottomRowStart() + column;
        fire[index] = fire[index] - GetRandomValue(0, 14);

        if (fire[index] < 0) {
            fire[index] = 0;
        }
    }
}

// ---------- Drawing ----------

// Draw every fire pixel as a small colored square
void drawFire() {
    for (int row = 0; row < FIRE_HEIGHT; row++) {
        for (int column = 0; column < FIRE_WIDTH; column++) {
            int heat = fire[column + FIRE_WIDTH * row];
            Color color = getColor(heat);

            DrawRectangle(column * PIXEL_SIZE, row * PIXEL_SIZE, PIXEL_SIZE, PIXEL_SIZE, color);
        }
    }
}

// ---------- Input ----------

void handleInput() {
    bool hasGamepad = IsGamepadAvailable(0);

    if (IsKeyPressed(KEY_UP) || (hasGamepad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_UP))) {
        increaseHeat();
    }
    if (IsKeyPressed(KEY_DOWN) || (hasGamepad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        decreaseHeat();
    }
    if (IsKeyPressed(KEY_RIGHT) || (hasGamepad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT))) {
        currentPalette = (currentPalette + 1) % 3;
    }
    if (IsKeyPressed(KEY_LEFT) || (hasGamepad && IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_LEFT))) {
        currentPalette = (currentPalette + 2) % 3;
    }
}

// ---------- Main program ----------
int main() {
    InitWindow(FIRE_WIDTH * PIXEL_SIZE, FIRE_HEIGHT * PIXEL_SIZE, "Doom Fire Effect");
    SetTargetFPS(60);
    createFire();
    lightBottomRow();

    // Game loop: runs 60 times per second until the window is closed
    while (!WindowShouldClose()) {
        handleInput();
        updateFire();

        BeginDrawing();
        ClearBackground(BLACK);

        drawFire();

        // Show the controls and the current palette name
        std::string text = "UP/DOWN: Intensity | LEFT/RIGHT: Palette [" + getPaletteName() + "]";
        DrawText(text.c_str(), 20, 20, 20, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
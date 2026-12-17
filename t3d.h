#pragma  once

#include <cstdint>
#include <sys/types.h>

struct HSV
{
    float Hue        = 0.f;
    float Saturation = 0.f;
    float Value      = 0.f;
};
struct Color
{
    uint8_t r = 0;
    uint8_t g = 0;
    uint8_t b = 0;
    uint8_t q = 0;
};
struct Point3D
{
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;
};
struct Point
{
    float x = 0.f;
    float y = 0.f;
};

HSV ColorToHSV(Color color);
Color HSVToColor(HSV hsv);
void InitCanvas(int width, int height);
void SetColor(Color color);
void SetBackgroundColor(Color color);
void ResetColor();
void ClearBackground();
void MoveCursorUp(int amount);
void MoveCursorDown(int amount);
void MoveCursorForward(int amount);
void MoveCursorBack(int amount);
void MoveCursorTo(int line, int column);
void MoveCursorToRelative(int line, int column);
void DrawAt(int x, int y, char character);
void DrawLine(int sx, int sy, int fx, int fy, char character);
void HideCursor();
void ShowCursor();

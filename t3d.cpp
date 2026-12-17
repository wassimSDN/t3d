// C++ include
#include <iostream>

// C includes
#include <cmath>

#include "t3d.h"

HSV ColorToHSV(Color color)
{
	float rNorm = (float)color.r / 255.f;
	float gNorm = (float)color.g / 255.f;
	float bNorm = (float)color.b / 255.f;

	float Max = std::max<float>(std::max<float>(rNorm, gNorm), bNorm);
	float Min = std::min<float>(std::min<float>(rNorm, gNorm), bNorm);

	float Value = Max;
	float Saturation = 0.f;
	if (Value > 0.f)
	{
		Saturation = (Max - Min) / Max;
	}
	float Hue = 0.f;
	if (Max == rNorm)
	{
		Hue = 60.f * ( 0.f + (gNorm  - bNorm) / (Max - Min));
	}
	else if (Max == gNorm)
	{
		Hue = 60.f * (2.f + (bNorm - rNorm) / (Max - Min));
	}
	else if (Max == bNorm)
	{
		Hue = 60.f * (4.f + (rNorm - gNorm) / (Max - Min));
	}

	if (Hue < 0.f)
	{
		Hue += 360.f;
	}

	return { Hue, Saturation, Value };
}
Color HSVToColor(HSV hsv)
	{
		if (hsv.Hue > 360.f)
		{
			hsv.Hue = std::fmod(hsv.Hue, 360.f);
		}

		float Chroma = hsv.Saturation * hsv.Value;
		float x = Chroma * (1.f - std::fabs(std::fmod((hsv.Hue / 60.f), 2.f) - 1.f));

		//to keep it short
		struct float4
		{
			float x, y, z;
		};
		float4 Temp = { 0.f };
		float y = 0.f, z = 0.f, w = 0.f;
		if		(hsv.Hue >= 0.f	  && hsv.Hue < 60.f)    Temp = { Chroma, x, 0.f };
		else if (hsv.Hue >= 60.f  && hsv.Hue < 120.f)   Temp = { x, Chroma, 0.f };
		else if (hsv.Hue >= 120.f && hsv.Hue < 180.f)   Temp = { 0.f, Chroma, x };
		else if (hsv.Hue >= 180.f && hsv.Hue < 240.f)   Temp = { 0.f, x, Chroma };
		else if (hsv.Hue >= 240.f && hsv.Hue < 300.f)   Temp = { x, 0.f, Chroma };
		else											Temp = { Chroma, 0.f, x };

		float m = hsv.Value - Chroma;
		Color Result = { 0, 0, 0, 255 };
		Result.r = (uint8_t)((Temp.x + m) * 255.f);
		Result.g = (uint8_t)((Temp.y + m) * 255.f);
		Result.b = (uint8_t)((Temp.z + m) * 255.f);

		return Result;
};



//  sauce: https://stackoverflow.com/questions/4842424/list-of-ansi-color-escape-sequences
int CursorX      = 0;
int CursorY      = 0;
int CanvasWidth  = 0;
int CanvasHeight = 0;
void InitCanvas(int width, int height)
{
    for(int j = 0; j < height; j++)
    {
        for(int i = 0; i < width; i++)
        {
            std::cout << ' ';
        }
        std::cout << '\n';
    }

    CanvasWidth  = width;
    CanvasHeight = height;

    CursorX = width;
    CursorY = height;

    MoveCursorToRelative(0, 0);
}
void SetColor(Color color)
{
    // \033[38;2;<r>;<g>;<b>m - Select RGB foreground color
    std::cout << "\033[38;2;" << (int)color.r << ';' << (int)color.g << ';' << (int)color.b << 'm';
    std::cout.flush();
}
void ResetColor()
{
    // \033[39m\033[49m - Reset color
    std::cout << "\033[39m\033[49m";
    std::cout.flush();
}
void ClearBackground()
{
    MoveCursorToRelative(0, 0);
    for(int i = 0; i <= CanvasHeight; i++)
    {
        for (int j = 0; j <= CanvasWidth; j++)
        {
            std::cout << ' ';
        }
        std::cout << '\n';
    }
    CursorX = CanvasWidth + 1;
    CursorY = CanvasHeight + 1;
    MoveCursorToRelative(0, 0);
}
void SetBackgroundColor(Color color)
{
    // \033[48;2;<r>;<g>;<b>m - Select RGB foreground color
    std::cout << "\033[48;2;" << (int)color.r << ';' << (int)color.g << ';' << (int)color.b << 'm';
    std::cout.flush();
}
void MoveCursorUp(int amount)
{
    if(CursorY - amount<= 0)
    {
        amount = CursorY;
    }
    if (amount == 0)
    {
        return;
    }
    CursorY -= amount;

    // \033[<N>A - Move the cursor up N lines
    std::cout << "\033[" << amount << 'A';
    std::cout.flush();
}
void MoveCursorDown(int amount)
{
    if(CursorY + amount>= CanvasHeight)
    {
        amount = CanvasHeight - CursorY;
    }
    CursorY += amount;

    // \033[<N>B - Move the cursor down N lines
    std::cout << "\033[" << amount << 'B';
    std::cout.flush();
}
void MoveCursorForward(int amount)
{
    if(CursorX + amount >= CanvasWidth)
    {
        amount = CanvasWidth - CursorX;
    }
    CursorX += amount;

    // \033[<N>C - Move the cursor forward N columns
    std::cout << "\033[" << amount << 'C';
    std::cout.flush();
}
void MoveCursorBack(int amount)
{
    if(CursorX - amount <= 0)
    {
        amount = CursorX;
    }
    if (amount == 0)
    {
        return;
    }
    CursorX -= amount;

    // \033[<N>D - Move the cursor backward N columns
    std::cout << "\033[" << amount << 'D';
    std::cout.flush();
}
void MoveCursorTo(int line, int column)
{
    // \033[<L>;<C>H - Put the cursor at line L and column C
    std::cout << "\033[" << line << ';' << column << 'H';
    std::cout.flush();
}
void MoveCursorToRelative(int line, int column)
{
    if(line < CursorX)
    {
        MoveCursorBack(CursorX - line);
    }
    else if (line > CursorX)
    {
        MoveCursorForward(line - CursorX);
    }

    if(column < CursorY)
    {
        MoveCursorUp(CursorY - column);
    }
    else if (column > CursorY)
    {
        MoveCursorDown(column - CursorY);
    }
}
void DrawAt(int x, int y, char character)
{
    if(x < 0 || x > CanvasWidth ||
       y < 0 || y > CanvasHeight)
    {
        return;
    }

    if (character == '\n')
    {
        return;
    }

    MoveCursorToRelative(x, y);
    std::cout << character;
    std::cout.flush();

    CursorX++;
}

void DrawLine(int sx, int sy, int fx, int fy, char character)
{
    float dx = (float)(fx - sx);
    float dy = (float)(fy - sy);

    //normalize
    float length = sqrtf(dx*dx + dy*dy);
    dx /= length;
    dy /= length;

    float x = sx, y = sy;
    while(true)
    {
        //check distance
        float dx2 = fx - x;
        float dy2 = fy - y;
        float distance = sqrtf(dx2*dx2 + dy2*dy2);
        if(distance <= 1.f)
        {
           return;
        }

        DrawAt((int)x, (int)y, character);

        x += dx;
        y += dy;
    }
}

// sauce: https://stackoverflow.com/questions/30126490/how-to-hide-console-cursor-in-c
void HideCursor()
{
    std::cout << "\e[?25l";
    std::cout.flush();
}
void ShowCursor()
{
    std::cout << "\e[?25h";
    std::cout.flush();
}

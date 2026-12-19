
#include "raylib.h"
#include <string>
using namespace std;

// Window settings
const int SCREEN_WIDTH = 1100;
const int SCREEN_HEIGHT = 760;

// Grid settings
const int GRID_SIZE = 24;
const int CELL_SIZE = 18;

// Artwork title and theme
string artworkTitle = "ANUSHA'S BUTTERFLY GALLERY";
string artworkTheme = "Pastel Butterfly - Dreams in Color";

// Pixel art array
// 0 = Background, 1 = Dark, 2 = Cream, 3 = Orange
// 4 = Pink, 5 = Cyan, 6 = Gold, 7 = Brown, 8 = Grey



int artwork[24][24] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,1,1,1,0,0,0,0,0,0,0,0,0,0,0,1,1,1,0,0,0,0},
    {0,0,1,2,3,3,1,1,1,0,0,0,0,0,0,1,1,2,3,3,1,0,0,0},
    {0,1,2,2,3,6,2,2,2,1,0,0,0,0,1,6,2,2,3,3,6,1,0,0},
    {0,1,2,2,6,3,2,2,2,6,1,0,0,1,6,2,2,2,3,6,2,1,0,0},
    {0,1,4,6,3,3,4,4,6,4,7,1,1,7,4,4,4,4,6,3,4,1,0,0},
    {0,1,6,4,3,3,4,6,4,4,7,7,7,7,4,4,4,6,3,3,4,1,0,0},
    {0,1,4,4,3,3,6,4,4,4,1,7,7,7,4,4,6,4,3,3,4,1,0,0},
    {0,0,1,4,3,3,8,4,4,1,0,1,5,5,8,4,4,4,8,3,1,0,0,0},
    {0,0,0,1,3,8,4,4,4,1,0,1,7,7,4,4,4,8,3,1,0,0,0,0},
    {0,0,0,0,1,3,4,4,8,1,0,1,7,7,4,4,8,4,1,0,0,0,0},
    {0,0,0,1,3,3,4,8,4,1,0,1,7,7,4,8,4,4,3,1,0,0,0},
    {0,0,1,4,3,3,8,4,4,1,0,1,5,5,8,4,4,4,8,3,1,0,0,0},
    {0,0,1,4,3,8,4,4,4,8,1,7,7,7,4,4,4,8,3,3,1,0,0,0},
    {0,0,1,2,8,3,2,2,8,2,7,7,7,7,2,2,8,2,3,3,1,0,0,0},
    {0,0,0,1,3,3,2,8,2,2,1,1,1,7,2,8,2,2,3,1,0,0,0,0},
    {0,0,0,1,3,3,8,2,2,1,0,0,0,1,8,2,2,2,8,1,0,0,0,0},
    {0,0,0,0,1,1,2,2,1,0,0,0,0,0,1,2,2,1,1,0,0,0,0,0},
    {0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

// Color names
string colorNames[9] = {
    "Night Navy",
    "Dark Outline",
    "Lavender",
    "Pastel Pink",
    "Turquoise",
    "Golden Yellow",
    "Sky Blue",
    "Soft Cream",
    "Mint Green"
};

// Color mapper using switch

Color getPixelColor(int code)
{
    switch(code)
    {
        case 0: return Color{18, 22, 38, 255};    
        case 1: return Color{40, 35, 65, 255};    
        case 2: return Color{190, 155, 245, 255}; 
        case 3: return Color{255, 145, 190, 255};
        case 4: return Color{75, 210, 195, 255};  
        case 5: return Color{255, 210, 100, 255}; 
        case 6: return Color{110, 175, 255, 255}; 
        case 7: return Color{255, 235, 210, 255}; 
        case 8: return Color{140, 220, 165, 255}; 
        default: return BLACK;
    }
}


int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT,
               "Anusha Hussain - Pixel Art Gallery");

    SetTargetFPS(60);

    // Color counting array
    int colorCounts[9] = {0};

    // Count pixels dynamically
    for(int row = 0; row < GRID_SIZE; row++)
    {
        for(int col = 0; col < GRID_SIZE; col++)
        {
            int code = artwork[row][col];
            colorCounts[code]++;
        }
    }

    // Calculate summary statistics
    int totalCells = GRID_SIZE * GRID_SIZE;
    int artworkPixels = totalCells - colorCounts[0];

    int colorsUsed = 0;

    for(int i = 1; i < 9; i++)
    {
        if(colorCounts[i] > 0)
        {
            colorsUsed++;
        }
    }

    // Canvas position
    int canvasX = 90;
    int canvasY = 205;

    while(!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Color{12, 16, 29, 255});

        // 1. OUTER FRAME
        DrawRectangleLinesEx(
            Rectangle{20, 20, 1060, 720}, 3, GOLD);

        // 2. HEADER BOX
        DrawRectangle(45, 45, 1010, 105,
                      Color{29, 36, 57, 255});

        DrawRectangleLines(45, 45, 1010, 105,
                          Color{95, 135, 180, 255});

        DrawText(artworkTitle.c_str(), 70, 65,
                 30, RAYWHITE);

        DrawText(artworkTheme.c_str(), 72, 108,
                 17, SKYBLUE);

        // 3. PIXEL ART CANVAS BOX
        DrawRectangle(45, 170, 520, 485,
                      Color{29, 36, 57, 255});

        DrawRectangleLines(45, 170, 520, 485,
                          SKYBLUE);

        DrawText("PIXEL ART CANVAS", 190, 180,
                 20, RAYWHITE);

        // Draw grid using nested loops
        for(int row = 0; row < GRID_SIZE; row++)
        {
            for(int col = 0; col < GRID_SIZE; col++)
            {
                int x = canvasX + col * CELL_SIZE;
                int y = canvasY + row * CELL_SIZE;

                Color pixelColor =
                    getPixelColor(artwork[row][col]);

                DrawRectangle(x, y, CELL_SIZE, CELL_SIZE,
                              pixelColor);

                DrawRectangleLines(x, y, CELL_SIZE,
                                   CELL_SIZE,
                                   Color{65, 75, 100, 255});
            }
        }

        // 4. COLOR LEGEND AND STATISTICS BOX
        DrawRectangle(590, 170, 465, 485,
                      Color{29, 36, 57, 255});

        DrawRectangleLines(590, 170, 465, 485,
                          SKYBLUE);

        DrawText("COLOR LEGEND & STATS",
                 620, 185, 21, RAYWHITE);

        // Display colors and pixel counts
        for(int i = 0; i < 9; i++)
        {
            int y = 225 + i * 32;

            DrawRectangle(620, y, 23, 23,
                          getPixelColor(i));

            DrawRectangleLines(620, y, 23, 23,
                               RAYWHITE);

            DrawText(colorNames[i].c_str(),
                     660, y + 3, 17, RAYWHITE);

            DrawText(TextFormat("%d px", colorCounts[i]),
                     950, y + 3, 17, SKYBLUE);
        }

        // Summary statistics
        DrawLine(615, 520, 1030, 520,
                 Color{100, 120, 150, 255});

        DrawText(TextFormat("Total Cells: %d", totalCells),
                 620, 535, 18, GOLD);

        DrawText(TextFormat("Artwork Pixels: %d",
                            artworkPixels),
                 620, 565, 18, GOLD);

        DrawText(TextFormat("Colors Used: %d", colorsUsed),
                 620, 595, 18, GOLD);

        // 5. FOOTER BOX
        DrawRectangle(45, 675, 1010, 45,
                      Color{29, 36, 57, 255});

        DrawRectangleLines(45, 675, 1010, 45,
                          SKYBLUE);

        DrawText("Student: Anusha Hussain",
                 60, 689, 16, RAYWHITE);

        DrawText("Roll No: 260201108",
                 370, 689, 16, RAYWHITE);

        DrawText("Section: CS-07A",
                 650, 689, 16, RAYWHITE);

        DrawText("PF GUI CARD",
                 900, 689, 16, GOLD);

        EndDrawing();
    
    if(IsKeyPressed(KEY_S))
{
    TakeScreenshot("output.png");
}
    }

    CloseWindow();

    return 0;
}


/**
 * @file main.cpp
 * @brief Starfield Implementation
 *
 * Controls:
 *  - SPACE: Pause/Resume simulation
 *
 * @date 2026
 */

// g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs
// -static -std=c++17

#define OLC_PGE_APPLICATION
#include <cstdint>

#include "../../commonlib/olcPixelGameEngine.h"

constexpr int32_t SCREEN_WIDTH = 128;
constexpr int32_t SCREEN_HEIGHT = 128;

constexpr int32_t NUM_STARS = 100;

class Example : public olc::PixelGameEngine
{
  public:
    Example()
    {
      sAppName = "Starfield";
    }

  private:
    struct Star
    {
        float x{};
        float y{};
        float z{};
    };

    Star star[NUM_STARS];

  public:
    // Called once at the start, so create things here
    bool OnUserCreate() override
    {
      // initialize array os stars

      for (int i = 0; i < NUM_STARS; i++)
      {
        star[i].x = rand() % SCREEN_WIDTH;
        star[i].y = rand() % SCREEN_HEIGHT;
        star[i].z = rand() % SCREEN_WIDTH;
      }

      return true;
    }

    // Called once per frame
    bool OnUserUpdate(float fElapsedTime) override
    {
      // clear screen / background
      Clear(olc::VERY_DARK_BLUE);

      // Draw stars ----------------------------------------------------------------------------
      for (int i = 0; i < NUM_STARS; i++)
      {
        // draw the star if it's within the screen bounds
        if (star[i].x >= 0 && star[i].x < SCREEN_WIDTH && star[i].y >= 0 &&
            star[i].y < SCREEN_HEIGHT)
        {
          Draw(star[i].x, star[i].y, olc::WHITE);
        }
      }

      return true;
    }
};

int main()
{
  Example demo;
  // construct screen
  if (demo.Construct(SCREEN_WIDTH, SCREEN_HEIGHT, 4, 4))
  {
    demo.Start();
  }

  return 0;
}

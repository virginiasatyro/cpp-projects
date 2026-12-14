/**
 * @file main.cpp
 * @brief Starfield Implementation
 *
 * @date 2026
 */

// g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs
// -static -std=c++17

#define OLC_PGE_APPLICATION
#include <algorithm>
#include <cstdint>
#include <random>

#include "../../../commonlib/olcPixelGameEngine.h"

constexpr int32_t SCREEN_WIDTH = 512;  // 128;
constexpr int32_t SCREEN_HEIGHT = SCREEN_WIDTH;

constexpr int32_t NUM_STARS = 6000;

class Example : public olc::PixelGameEngine
{
  private:
    struct Star
    {
        float x{};
        float y{};
        float z{};
        float pz{};
    };

    Star star[NUM_STARS];

    // Random number generator
    std::mt19937 rng{std::random_device{}()};

    std::uniform_real_distribution<float> randomX{-SCREEN_WIDTH, SCREEN_WIDTH};

    std::uniform_real_distribution<float> randomY{-SCREEN_HEIGHT, SCREEN_HEIGHT};

    std::uniform_real_distribution<float> randomZ{1.0f, SCREEN_WIDTH};

    void UpdateStars(float fElapsedTime, float starSpeed)
    {
      for (int i = 0; i < NUM_STARS; i++)
      {
        star[i].pz = star[i].z;
        star[i].z -= starSpeed * fElapsedTime;

        if (star[i].z < 1.0f)
        {
          star[i].x = randomX(rng);
          star[i].y = randomY(rng);
          // star[i].z = SCREEN_WIDTH;
          star[i].z = randomZ(rng);
          star[i].pz = star[i].z;
        }
      }
    }

    auto lerpColor(olc::Pixel a, olc::Pixel b, float z)
    {
      float depth = z / SCREEN_WIDTH;
      float t = std::clamp(depth, 0.0f, 1.0f);

      return olc::Pixel(a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t);
    }

    olc::Pixel getStarColor(float z)
    {
      float depth = std::clamp(z / SCREEN_WIDTH, 0.0f, 1.0f);

      olc::Pixel color;

      // Blue -> Light Blue
      if (depth >= 0.65f)
      {
        float t = (depth - 0.65f) / 0.35f;

        color = lerpColor(olc::Pixel(102, 169, 255), olc::Pixel(30, 45, 160), t);
      }
      // Light Blue -> White
      else if (depth >= 0.40f)
      {
        float t = (0.65f - depth) / 0.25f;

        color = lerpColor(olc::WHITE, olc::Pixel(102, 169, 255), t);
      }
      // White -> Orange
      else if (depth >= 0.15f)
      {
        float t = (0.40f - depth) / 0.25f;

        color = lerpColor(olc::Pixel(255, 255, 255), olc::Pixel(255, 140, 32), t);
      }
      // Orange -> Red
      else
      {
        float t = (0.15f - depth) / 0.15f;

        color = lerpColor(olc::Pixel(255, 140, 32), olc::Pixel(215, 25, 32), t);
      }

      // Brightness based on distance
      float intensity = std::clamp(1.0f - depth * 0.65f, 0.0f, 1.0f);

      return olc::Pixel(static_cast<uint8_t>(color.r * intensity),
                        static_cast<uint8_t>(color.g * intensity),
                        static_cast<uint8_t>(color.b * intensity));
    }

    void DrawStars()
    {
      for (int i = 0; i < NUM_STARS; i++)
      {
        // current position
        float sx = (star[i].x / star[i].z) * SCREEN_WIDTH + SCREEN_WIDTH / 2.0f;
        float sy = (star[i].y / star[i].z) * SCREEN_HEIGHT + SCREEN_HEIGHT / 2.0f;

        // star radius
        float depth = star[i].z / SCREEN_WIDTH;
        float r = 5.0f * std::pow(1.0f - depth, 1.5f);

        // previous position
        float px = (star[i].x / star[i].pz) * SCREEN_WIDTH + SCREEN_WIDTH / 2.0f;
        float py = (star[i].y / star[i].pz) * SCREEN_HEIGHT + SCREEN_HEIGHT / 2.0f;

        // Draw movement trail
        DrawLine(static_cast<int32_t>(px), static_cast<int32_t>(py), static_cast<int32_t>(sx),
                 static_cast<int32_t>(sy), getStarColor(star[i].z));

        // Draw star
        int radius = std::max(1, static_cast<int>(std::ceil(r / 2.0f)));
        FillCircle(static_cast<int32_t>(sx), static_cast<int32_t>(sy), radius,
                   getStarColor(star[i].z));
      }
    }

    auto updateInputSpeed()
    {
      // change speed acording to mouse X position
      float newSpeed = 50.0f;
      if (GetMouseX() >= 0 && GetMouseX() < SCREEN_WIDTH)
      {
        float speedFactor = static_cast<float>(GetMouseX()) / SCREEN_WIDTH;
        newSpeed = 50.0f + speedFactor * 350.0f;  // Speed range from 50 to 400
      }
      return newSpeed;
    }

  public:
    Example()
    {
      sAppName = "Starfield";
    }

    // Called once at the start, so create things here
    bool OnUserCreate() override
    {
      // initialize array os stars
      for (int i = 0; i < NUM_STARS; i++)
      {
        star[i].x = randomX(rng);
        star[i].y = randomY(rng);
        star[i].z = randomZ(rng);
        star[i].pz = star[i].z;
      }

      return true;
    }

    // Called once per frame
    bool OnUserUpdate(float fElapsedTime) override
    {
      // clear screen / background
      Clear(olc::BLACK);

      auto starSpeed = updateInputSpeed();

      UpdateStars(fElapsedTime, starSpeed);

      DrawStars();

      return true;
    }
};

int main()
{
  Example demo;
  // construct screen
  if (demo.Construct(SCREEN_WIDTH, SCREEN_HEIGHT, 1, 1))
  {
    demo.Start();
  }

  return 0;
}

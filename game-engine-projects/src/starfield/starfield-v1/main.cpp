/**
 * @file main.cpp
 * @brief Starfield Implementation
 *
 * @date 2026
 */

// g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs
// -static -std=c++17

#define OLC_PGE_APPLICATION
#include <cstdint>
#include <random>

#include "../../../commonlib/olcPixelGameEngine.h"

constexpr int32_t SCREEN_WIDTH = 512;  // 128;
constexpr int32_t SCREEN_HEIGHT = SCREEN_WIDTH;

constexpr int32_t NUM_STARS = 2500;
constexpr float STAR_SPEED = 450.0f;  // 40.0f;  // ~40/s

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

    void UpdateStars(float fElapsedTime)
    {
      for (int i = 0; i < NUM_STARS; i++)
      {
        star[i].pz = star[i].z;
        star[i].z -= STAR_SPEED * fElapsedTime;

        if (star[i].z < 1.0f)
        {
          star[i].x = randomX(rng);
          star[i].y = randomY(rng);
          star[i].z = SCREEN_WIDTH;
          star[i].pz = star[i].z;
        }
      }
    }

    auto starColor(float z)
    {
      // Simple color gradient based on star depth
      float intensity = std::max(0.0f, 1.0f - z / SCREEN_WIDTH);
      return olc::Pixel(static_cast<uint8_t>(255 * intensity),
                        static_cast<uint8_t>(255 * intensity),
                        static_cast<uint8_t>(255 * intensity));
    }

    void DrawStars()
    {
      for (int i = 0; i < NUM_STARS; i++)
      {
        // current position
        float sx = (star[i].x / star[i].z) * SCREEN_WIDTH + SCREEN_WIDTH / 2.0f;
        float sy = (star[i].y / star[i].z) * SCREEN_HEIGHT + SCREEN_HEIGHT / 2.0f;

        // star radius
        float r = 4.0f * (1.0f - star[i].z / SCREEN_WIDTH);

        // previous position
        float px = (star[i].x / star[i].pz) * SCREEN_WIDTH + SCREEN_WIDTH / 2.0f;
        float py = (star[i].y / star[i].pz) * SCREEN_HEIGHT + SCREEN_HEIGHT / 2.0f;

        // Draw movement trail
        DrawLine(static_cast<int32_t>(px), static_cast<int32_t>(py), static_cast<int32_t>(sx),
                 static_cast<int32_t>(sy), starColor(star[i].z));

        // Draw star
        int radius = std::max(1, static_cast<int>(std::ceil(r / 2.0f)));
        FillCircle(static_cast<int32_t>(sx), static_cast<int32_t>(sy), radius,
                   starColor(star[i].z));
      }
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

      UpdateStars(fElapsedTime);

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

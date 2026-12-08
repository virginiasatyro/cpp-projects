#define OLC_PGE_APPLICATION
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

#include "../../commonlib/olcPixelGameEngine.h"

// g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs
// -static -std=c++17

constexpr float pi = 3.14159f;
constexpr int N_BUBBLES = 24;
constexpr float BUBBLE_MAX_START_SPEED = 20.0f;
constexpr float BUBBLE_MAX_SPEED = 100.0f;
constexpr float BUBBLE_RANDOM_ACCELERATION = 4.0f;
constexpr float BUBBLE_DRAG = 0.18f;

struct Bubble
{
    float px;
    float py;  // position
    float vx;
    float vy;  // velocity
    float ax;
    float ay;  // acceleration
    float radius;
    float mass;
    olc::Pixel color;

    int id;
};

class Bubbles : public olc::PixelGameEngine
{
  public:
    Bubbles()
    {
      sAppName = "Bubbles Lock Screen";
    }

  private:
    std::vector<std::pair<float, float>> modelBubble;
    std::vector<Bubble> vecBubbles;

    Bubble *selectedBubble = nullptr;

    float RandomFloat(float min, float max)
    {
      return min + (max - min) * ((float)rand() / (float)RAND_MAX);
    }

    olc::Pixel RandomBubbleColor()
    {
      static const olc::Pixel palette[] = {
          olc::Pixel(0, 188, 212),  olc::Pixel(33, 150, 243), olc::Pixel(63, 81, 181),
          olc::Pixel(156, 39, 176), olc::Pixel(233, 30, 99),  olc::Pixel(255, 193, 7),
          olc::Pixel(76, 175, 80),  olc::Pixel(255, 87, 34),  olc::Pixel(0, 230, 118),
          olc::Pixel(64, 196, 255),
      };

      return palette[rand() % (sizeof(palette) / sizeof(palette[0]))];
    }

    void addBubble(float x, float y, float r = 5.0f)
    {
      Bubble c;
      c.px = x;
      c.py = y;
      c.vx = RandomFloat(-BUBBLE_MAX_START_SPEED, BUBBLE_MAX_START_SPEED);
      c.vy = RandomFloat(-BUBBLE_MAX_START_SPEED, BUBBLE_MAX_START_SPEED);
      c.ax = 0;
      c.ay = 0;
      c.radius = r * 2.5f;
      c.mass = r * 10.0f;
      c.color = RandomBubbleColor();

      c.id = vecBubbles.size();
      vecBubbles.emplace_back(c);
    }

  public:
    bool OnUserCreate() override
    {
      // Called once at the start, so create things here
      srand((unsigned int)time(nullptr));

      // Define bubble model
      modelBubble.push_back({0.0f, 0.0f});
      int points = 20;
      for (int i = 0; i < points; i++)
      {
        modelBubble.push_back(
            {cosf(1 / (float)(points - 1) * 2.0 * pi), (float)(points - 1) * 2.0f * pi});
      }

      // adding bubbles in random locations
      for (int i = 0; i < N_BUBBLES; i++)
      {
        addBubble(rand() % ScreenWidth(), rand() % ScreenHeight(), rand() % 10 + 5);
      }

      return true;
    }

    bool OnUserUpdate(float fElapsedTime) override
    {
      // called once per frame

      auto doBubblesOverlap = [](float x1, float y1, float r1, float x2, float y2, float r2)
      { return fabs((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)) <= (r1 + r2) * (r1 + r2); };

      auto isPointInBubble = [](float x1, float y1, float r1, float px, float py)
      { return fabs((x1 - px) * (x1 - px)) + ((y1 - py) * (y1 - py)) < (r1 * r1); };

      // INPUT
      // ===========================================================================================================================

      // interect with the bubbles using mouse
      if (GetMouse(olc::Mouse::LEFT).bPressed || GetMouse(olc::Mouse::RIGHT).bPressed)
      {
        selectedBubble = nullptr;
        for (auto &bubble : vecBubbles)
        {
          if (isPointInBubble(bubble.px, bubble.py, bubble.radius, GetMouseX(), GetMouseY()))
          {
            selectedBubble = &bubble;  // select the bubble
            break;
          }
        }
      }

      if (GetMouse(olc::Mouse::LEFT).bHeld)
      {
        if (selectedBubble != nullptr)
        {
          selectedBubble->px = GetMouseX();
          selectedBubble->py = GetMouseY();
        }
      }

      if (GetMouse(olc::Mouse::LEFT).bReleased)
      {
        selectedBubble = nullptr;
      }

      if (GetMouse(olc::Mouse::RIGHT).bReleased)
      {
        if (selectedBubble != nullptr)
        {
          // apply velocity
          selectedBubble->vx = 5.0f * ((selectedBubble->px) - (float)GetMouseX());
          selectedBubble->vy = 5.0f * ((selectedBubble->py) - (float)GetMouseY());
        }
        selectedBubble = nullptr;
      }

      std::vector<std::pair<Bubble *, Bubble *>> vecCollidingPairs;

      // Update bubbles positions
      for (auto &bubble : vecBubbles)
      {
        if (&bubble == selectedBubble)
        {
          bubble.vx = 0.0f;
          bubble.vy = 0.0f;
          bubble.ax = 0.0f;
          bubble.ay = 0.0f;
          continue;
        }

        bubble.ax = RandomFloat(-BUBBLE_RANDOM_ACCELERATION, BUBBLE_RANDOM_ACCELERATION) -
                    bubble.vx * BUBBLE_DRAG;
        bubble.ay = RandomFloat(-BUBBLE_RANDOM_ACCELERATION, BUBBLE_RANDOM_ACCELERATION) -
                    bubble.vy * BUBBLE_DRAG;
        bubble.vx += bubble.ax * fElapsedTime;
        bubble.vy += bubble.ay * fElapsedTime;

        float speed = sqrtf(bubble.vx * bubble.vx + bubble.vy * bubble.vy);
        if (speed > BUBBLE_MAX_SPEED)
        {
          bubble.vx = (bubble.vx / speed) * BUBBLE_MAX_SPEED;
          bubble.vy = (bubble.vy / speed) * BUBBLE_MAX_SPEED;
        }

        bubble.px += bubble.vx * fElapsedTime;
        bubble.py += bubble.vy * fElapsedTime;

        // bubble rotate
        if (bubble.px < 0)
        {
          bubble.px += (float)ScreenWidth();
        }
        if (bubble.px >= ScreenWidth())
        {
          bubble.px -= (float)ScreenWidth();
        }
        if (bubble.py < 0)
        {
          bubble.py += (float)ScreenHeight();
        }
        if (bubble.py >= ScreenHeight())
        {
          bubble.py -= (float)ScreenHeight();
        }

        if (fabs(bubble.vx * bubble.vx + bubble.vy * bubble.vy) < 0.01f)  // stop is had coded
        {
          bubble.vx = 0;
          bubble.vy = 0;
        }
      }

      //  ===========================================================================================================================

      for (auto &bubble : vecBubbles)  // teste every bubble
      {
        for (auto &target : vecBubbles)  // teste against a target bubble
        {
          // do not test the bubble against itself
          if (bubble.id != target.id)
          {
            if (doBubblesOverlap(bubble.px, bubble.py, bubble.radius, target.px, target.py,
                                 target.radius))
            {
              // collision occured
              vecCollidingPairs.push_back({&bubble, &target});

              // distance between bubble centers
              float distance = sqrtf((bubble.px - target.px) * (bubble.px - target.px) +
                                     (bubble.py - target.py) * (bubble.py - target.py));

              float overlap = 0.5f * (distance - bubble.radius - target.radius);

              // displace current ball
              bubble.px -= overlap * (bubble.px - target.px) / distance;
              bubble.py -= overlap * (bubble.py - target.py) / distance;

              // displace target ball
              target.px += overlap * (bubble.px - target.px) / distance;
              target.py += overlap * (bubble.py - target.py) / distance;
            }
          }
        }
      }

      /// work out dynamic collisions
      for (auto c : vecCollidingPairs)
      {
        // the vector contain only the colliding objects
        Bubble *b1 = c.first;
        Bubble *b2 = c.second;

        // distance between bubbles
        float distance =
            sqrtf((b1->px - b2->px) * (b1->px - b2->px) + (b1->py - b2->py) * (b1->py - b2->py));

        // normal
        float nx = (b2->px - b1->px) / distance;
        float ny = (b2->py - b1->py) / distance;

        // tangent (-al response)
        float tx = -ny;
        float ty = nx;

        // dot product tangent
        float dpTan1 = b1->vx * tx + b1->vy * ty;
        float dpTan2 = b2->vx * tx + b2->vy * ty;

        // dot product normal
        float dpNorm1 = b1->vx * nx + b1->vy * ny;
        float dpNorm2 = b2->vx * nx + b2->vy * ny;

        // conservation of momentum in 1D
        float m1 =
            (dpNorm1 * (b1->mass - b2->mass) + 2.0f * b2->mass * dpNorm2) / (b1->mass + b2->mass);
        float m2 =
            (dpNorm2 * (b2->mass - b1->mass) + 2.0f * b1->mass * dpNorm1) / (b1->mass + b2->mass);

        // tangental response + normal response
        b1->vx = tx * dpTan1 + nx * m1;
        b1->vy = ty * dpTan1 + ny * m1;
        b2->vx = tx * dpTan2 + nx * m2;
        b2->vy = ty * dpTan2 + ny * m2;
      }

      // DRAW
      // ===========================================================================================================================

      PixelGameEngine::ConsoleClear();
      Clear(olc::Pixel(5, 12, 24));

      // Draw Bubbles
      for (auto bubble : vecBubbles)
      {
        // FillCircle(bubble.px, bubble.py, bubble.radius, bubble.color);
        DrawCircle(bubble.px, bubble.py, bubble.radius, bubble.color);
        // FillCircle(bubble.px - bubble.radius * 0.35f, bubble.py - bubble.radius * 0.35f,
        //            std::max(1, (int)(bubble.radius * 0.22f)), olc::WHITE);
      }

      return true;
    }  // OnUserUpdate()
};

int main()
{
  Bubbles demo;
  // Construct screen
  // if (demo.Construct(160, 120, 8, 8))
  if (demo.Construct(512, 512, 2, 2))
  {
    demo.Start();
  }
  else
  {
    std::cout << "Error: could not construct the console!" << std::endl;
  }

  return 0;
}

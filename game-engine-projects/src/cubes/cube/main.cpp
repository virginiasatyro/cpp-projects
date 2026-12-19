
#define OLC_PGE_APPLICATION
#include <array>
#include <cmath>

#include "../../commonlib/olcPixelGameEngine.h"

constexpr int32_t SCREEN_WIDTH = 512;
constexpr int32_t SCREEN_HEIGHT = SCREEN_WIDTH;

struct Vec3
{
    float x, y, z;
};

class Cube : public olc::PixelGameEngine
{
  private:
    std::array<Vec3, 8> vertices = {{{-1, -1, -1},
                                     {1, -1, -1},
                                     {1, 1, -1},
                                     {-1, 1, -1},
                                     {-1, -1, 1},
                                     {1, -1, 1},
                                     {1, 1, 1},
                                     {-1, 1, 1}}};

    const std::array<std::pair<int, int>, 12> edges = {{{0, 1},
                                                        {1, 2},
                                                        {2, 3},
                                                        {3, 0},
                                                        {4, 5},
                                                        {5, 6},
                                                        {6, 7},
                                                        {7, 4},
                                                        {0, 4},
                                                        {1, 5},
                                                        {2, 6},
                                                        {3, 7}}};

    float angleX = 0.0f;
    float angleY = 0.0f;

    int lastMouseX = 0;
    int lastMouseY = 0;

    Vec3 RotateX(Vec3 p, float a)
    {
      float c = cosf(a);
      float s = sinf(a);

      return {p.x, p.y * c - p.z * s, p.y * s + p.z * c};
    }

    Vec3 RotateY(Vec3 p, float a)
    {
      float c = cosf(a);
      float s = sinf(a);

      return {p.x * c + p.z * s, p.y, -p.x * s + p.z * c};
    }

    olc::vf2d Project(Vec3 p)
    {
      float focalLength = 300.0f;
      float z = p.z + 5.0f;

      return {ScreenWidth() / 2.0f + focalLength * p.x / z,
              ScreenHeight() / 2.0f - focalLength * p.y / z};
    }

  public:
    Cube()
    {
      sAppName = "3D Cube";
    }

    bool OnUserCreate() override
    {
      return true;
    }

    bool OnUserUpdate(float elapsedTime) override
    {
      Clear(olc::BLACK);

      // Mouse rotation
      if (GetMouse(0).bPressed)
      {
        lastMouseX = GetMouseX();
        lastMouseY = GetMouseY();
      }

      if (GetMouse(0).bHeld)
      {
        angleY += (GetMouseX() - lastMouseX) * 0.01f;
        angleX += (GetMouseY() - lastMouseY) * 0.01f;

        lastMouseX = GetMouseX();
        lastMouseY = GetMouseY();
      }

      // Transform vertices
      std::array<olc::vf2d, 8> projected;

      for (int i = 0; i < vertices.size(); i++)
      {
        Vec3 p = vertices[i];

        p = RotateX(p, angleX);
        p = RotateY(p, angleY);

        projected[i] = Project(p);
      }

      // Draw edges
      for (auto [a, b] : edges)
      {
        DrawLine(projected[a], projected[b], olc::WHITE);
      }

      return true;
    }
};

int main()
{
  Cube cube;

  if (cube.Construct(SCREEN_WIDTH, SCREEN_HEIGHT, 1, 1))
  {
    cube.Start();
  }

  return 0;
}
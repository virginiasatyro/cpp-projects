
#define OLC_PGE_APPLICATION
#include <array>
#include <cmath>

#include "../../../commonlib/olcPixelGameEngine.h"

constexpr int32_t VERTICES = 8;
constexpr int32_t FACES = 6;
constexpr float MIN_SCALE = 0.5f;
constexpr float MAX_SCALE = 3.0f;
constexpr float SCALE_STEP = 0.1f;

// -------------------------
// 3D Vector
// -------------------------

struct Vec3
{
    float x, y, z;
};

// -------------------------
// Cube
// -------------------------

class Cube : public olc::PixelGameEngine
{
  private:
    // Original vertices
    std::array<Vec3, VERTICES> vertices = {{{-1, -1, -1},
                                            {1, -1, -1},
                                            {1, 1, -1},
                                            {-1, 1, -1},
                                            {-1, -1, 1},
                                            {1, -1, 1},
                                            {1, 1, 1},
                                            {-1, 1, 1}}};

    // Cube faces (counter-clockwise, outward normals)
    std::array<std::array<int, 4>, FACES> faces = {{
        {{0, 3, 2, 1}},  // Front
        {{4, 5, 6, 7}},  // Back
        {{0, 4, 7, 3}},  // Left
        {{1, 2, 6, 5}},  // Right
        {{0, 1, 5, 4}},  // Bottom
        {{3, 7, 6, 2}}   // Top
    }};

    float angleX = 0.0f;
    float angleY = 0.0f;
    float scale = 1.0f;

    int lastMouseX = 0;
    int lastMouseY = 0;

    void UpdateScaleFromMouseWheel()
    {
      const int wheelDelta = GetMouseWheel();

      if (wheelDelta > 0)
      {
        scale = scale + SCALE_STEP > MAX_SCALE ? MAX_SCALE : scale + SCALE_STEP;
      }
      else if (wheelDelta < 0)
      {
        scale = scale - SCALE_STEP < MIN_SCALE ? MIN_SCALE : scale - SCALE_STEP;
      }
    }

    // -------------------------
    // Vector operations
    // -------------------------

    Vec3 Subtract(Vec3 a, Vec3 b)
    {
      return {a.x - b.x, a.y - b.y, a.z - b.z};
    }

    Vec3 Cross(Vec3 a, Vec3 b)
    {
      return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
    }

    float Dot(Vec3 a, Vec3 b)
    {
      return a.x * b.x + a.y * b.y + a.z * b.z;
    }

    // -------------------------
    // Rotations
    // -------------------------

    Vec3 RotateX(Vec3 p, float angle)
    {
      float c = cosf(angle);
      float s = sinf(angle);

      return {p.x, p.y * c - p.z * s, p.y * s + p.z * c};
    }

    Vec3 RotateY(Vec3 p, float angle)
    {
      float c = cosf(angle);
      float s = sinf(angle);

      return {p.x * c + p.z * s, p.y, -p.x * s + p.z * c};
    }

    // -------------------------
    // Perspective projection
    // -------------------------

    olc::vf2d Project(Vec3 p)
    {
      float focalLength = 300.0f;

      return {ScreenWidth() / 2.0f + focalLength * p.x / p.z,

              ScreenHeight() / 2.0f - focalLength * p.y / p.z};
    }

    // -------------------------
    // Back-face culling
    // -------------------------

    bool IsFaceVisible(Vec3 a, Vec3 b, Vec3 c, Vec3 center)
    {
      Vec3 edge1 = Subtract(b, a);
      Vec3 edge2 = Subtract(c, a);

      // Face normal
      Vec3 normal = Cross(edge1, edge2);

      // Camera is located at (0, 0, 0)
      Vec3 viewDirection = {-center.x, -center.y, -center.z};

      // Positive dot product means
      // the face is facing the camera.
      return Dot(normal, viewDirection) > 0.0f;
    }

  public:
    Cube()
    {
      sAppName = "3D Cube - Back Face Culling";
    }

    bool OnUserCreate() override
    {
      return true;
    }

    bool OnUserUpdate(float elapsedTime) override
    {
      Clear(olc::BLACK);

      // -------------------------
      // Mouse interaction
      // -------------------------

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

      UpdateScaleFromMouseWheel();

      // -------------------------
      // Transform vertices
      // -------------------------

      std::array<Vec3, VERTICES> transformed;
      std::array<olc::vf2d, VERTICES> projected;

      for (int i = 0; i < VERTICES; i++)
      {
        // Start from original vertex
        Vec3 p = vertices[i];

        p.x *= scale;
        p.y *= scale;
        p.z *= scale;

        // Apply rotations
        p = RotateX(p, angleX);
        p = RotateY(p, angleY);

        // Translate cube away from camera
        p.z += 5.0f;

        transformed[i] = p;

        // Project into 2D
        projected[i] = Project(p);
      }

      // -------------------------
      // Draw visible faces only
      // -------------------------

      for (const auto &face : faces)
      {
        Vec3 a = transformed[face[0]];
        Vec3 b = transformed[face[1]];
        Vec3 c = transformed[face[2]];
        Vec3 d = transformed[face[3]];

        // Calculate face center
        Vec3 center = {(a.x + b.x + c.x + d.x) / 4.0f, (a.y + b.y + c.y + d.y) / 4.0f,
                       (a.z + b.z + c.z + d.z) / 4.0f};

        if (IsFaceVisible(a, b, c, center))
        {
          // Draw the four edges
          for (int i = 0; i < 4; i++)
          {
            int current = face[i];
            int next = face[(i + 1) % 4];

            DrawLine(projected[current], projected[next], olc::WHITE);
          }
        }
      }

      return true;
    }
};

// -------------------------
// Main
// -------------------------

int main()
{
  Cube cube;

  if (cube.Construct(800, 600, 1, 1)) cube.Start();

  return 0;
}

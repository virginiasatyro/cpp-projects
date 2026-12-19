
#define OLC_PGE_APPLICATION
#include <array>
#include <cmath>

#include "../../../commonlib/olcPixelGameEngine.h"

constexpr int32_t VERTICES = 5;
constexpr int32_t FACES = 5;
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
// Pyramid
// -------------------------

class Pyramid : public olc::PixelGameEngine
{
  private:
    struct Face
    {
      std::array<int, 4> vertices;
      int vertexCount;
    };

    // Original vertices
    std::array<Vec3, VERTICES> vertices = {{{0, 1, 0},      // Peak
                                            {-1, -1, -1},   // Bottom left
                                            {1, -1, -1},    // Bottom right
                                            {1, -1, 1},     // Back right
                                            {-1, -1, 1}}};  // Back left

    // Pyramid faces (counter-clockwise, outward normals)
    std::array<Face, FACES> faces = {{
        {{0, 2, 1, -1}, 3},  // Front face
        {{0, 3, 2, -1}, 3},  // Right face
        {{0, 4, 3, -1}, 3},  // Back face
        {{0, 1, 4, -1}, 3},  // Left face
        {{1, 2, 3, 4}, 4}    // Base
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
    Pyramid()
    {
      sAppName = "3D Pyramid - Back Face Culling";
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

        // Translate pyramid away from camera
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
        Vec3 a = transformed[face.vertices[0]];
        Vec3 b = transformed[face.vertices[1]];
        Vec3 c = transformed[face.vertices[2]];

        // Calculate face center
        Vec3 center = {0.0f, 0.0f, 0.0f};
        for (int i = 0; i < face.vertexCount; i++)
        {
          Vec3 vertex = transformed[face.vertices[i]];
          center.x += vertex.x;
          center.y += vertex.y;
          center.z += vertex.z;
        }
        center.x /= face.vertexCount;
        center.y /= face.vertexCount;
        center.z /= face.vertexCount;

        if (IsFaceVisible(a, b, c, center))
        {
          for (int i = 0; i < face.vertexCount; i++)
          {
            int current = face.vertices[i];
            int next = face.vertices[(i + 1) % face.vertexCount];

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
  Pyramid pyramid;

  if (pyramid.Construct(800, 600, 1, 1)) pyramid.Start();

  return 0;
}

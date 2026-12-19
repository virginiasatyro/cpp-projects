
#define OLC_PGE_APPLICATION
#include <cmath>
#include <string>
#include <vector>

#include "../../../commonlib/olcPixelGameEngine.h"

constexpr float MIN_SCALE = 0.5f;
constexpr float MAX_SCALE = 3.0f;
constexpr float SCALE_STEP = 0.1f;
constexpr int32_t SIDEBAR_WIDTH = 160;

// -------------------------
// 3D Vector
// -------------------------

struct Vec3
{
    float x, y, z;
};

struct Face
{
    std::vector<int> vertices;
};

struct PolyhedronModel
{
    std::vector<Vec3> vertices;
    std::vector<Face> faces;
};

struct ShapeOption
{
    std::string name;
    PolyhedronModel model;
};

PolyhedronModel CreateCube()
{
  PolyhedronModel cube;
  cube.vertices = {{-1, -1, -1}, {1, -1, -1}, {1, 1, -1}, {-1, 1, -1},
                   {-1, -1, 1},  {1, -1, 1},  {1, 1, 1},  {-1, 1, 1}};
  cube.faces = {
      {{0, 3, 2, 1}},  // Front
      {{4, 5, 6, 7}},  // Back
      {{0, 4, 7, 3}},  // Left
      {{1, 2, 6, 5}},  // Right
      {{0, 1, 5, 4}},  // Bottom
      {{3, 7, 6, 2}}   // Top
  };

  return cube;
}

PolyhedronModel CreatePyramid()
{
  PolyhedronModel pyramid;
  pyramid.vertices = {{0, 1, 0}, {-1, -1, -1}, {1, -1, -1}, {1, -1, 1}, {-1, -1, 1}};
  pyramid.faces = {
      {{0, 2, 1}},    // Front
      {{0, 3, 2}},    // Right
      {{0, 4, 3}},    // Back
      {{0, 1, 4}},    // Left
      {{1, 2, 3, 4}}  // Base
  };

  return pyramid;
}

PolyhedronModel CreateTetrahedron()
{
  PolyhedronModel tetrahedron;
  tetrahedron.vertices = {{1, 1, 0}, {1, -1, 0}, {-1, -1, 0}, {0, 0, 1}};
  tetrahedron.faces = {
      {{0, 3, 2}}, {{0, 1, 3}}, {{1, 2, 3}}, {{0, 1, 2}}  // Base
  };

  return tetrahedron;
}

// -------------------------
// Polyhedron
// -------------------------

class PolyhedronViewer : public olc::PixelGameEngine
{
  private:
    std::vector<ShapeOption> shapeOptions = {{"Cube", CreateCube()}, {"Pyramid", CreatePyramid()}};
    std::size_t selectedShape = 0;

    float angleX = 0.0f;
    float angleY = 0.0f;
    float scale = 1.0f;

    int lastMouseX = 0;
    int lastMouseY = 0;

    int SidebarX()
    {
      return ScreenWidth() - SIDEBAR_WIDTH;
    }

    void HandleSidebarClick()
    {
      if (!GetMouse(0).bPressed || GetMouseX() < SidebarX()) return;

      const int buttonX = SidebarX() + 12;
      const int buttonWidth = SIDEBAR_WIDTH - 24;
      const int buttonHeight = 26;
      const int firstButtonY = 48;

      for (std::size_t i = 0; i < shapeOptions.size(); i++)
      {
        const int buttonY = firstButtonY + static_cast<int>(i) * 36;
        if (GetMouseX() >= buttonX && GetMouseX() < buttonX + buttonWidth &&
            GetMouseY() >= buttonY && GetMouseY() < buttonY + buttonHeight)
        {
          selectedShape = i;
          return;
        }
      }
    }

    void DrawSidebar()
    {
      const int sidebarX = SidebarX();
      const int buttonX = sidebarX + 12;
      const int buttonWidth = SIDEBAR_WIDTH - 24;
      const int buttonHeight = 26;
      const int firstButtonY = 48;

      FillRect(sidebarX, 0, SIDEBAR_WIDTH, ScreenHeight(), olc::VERY_DARK_GREY);
      DrawString(sidebarX + 12, 20, "Polyhedrons", olc::GREEN);

      for (std::size_t i = 0; i < shapeOptions.size(); i++)
      {
        const int buttonY = firstButtonY + static_cast<int>(i) * 36;
        const bool selected = i == selectedShape;
        FillRect(buttonX, buttonY, buttonWidth, buttonHeight,
                 selected ? olc::DARK_GREY : olc::BLACK);
        DrawRect(buttonX, buttonY, buttonWidth, buttonHeight, selected ? olc::GREEN : olc::GREY);
        DrawString(buttonX + 8, buttonY + 9, shapeOptions[i].name, olc::GREEN);
      }
    }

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

      return {(ScreenWidth() - SIDEBAR_WIDTH) / 2.0f + focalLength * p.x / p.z,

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
    PolyhedronViewer()
    {
      sAppName = "3D Polyhedron Viewer";
    }

    bool OnUserCreate() override
    {
      return true;
    }

    bool OnUserUpdate(float elapsedTime) override
    {
      Clear(olc::BLACK);
      HandleSidebarClick();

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
        if (GetMouseX() < SidebarX())
        {
          angleY += (GetMouseX() - lastMouseX) * 0.01f;
          angleX += (GetMouseY() - lastMouseY) * 0.01f;
        }

        lastMouseX = GetMouseX();
        lastMouseY = GetMouseY();
      }

      UpdateScaleFromMouseWheel();

      // -------------------------
      // Transform vertices
      // -------------------------

      const PolyhedronModel &model = shapeOptions[selectedShape].model;
      std::vector<Vec3> transformed(model.vertices.size());
      std::vector<olc::vf2d> projected(model.vertices.size());

      for (std::size_t i = 0; i < model.vertices.size(); i++)
      {
        Vec3 p = model.vertices[i];

        p.x *= scale;
        p.y *= scale;
        p.z *= scale;

        // Apply rotations
        p = RotateX(p, angleX);
        p = RotateY(p, angleY);

        // Translate the polyhedron away from the camera
        p.z += 5.0f;

        transformed[i] = p;
        projected[i] = Project(p);
      }

      for (const Face &face : model.faces)
      {
        if (face.vertices.size() < 3) continue;

        Vec3 a = transformed[face.vertices[0]];
        Vec3 b = transformed[face.vertices[1]];
        Vec3 c = transformed[face.vertices[2]];

        Vec3 center = {0.0f, 0.0f, 0.0f};
        for (int vertexIndex : face.vertices)
        {
          const Vec3 vertex = transformed[vertexIndex];
          center.x += vertex.x;
          center.y += vertex.y;
          center.z += vertex.z;
        }
        const float vertexCount = static_cast<float>(face.vertices.size());
        center.x /= vertexCount;
        center.y /= vertexCount;
        center.z /= vertexCount;

        if (IsFaceVisible(a, b, c, center))
        {
          for (std::size_t i = 0; i < face.vertices.size(); i++)
          {
            const int current = face.vertices[i];
            const int next = face.vertices[(i + 1) % face.vertices.size()];

            DrawLine(projected[current], projected[next], olc::GREEN);
          }
        }
      }

      DrawSidebar();
      return true;
    }
};

// -------------------------
// Main
// -------------------------

int main()
{
  PolyhedronViewer polyhedron;

  if (polyhedron.Construct(800, 600, 1, 1))
  {
    polyhedron.Start();
  }

  return 0;
}

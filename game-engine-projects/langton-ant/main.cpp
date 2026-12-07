/**
 * @file main.cpp
 * @brief Langton's Ant Implementation
 *
 * Langton's Ant Rules:
 *  1. If the ant is on a black square, it turns left 90 degrees, flips the color of the square, and
 * moves forward
 *  2. If the ant is on a white square, it turns right 90 degrees, flips the color of the square,
 * and moves forward
 *  3. All other cells die or stay dead
 *
 * Controls:
 *  - SPACE: Pause/Resume simulation
 *
 * @author Virginia Satyro
 * @date 2026
 */

// g++ -o main.exe main.cpp -luser32 -lgdi32 -lopengl32 -lgdiplus -lShlwapi -ldwmapi -lstdc++fs
// -static -std=c++17

constexpr bool WHITE = true;
constexpr bool BLACK = false;

#define OLC_PGE_APPLICATION
#include <cstdint>
#include <string>

#include "../commonlib/olcPixelGameEngine.h"

class Example : public olc::PixelGameEngine
{
  public:
    Example()
    {
      sAppName = "Langton's Ant";
    }

  private:
    enum class Direction
    {
      North,
      East,
      South,
      West
    };

    struct Ant
    {
        int x;
        int y;
        Direction direction;
    };

    enum class Cell
    {
      White,
      Black
    };

  public:
    Ant ant{};
    std::vector<std::vector<Cell>> grid;
    std::uint64_t iterationCount{0};

    void turnRight(Ant &ant)
    {
      switch (ant.direction)
      {
        case Direction::North:
          ant.direction = Direction::East;
          break;
        case Direction::East:
          ant.direction = Direction::South;
          break;
        case Direction::South:
          ant.direction = Direction::West;
          break;
        case Direction::West:
          ant.direction = Direction::North;
          break;
      }
    }

    void turnLeft(Ant &ant)
    {
      switch (ant.direction)
      {
        case Direction::North:
          ant.direction = Direction::West;
          break;
        case Direction::East:
          ant.direction = Direction::North;
          break;
        case Direction::South:
          ant.direction = Direction::East;
          break;
        case Direction::West:
          ant.direction = Direction::South;
          break;
      }
    }

    // Called once at the start, so create things here
    bool OnUserCreate() override
    {
      // initialize ant
      ant = {ScreenWidth() / 2, ScreenHeight() / 2, Direction::North};

      // initialize grid
      grid.assign(ScreenHeight(), std::vector<Cell>(ScreenWidth(), Cell::White));

      // Grid grid(100, std::vector<Cell>(100, Cell::White));

      return true;
    }

    // Called once per frame
    bool OnUserUpdate(float fElapsedTime) override
    {
      if (GetKey(olc::Key::SPACE).bHeld)
      {
        return true;
      }

      std::this_thread::sleep_for(std::chrono::milliseconds(50));

      // LOGIC ------------------------------------
      Cell &cell = grid[ant.y][ant.x];

      if (cell == Cell::Black)
      {
        turnLeft(ant);
        cell = Cell::White;
      }
      else
      {
        turnRight(ant);
        cell = Cell::Black;
      }

      switch (ant.direction)
      {
        case Direction::North:
          --ant.y;
          break;
        case Direction::East:
          ++ant.x;
          break;
        case Direction::South:
          ++ant.y;
          break;
        case Direction::West:
          --ant.x;
          break;
      }

      // Wrap at screen edges
      ant.x = (ant.x + ScreenWidth()) % ScreenWidth();
      ant.y = (ant.y + ScreenHeight()) % ScreenHeight();

      // DRAW ------------------------------------

      // Draw each cell from the current grid state.
      for (int y = 0; y < ScreenHeight(); y++)
      {
        for (int x = 0; x < ScreenWidth(); x++)
        {
          Draw(x, y, grid[y][x] == Cell::White ? olc::WHITE : olc::BLACK);
        }
      }

      // Draw the ant on top of its current cell.
      Draw(ant.x, ant.y, olc::RED);

      // Draw iterations
      ++iterationCount;
      const std::string iterationText = "Iterations: " + std::to_string(iterationCount);
      const int textWidth = static_cast<int>(iterationText.size()) * 8;
      const int textX = ScreenWidth() - textWidth - 4;
      FillRect(textX - 2, 1, textWidth + 4, 10, olc::BLACK);
      DrawString(textX, 2, iterationText, olc::WHITE);

      return true;
    }
};

int main()
{
  Example demo;
  // construct screen
  // if (demo.Construct(256, 256, 4, 4))
  if (demo.Construct(320, 200, 8, 8))
  {
    demo.Start();
  }

  return 0;
}

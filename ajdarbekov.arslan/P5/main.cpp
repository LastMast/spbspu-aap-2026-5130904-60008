#include <iostream>
#include <string>
#include <stdexcept>
#include <algorithm>
#include <cmath>

#include "rectangle.hpp"
#include "circle.hpp"
#include "bubble.hpp"

namespace ajdarbekov
{
  const double TWO = 2.0;
  const double WIDTH = 8.0;
  const double HEIGHT = 4.0;
  const double RADUISOFCIRCLE = 5.0;
  const double RADUISOFBUBBLE = 7.0;
  const point_t POINT1 = {2.0, 0.0};
  const point_t POINT2 = {5.0, -4.0};
  const point_t POINT3 = {-3.0, 1.0};
  const size_t QUANTITY = 3;
  const std::string INVALID_ARGUMENT = "Invalid argument";

  void run();
  void shapesInfo(const Shape* const*, size_t);
  void frameAll(const Shape* const*, size_t);
  void scaleShapes (Shape* const*, size_t, const point_t, double);
}

int main()
{ try
  {
    ajdarbekov::run();
  }
  catch (const std::invalid_argument &ex)
  {
    std::cerr << ex.what() << "\n";
    return EXIT_FAILURE;
  }
  return 0;
}

namespace ajdarbekov
{
  void run()
  {
    Rectangle rectangle(WIDTH, HEIGHT, POINT1);
    Circle circle(RADUISOFCIRCLE, POINT2);
    Bubble bubble(RADUISOFBUBBLE, POINT3);

    Shape* shapes[QUANTITY] = {&rectangle, &circle, &bubble};

    std::cout << "before scaling: " << "\n";

    shapesInfo(shapes, QUANTITY);

    point_t scalePoint = {0.0, 0.0};
    double k = 0.0;

    if (!(std::cin >> scalePoint.x >> scalePoint.y >> k) || !std::isfinite(scalePoint.x) || !std::isfinite(scalePoint.y) || !std::isfinite(k) || k <= 0.0)
      {
        throw std::invalid_argument(INVALID_ARGUMENT);
      }

    std::cin >> std::ws;
    if (!std::cin.eof())
    {
      throw std::invalid_argument(INVALID_ARGUMENT);
    }

    scaleShapes(shapes, QUANTITY, scalePoint, k);


    std::cout << "after scaling: " << "\n";

    shapesInfo(shapes, QUANTITY);

  }

  void shapesInfo(const Shape* const* shapes, size_t quantity)
  {
    double totalArea = 0.0;
  for (size_t i = 0; i < quantity; ++i)
  {
    double area = shapes[i]->getArea();
    rectangle_t frame = shapes[i]->getFrameRect();
    totalArea += area;
    std::cout << "shape № " << (i+1) << "\n";
    std::cout << "area = " << area << "\n";
    std::cout << "frame width = " << frame.width << "\n";
    std::cout << "frame height = " << frame.height << "\n";
    std::cout << "frame center = " << frame.pos.x << ", " << frame.pos.y << "\n" << "\n";
  }
  std::cout << "Total area = " << totalArea << "\n" << "\n";

  frameAll(shapes, quantity);
  }

  void frameAll(const Shape* const* shapes, size_t quantity)
  {
    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / TWO;
    double minY = first.pos.y - first.height / TWO;
    double maxX = first.pos.x + first.width / TWO;
    double maxY = first.pos.y + first.height / TWO;

    for (size_t i = 1; i < quantity; ++i)
    {
      rectangle_t current = shapes[i]->getFrameRect();
      minX = std::min(minX, current.pos.x - current.width / TWO);
      minY = std::min(minY, current.pos.y - current.height / TWO);
      maxX = std::max(maxX, current.pos.x + current.width / TWO);
      maxY = std::max(maxY, current.pos.y + current.height / TWO);
    }
    std::cout << "global frame width = " << maxX - minX << "\n";
    std::cout << "global frame height = " << maxY - minY << "\n";
    std::cout << "global frame center = " << (maxX + minX) / TWO << ", " << (maxY + minY) / TWO << "\n" << "\n";
  }

  void scaleShapes(Shape* const* shapes, size_t quantity, const point_t point, double k)
  {
    for (size_t i = 0; i < quantity; ++i)
    {
      point_t frameBefore = shapes[i]->getFrameRect().pos;
      shapes[i]->move(point);
      point_t frameAfter = shapes[i]->getFrameRect().pos;

      double dx = frameBefore.x - frameAfter.x;
      double dy = frameBefore.y - frameAfter.y;

      shapes[i]->scale(k);
      shapes[i]->move(dx * k, dy * k);
    }
  }
}

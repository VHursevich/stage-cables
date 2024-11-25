#pragma once
#include <cmath>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>
struct Box {
  double x, y;
};
struct Wiring {
  double length = 0;
  std::vector<std::pair<size_t, size_t>> links;
};
inline Wiring connect(const std::vector<Box> &boxes) {
  Wiring result;
  size_t n = boxes.size();
  if (!n)
    return result;
  std::vector<double> cost(n, std::numeric_limits<double>::infinity());
  std::vector<bool> used(n);
  std::vector<size_t> from(n);
  cost[0] = 0;
  for (size_t i = 0; i < n; ++i) {
    size_t x = n;
    for (size_t j = 0; j < n; ++j)
      if (!used[j] && (x == n || cost[j] < cost[x]))
        x = j;
    if (!std::isfinite(cost[x]))
      throw std::invalid_argument("nonfinite distance");
    used[x] = true;
    if (i)
      result.links.emplace_back(from[x], x);
    result.length += cost[x];
    for (size_t j = 0; j < n; ++j)
      if (!used[j]) {
        double d = std::hypot(boxes[x].x - boxes[j].x, boxes[x].y - boxes[j].y);
        if (d < cost[j]) {
          cost[j] = d;
          from[j] = x;
        }
      }
  }
  return result;
}

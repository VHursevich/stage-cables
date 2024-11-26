#pragma once
#include "floor.hpp"
#include <limits>
#include <numeric>

namespace stage {
using Links = std::vector<Run>;
constexpr int infinity = std::numeric_limits<int>::max() / 2;

inline Links tree(const Routes &graph) {
  const size_t n = graph.labels.size();
  std::vector<int> cost(n, infinity);
  std::vector<size_t> source(n);
  std::vector<bool> used(n);
  Links links;
  cost[0] = 0;
  for (size_t k = 0; k < n; ++k) {
    size_t i = n;
    for (size_t j = 0; j < n; ++j)
      if (!used[j] && (i == n || cost[j] < cost[i]))
        i = j;
    if (cost[i] == infinity)
      throw std::domain_error("no connected layout for this reel length");
    if (k)
      links.push_back(graph.pair[source[i]][i]);
    used[i] = true;
    for (size_t j = 0; j < n; ++j) {
      int d = graph.pair[i][j].length;
      if (d && d < cost[j]) {
        source[j] = i;
        cost[j] = d;
      }
    }
  }
  return links;
}

inline Links chain(const Routes &graph, char start) {
  const int n = int(graph.labels.size());
  auto found = graph.labels.find(start);
  if (found == std::string::npos)
    throw std::invalid_argument("unknown chain start");
  int root = int(found);
  int count = 1 << n;
  // A state stores the best path cost visiting exactly mask and ending at u.
  std::vector<int> distance(count * n, infinity);
  std::vector<signed char> parent(count * n, -1);
  distance[(1 << root) * n + root] = 0;
  for (int mask = 1; mask < count; ++mask) {
    if (!(mask & (1 << root)))
      continue;
    for (int u = 0; u < n; ++u) {
      int prefix = distance[mask * n + u];
      if (prefix == infinity)
        continue;
      for (int v = 0; v < n; ++v) {
        int value = graph.pair[u][v].length;
        if (!value || mask & (1 << v))
          continue;
        int target = (mask | (1 << v)) * n + v;
        if (prefix + value < distance[target]) {
          distance[target] = prefix + value;
          parent[target] = static_cast<signed char>(u);
        }
      }
    }
  }
  int mask = count - 1;
  auto row = distance.begin() + mask * n;
  auto best = std::min_element(row, distance.end());
  if (*best == infinity)
    throw std::domain_error("no single chain from this start");
  int last = int(best - row);
  Links links;
  while (last != root) {
    int before = parent[mask * n + last];
    links.push_back(graph.pair[before][last]);
    mask ^= 1 << last;
    last = before;
  }
  std::reverse(links.begin(), links.end());
  return links;
}
} // namespace stage

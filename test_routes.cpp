#include "cuts.hpp"
#include <cassert>
#include <random>
#include <sstream>
using namespace stage;

int exact(const Links &links, int size, int i, std::vector<int> &used) {
  if (i == int(links.size()))
    return int(used.size());
  int best = infinity;
  int length = links[i].length;
  for (size_t j = 0; j < used.size(); ++j) {
    if (used[j] + length > size)
      continue;
    used[j] += length;
    best = std::min(best, exact(links, size, i + 1, used));
    used[j] -= length;
  }
  used.push_back(length);
  best = std::min(best, exact(links, size, i + 1, used));
  used.pop_back();
  return best;
}

int permutation_cost(const Routes &graph) {
  int best = infinity, n = int(graph.labels.size());
  std::vector<int> order(n);
  std::iota(order.begin(), order.end(), 0);
  do {
    int sum = 0;
    for (int i = 1; i < n; ++i) {
      int d = graph.pair[order[i - 1]][order[i]].length;
      if (!d) {
        sum = infinity;
        break;
      }
      sum += d;
    }
    best = std::min(best, sum);
  } while (std::next_permutation(order.begin() + 1, order.end()));
  return best;
}

int main() {
  std::mt19937 rng(937);
  for (int trial = 0; trial < 180; ++trial) {
    Links links;
    for (int i = 0; i < 8; i++)
      links.push_back({'A', 'B', int(1 + rng() % 12), {}});
    auto reels = pack(links, 12);
    std::vector<int> used;
    assert(int(reels.size()) == exact(links, 12, 0, used));
    std::vector<int> ids;
    for (auto &reel : reels) {
      int load = 0;
      for (auto j : reel) {
        load += links[j].length;
        ids.push_back(j);
      }
      assert(load <= 12);
    }
    std::sort(ids.begin(), ids.end());
    assert(ids == std::vector<int>({0, 1, 2, 3, 4, 5, 6, 7}));
  }
  for (int trial = 0; trial < 100; ++trial) {
    std::string data = "ABCDEFG" + std::string(74, '.');
    std::fill(data.begin() + 7, data.begin() + 23, '#');
    std::shuffle(data.begin(), data.end(), rng);
    std::stringstream input;
    for (int row = 0; row < 9; ++row)
      input << data.substr(row * 9, 9) << '\n';
    Floor floor(input);
    Routes graph(floor, 24, 2);
    int expected = permutation_cost(graph);
    try {
      auto links = chain(graph, 'A');
      int total = 0;
      char last = 'A';
      for (auto &run : links) {
        assert(run.a == last && floor.cell(run.path.front()) == last);
        last = run.b;
        assert(floor.cell(run.path.back()) == last);
        assert(run.length == int(run.path.size()) + 1);
        for (size_t i = 1; i < run.path.size(); ++i) {
          int a = run.path[i - 1], b = run.path[i];
          assert(std::abs(a / 9 - b / 9) + std::abs(a % 9 - b % 9) == 1);
          if (i + 1 < run.path.size())
            assert(floor.cell(b) == '.');
        }
        total += run.length;
      }
      assert(total == expected);
      int lower = 0;
      for (auto &r : tree(graph))
        lower += r.length;
      assert(lower <= total);
    } catch (const std::domain_error &) {
      assert(expected == infinity);
    }
  }
}

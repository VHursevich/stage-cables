#pragma once
#include <algorithm>
#include <array>
#include <istream>
#include <map>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

namespace stage {
struct Floor {
  std::vector<std::string> rows;
  std::map<char, int> boxes;
  int width = 0;
  explicit Floor(std::istream &input) {
    std::string row;
    while (std::getline(input, row)) {
      if (!row.empty() && row.back() == '\r')
        row.pop_back();
      if (rows.empty())
        width = int(row.size());
      if (row.empty() || row.size() > 128 || rows.size() >= 128 ||
          int(row.size()) != width)
        throw std::invalid_argument(
            "provide a rectangular floor, at most 128 by 128");
      for (int x = 0; x < width; x++) {
        char c = row[x];
        if (c == '.' || c == '#')
          continue;
        if (c < 'A' || c > 'Z' ||
            !boxes.emplace(c, rows.size() * width + x).second)
          throw std::invalid_argument(
              "unknown symbol or duplicate equipment label");
      }
      rows.push_back(row);
    }
    if (boxes.size() < 2 || boxes.size() > 18)
      throw std::invalid_argument("place 2..18 labeled boxes");
  }
  std::string names() const {
    std::string ids;
    for (const auto &[id, pos] : boxes)
      ids += id;
    return ids;
  }
  char cell(int i) const { return rows[i / width][i % width]; }

  // Record predecessors at other boxes, but never expand through them.
  std::vector<int> search(int start) const {
    std::vector<int> previous(width * rows.size(), -1);
    previous[start] = start;
    std::queue<int> queue;
    queue.push(start);
    while (!queue.empty()) {
      int p = queue.front();
      queue.pop();
      std::array<int, 4> neighbors = {p - width, p % width ? p - 1 : -1,
                                      p % width == width - 1 ? -1 : p + 1,
                                      p + width};
      for (int q : neighbors) {
        if (q < 0 || q >= int(previous.size()) || previous[q] != -1 ||
            cell(q) == '#')
          continue;
        previous[q] = p;
        if (cell(q) == '.')
          queue.push(q);
      }
    }
    return previous;
  }
};

struct Run {
  char a, b;
  int length;
  std::vector<int> path;
};

struct Routes {
  std::string labels;
  std::vector<std::vector<Run>> pair;
  Routes(const Floor &floor, int reel, int allowance)
      : labels(floor.names()),
        pair(labels.size(), std::vector<Run>(labels.size())) {
    if (reel <= 0 || reel > 1000000 || allowance < 0 || allowance > 1000000)
      throw std::invalid_argument("reel and allowance out of range");
    for (size_t i = 0; i < labels.size(); ++i) {
      auto a = labels[i];
      auto start = floor.boxes.at(a);
      auto previous = floor.search(start);
      for (size_t j = i + 1; j < labels.size(); ++j) {
        auto b = labels[j];
        int end = floor.boxes.at(b);
        if (previous[end] < 0)
          continue;
        std::vector<int> path;
        for (int p = end; p != start; p = previous[p])
          path.push_back(p);
        int length = int(path.size()) + allowance;
        if (length > reel)
          continue;
        path.push_back(start);
        pair[j][i] = {b, a, length, path};
        std::reverse(path.begin(), path.end());
        pair[i][j] = {a, b, length, std::move(path)};
      }
    }
  }
};
} // namespace stage

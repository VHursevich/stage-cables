#pragma once
#include "topology.hpp"

namespace stage {
// A partial cutting order is completely summarized by the number of opened
// reels and the load on its last reel. Less last-reel load wins a tie.
using Packing = std::vector<std::vector<int>>;

inline Packing pack(const Links &runs, int length) {
  if (length <= 0 || length > 1000000 || runs.size() > 17)
    throw std::invalid_argument("bad reel size or too many runs");
  for (auto &r : runs)
    if (r.length <= 0 || r.length > length)
      throw std::invalid_argument("run does not fit");
  using State = std::pair<int, int>;
  int n = int(runs.size()), count = 1 << n;
  std::vector<State> best(count, {infinity, 0});
  std::vector<int> last(count, -1);
  best[0] = {0, length};
  for (int mask = 1; mask < count; ++mask) {
    for (int i = 0; i < n; ++i) {
      if (!(mask & (1 << i)))
        continue;
      auto [number, load] = best[mask ^ (1 << i)];
      if (load + runs[i].length > length) {
        ++number;
        load = 0;
      }
      State value{number, load + runs[i].length};
      if (value < best[mask]) {
        best[mask] = value;
        last[mask] = i;
      }
    }
  }
  Packing out(best.back().first);
  for (int mask = count - 1; mask; mask ^= 1 << last[mask])
    out[best[mask].first - 1].push_back(last[mask]);
  for (auto &reel : out)
    std::reverse(reel.begin(), reel.end());
  return out;
}
} // namespace stage

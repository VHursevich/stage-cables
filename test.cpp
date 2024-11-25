#include "wiring.hpp"
#include <cassert>
int main() {
  assert(connect({}).links.empty());
  assert(connect({{0, 0}, {3, 0}, {3, 4}}).length == 7);
  auto w = connect({{0, 0}, {0, 0}, {1, 0}, {0, 1}, {1, 1}});
  assert(w.length == 3 && w.links.size() == 4);
}

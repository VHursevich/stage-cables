#include "drawing.hpp"
#include <charconv>
#include <iostream>
#include <string_view>

int number(std::string_view s) {
  int value;
  auto result = std::from_chars(s.data(), s.data() + s.size(), value);
  if (result.ec != std::errc{} || result.ptr != s.data() + s.size())
    throw std::invalid_argument("expected integer");
  return value;
}

int main(int argc, char **argv) {
  try {
    if ((argc != 4 && argc != 5) ||
        (argc == 5 && std::string(argv[4]) != "--svg"))
      throw std::invalid_argument(
          "stage-cables tree|START reel_length allowance [--svg]");
    std::string policy = argv[1];
    if (policy != "tree" && policy.size() != 1)
      throw std::invalid_argument("use tree or a starting box label");
    int reel = number(argv[2]), slack = number(argv[3]);
    stage::Floor floor(std::cin);
    stage::Routes graph(floor, reel, slack);
    auto links =
        policy == "tree" ? stage::tree(graph) : stage::chain(graph, policy[0]);
    auto reels = stage::pack(links, reel);
    if (argc == 5) {
      stage::draw(floor, links, reels, reel, std::cout);
    } else {
      int total = 0;
      for (auto &link : links) {
        std::cout << link.a << " -> " << link.b << "   route "
                  << link.path.size() - 1 << "   cut " << link.length << '\n';
        total += link.length;
      }
      std::cout << "total " << total << "   reels " << reels.size()
                << "   unused " << int(reels.size()) * reel - total << '\n';
      for (size_t i = 0; i < reels.size(); ++i) {
        std::cout << "reel " << i + 1;
        for (int idx : reels[i]) {
          const auto &run = links[idx];
          std::cout << "   " << run.a << run.b << ' ' << run.length;
        }
        std::cout << '\n';
      }
    }
    return std::cout ? 0 : 1;
  } catch (const std::domain_error &e) {
    std::cerr << e.what() << '\n';
    return 1;
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 2;
  }
}

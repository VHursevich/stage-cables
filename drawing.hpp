#pragma once
#include "cuts.hpp"
#include <ostream>

namespace stage {
inline void draw(const Floor &floor, const Links &links, const Packing &reels,
                 int length, std::ostream &out) {
  const int unit = 24, w = unit * floor.width,
            h = unit * int(floor.rows.size());
  int depth =
      std::max(h + 40, 40 + int(links.size() * 21 + reels.size() * 32 + 14));
  int width = w + 286;
  out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
      << "\" height=\"" << depth << "\" viewBox=\"0 0 " << width << " " << depth
      << "\">\n"
      << "<title>Floor routes and reel cuts</title>\n"
      << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n"
      << "<g transform=\"translate(20,20)\" font-family=\"monospace\" "
         "font-size=\"14\">\n"
      << "<defs><pattern id=\"grid\" width=\"24\" height=\"24\" "
         "patternUnits=\"userSpaceOnUse\">"
      << "<path d=\"M24 0H0V24\" stroke=\"#dcd7cc\" "
         "fill=\"none\"/></pattern></defs>\n"
      << "<rect width=\"" << w << "\" height=\"" << h
      << "\" fill=\"url(#grid)\" stroke=\"#c2bbac\"/>\n";
  auto x = [&](int p) { return (p % floor.width) * unit; };
  auto y = [&](int p) { return (p / floor.width) * unit; };
  for (int p = 0; p < int(floor.rows.size()) * floor.width; ++p)
    if (floor.cell(p) == '#')
      out << "<rect x=\"" << x(p) << "\" y=\"" << y(p)
          << "\" width=\"24\" height=\"24\" fill=\"#d2cfc8\"/>\n";
  const char *colors[] = {"#165891", "#b34819", "#287141",
                          "#7c3578", "#735523", "#206f70"};
  int baseline = 14;
  for (size_t i = 0; i < reels.size(); ++i) {
    const char *color = colors[i % 6];
    int total = 0;
    for (int idx : reels[i])
      total += links[idx].length;
    out << "<g fill=\"" << color << "\">\n<text font-weight=\"bold\" x=\""
        << w + 20 << "\" y=\"" << baseline << "\">Reel " << i + 1 << "   "
        << total << " / " << length << "</text>\n";
    for (int idx : reels[i]) {
      baseline += 21;
      const auto &run = links[idx];
      out << "<text x=\"" << w + 32 << "\" y=\"" << baseline << "\">" << run.a
          << " - " << run.b << "   " << run.length << "</text>\n";
      out << "<polyline fill=\"none\" stroke=\"" << color
          << "\" stroke-width=\"4\" stroke-linejoin=\"round\" points=\"";
      for (int p : run.path)
        out << x(p) + 12 << ',' << y(p) + 12 << ' ';
      out << "\"/>\n";
    }
    out << "</g>\n";
    baseline += 32;
  }
  for (const auto &[id, p] : floor.boxes) {
    out << "<circle cx=\"" << x(p) + 12 << "\" cy=\"" << y(p) + 12
        << "\" r=\"10\" fill=\"#28251f\"/>\n"
        << "<text x=\"" << x(p) + 12 << "\" y=\"" << y(p) + 17
        << "\" fill=\"white\" text-anchor=\"middle\">" << id << "</text>\n";
  }
  out << "</g></svg>\n";
}
} // namespace stage

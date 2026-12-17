#include "../qualpal/color_grid.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <qualpal/colors.h>
#include <qualpal/qualpal.h>
#include <vector>

namespace {

int
packedRGB(const qualpal::colors::RGB& rgb)
{
  const int r = static_cast<int>(rgb.r() * 255);
  const int g = static_cast<int>(rgb.g() * 255);
  const int b = static_cast<int>(rgb.b() * 255);
  return (r << 16) | (g << 8) | b;
}

void
generateHSLData(const std::vector<qualpal::colors::HSL>& colors)
{
  std::ofstream file("data/hsl_points.dat");
  file << "# H S L RGB_HEX\n" << std::fixed << std::setprecision(6);
  for (const auto& hsl : colors) {
    file << hsl.h() << " " << hsl.s() << " " << hsl.l() << " "
         << packedRGB(qualpal::colors::RGB(hsl)) << "\n";
  }
}

void
generateProjections()
{
  const auto colors = qualpal::colorGrid<qualpal::colors::HSL>(
    { -200, 120 }, { 0.3, 0.8 }, { 0.4, 0.9 }, 500);

  std::ofstream rgb_file("data/rgb_points.dat");
  std::ofstream xyz_file("data/xyz_points.dat");
  std::ofstream din_file("data/din99d_points.dat");
  rgb_file << "# R G B RGB_HEX\n" << std::fixed << std::setprecision(6);
  xyz_file << "# X Y Z RGB_HEX\n" << std::fixed << std::setprecision(6);
  din_file << "# L_din a_din b_din RGB_HEX\n"
           << std::fixed << std::setprecision(6);

  for (const auto& hsl : colors) {
    const qualpal::colors::RGB rgb(hsl);
    const qualpal::colors::XYZ xyz(rgb);
    const qualpal::colors::DIN99d din(rgb);
    const int color = packedRGB(rgb);
    rgb_file << rgb.r() * 255 << " " << rgb.g() * 255 << " " << rgb.b() * 255
             << " " << color << "\n";
    xyz_file << xyz.x() << " " << xyz.y() << " " << xyz.z() << " " << color
             << "\n";
    din_file << din.l() << " " << din.a() << " " << din.b() << " " << color
             << "\n";
  }
}

void
generateSelectedColors(const std::vector<qualpal::colors::HSL>& colors)
{
  const std::vector<qualpal::colors::RGB> rgb_colors(colors.begin(),
                                                     colors.end());
  const auto selected = qualpal::Qualpal{}.setInputRGB(rgb_colors).generate(5);

  std::ofstream file("data/all_colors.dat");
  file << "# L_din a_din b_din RGB_HEX selected\n"
       << std::fixed << std::setprecision(6);
  for (const auto& rgb : rgb_colors) {
    const qualpal::colors::DIN99d din(rgb);
    const bool is_selected =
      std::find(selected.begin(), selected.end(), rgb) != selected.end();
    file << din.l() << " " << din.a() << " " << din.b() << " " << packedRGB(rgb)
         << " " << is_selected << "\n";
  }
}

} // namespace

int
main()
{
  const auto colors = qualpal::colorGrid<qualpal::colors::HSL>(
    { -200, 120 }, { 0.3, 0.8 }, { 0.4, 0.9 }, 1000);
  generateHSLData(colors);
  generateProjections();
  generateSelectedColors(colors);
}

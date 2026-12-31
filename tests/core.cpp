#include "../src/qualpal/color_grid.h"
#include "../src/qualpal/cvd.h"
#include <algorithm>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <qualpal.h>

TEST_CASE("Running qualpal works", "[qualpal]")
{
  using namespace Catch::Matchers;
  using namespace qualpal::colors;

  std::vector<RGB> rgb_colors = {
    RGB(0.23, 0.5, 0.95), RGB(0.5, 0.23, 0.95), RGB(0.95, 0.23, 0.5),
    RGB(0.23, 0.95, 0.5), RGB(0.95, 0.5, 0.23), RGB(0.5, 0.95, 0.23),
  };

  qualpal::Qualpal qp1;
  qp1.setInputRGB(rgb_colors);
  std::vector<RGB> pal1 = qp1.generate(4);

  qualpal::Qualpal qp2;
  qp2.setInputColorspace({ 0, 360 }, { 1, 1 }, { 0, 1 });
  std::vector<RGB> pal2 = qp2.generate(4);
}

TEST_CASE("Color grid is correctly set up", "[color-grid]")
{
  using namespace qualpal::colors;

  std::vector<HSL> result =
    qualpal::colorGrid<HSL>({ -200, 120 }, { 0.3, 0.8 }, { 0.4, 0.9 }, 1000);

  for (auto& color : result) {
    HSL hsl = color;
    REQUIRE(hsl.h() >= 0);
    REQUIRE(hsl.h() <= 360);
    REQUIRE((hsl.h() <= 120 || hsl.h() >= 160));
    REQUIRE(hsl.s() >= 0.3);
    REQUIRE(hsl.s() <= 0.8);
    REQUIRE(hsl.l() >= 0.4);
    REQUIRE(hsl.l() <= 0.9);
  }

  REQUIRE(result.size() == 1000);
}

TEST_CASE("Output within ranges for colorspace method", "[colors]")
{
  using namespace qualpal::colors;
  const double eps = 1e-6;

  auto result = qualpal::Qualpal{}
                  .setInputColorspace({ -200, 120 }, { 0.3, 0.8 }, { 0.4, 0.9 })
                  .generate(5);

  for (auto& color : result) {
    HSL hsl = color;
    REQUIRE(hsl.h() >= 0 - eps);
    REQUIRE(hsl.h() <= 360 + eps);
    REQUIRE((hsl.h() <= 120 + eps || hsl.h() >= 160 - eps));
    REQUIRE(hsl.s() >= 0.3 - eps);
    REQUIRE(hsl.s() <= 0.8 + eps);
    REQUIRE(hsl.l() >= 0.4 - eps);
    REQUIRE(hsl.l() <= 0.9 + eps);
  }
}

TEST_CASE("Character method works as it it supposed to", "[colors]")
{
  using namespace qualpal::colors;

  qualpal::Qualpal qp;
  qp.setInputPalette("ColorBrewer:Set2");
  std::vector<RGB> result = qp.generate(2);

  REQUIRE(result[0].hex() == "#66c2a5");
  REQUIRE(result[1].hex() == "#fc8d62");

  REQUIRE_THROWS_AS(qp.setInputPalette("ColorBrewer:NonExistentPalette"),
                    std::invalid_argument);
}

TEST_CASE("Separated colors", "[colors]")
{
  using namespace qualpal::colors;

  RGB col1("#fe0000");
  RGB col2("#000000");
  RGB col3("#aa00ff");

  std::vector<RGB> colors = { col1, col2, col3 };
  auto result = qualpal::Qualpal{}.setInputRGB(colors).generate(2);

  REQUIRE(result[0].hex() != "#aa00ff");
  REQUIRE(result[1].hex() != "#aa00ff");
}

TEST_CASE("Background colors", "[colors]")
{
  using namespace qualpal::colors;

  RGB bg_color("#66c2a5");

  std::vector<RGB> result = qualpal::Qualpal{}
                              .setInputPalette("ColorBrewer:Set2")
                              .setBackground(bg_color)
                              .generate(2);

  REQUIRE(result[0].hex() != "#66c2a5");
}

TEST_CASE("Adapting to color vision deficiency", "[cvd]")
{
  using namespace qualpal;

  auto cvd = std::map<std::string, double>{
    { "deutan", 1.0 },
    { "protan", 1.0 },
    { "tritan", 1.0 },
  };

  std::vector<colors::RGB> result = qualpal::Qualpal{}
                                      .setInputPalette("ColorBrewer:Set2")
                                      .setCvd(cvd)
                                      .generate(2);

  SECTION("Erroneous CVD type")
  {
    std::map<std::string, double> invalid_cvd = { { "invalid", 1.0 } };
    REQUIRE_THROWS_AS(qualpal::Qualpal{}
                        .setInputPalette("ColorBrewer:Set2")
                        .setCvd(invalid_cvd)
                        .generate(2),
                      std::invalid_argument);
  }

  SECTION("CVD severity out of range")
  {
    std::map<std::string, double> invalid_cvd = { { "deutan", 1.5 } };
    REQUIRE_THROWS_AS(qualpal::Qualpal{}
                        .setInputPalette("ColorBrewer:Set2")
                        .setCvd(invalid_cvd)
                        .generate(2),
                      std::invalid_argument);
  }
}

TEST_CASE("Using different metrics", "[metrics][fail]")
{
  using namespace qualpal;

  auto qp =
    qualpal::Qualpal{}
      .setInputPalette("ColorBrewer:Set2")
      .setCvd({ { "deutan", 1.0 }, { "protan", 0.8 }, { "tritan", 1.0 } });

  REQUIRE_NOTHROW(qp.setMetric(metrics::MetricType::CIE76).generate(2));
  REQUIRE_NOTHROW(qp.setMetric(metrics::MetricType::CIEDE2000).generate(2));
}

TEST_CASE("Setting white point affects palette generation", "[white-point]")
{
  using namespace qualpal;
  using namespace qualpal::colors;

  // Generate palettes with different white points from the same input
  std::vector<RGB> input_colors = {
    RGB("#ff0000"), RGB("#00ff00"), RGB("#0000ff"),
    RGB("#ffff00"), RGB("#ff00ff"), RGB("#00ffff")
  };

  auto result_d65 =
    Qualpal{}.setInputRGB(input_colors).setWhitePoint(WhitePoint::D65).generate(
      3);

  auto result_d50 =
    Qualpal{}.setInputRGB(input_colors).setWhitePoint(WhitePoint::D50).generate(
      3);

  auto result_a =
    Qualpal{}.setInputRGB(input_colors).setWhitePoint(WhitePoint::A).generate(3);

  // Different white points should potentially produce different palettes
  // due to different color space conversions
  bool d65_vs_d50_different = false;
  bool d65_vs_a_different = false;

  for (size_t i = 0; i < 3; ++i) {
    if (result_d65[i].hex() != result_d50[i].hex()) {
      d65_vs_d50_different = true;
    }
    if (result_d65[i].hex() != result_a[i].hex()) {
      d65_vs_a_different = true;
    }
  }

  // At least one comparison should show different results
  REQUIRE((d65_vs_d50_different || d65_vs_a_different));
}

TEST_CASE("Adjacent color optimization only changes palette order",
          "[qualpal][adjacency]")
{
  using namespace qualpal;

  Qualpal qp;
  qp.setInputHex({ "#000000", "#010101", "#ffffff", "#fefefe" });
  const auto original = qp.generate(4);
  const auto ordered = qp.setOptimizeAdjacency(true).generate(4);
  REQUIRE(std::is_permutation(
    original.begin(), original.end(), ordered.begin(), ordered.end()));

  metrics::CIEDE2000 distance;
  for (std::size_t i = 1; i < ordered.size(); ++i) {
    REQUIRE(distance(ordered[i - 1], ordered[i]) > 90);
  }
  REQUIRE(qp.generate(4) == ordered);
  REQUIRE(qp.setOptimizeAdjacency(false).generate(4) == original);
}

TEST_CASE("Adjacent color optimization uses the selected metric and CVD views",
          "[qualpal][adjacency][cvd]")
{
  using namespace qualpal;
  const std::vector<colors::RGB> red = { "#ff0000" };
  Qualpal qp;
  qp.setInputHex({ "#00ff00", "#0000ff" }).setOptimizeAdjacency(true);

  // Green is farther from red under CIEDE2000. CIE76 and the worst case
  // across normal and deutan vision both favor blue next to red.
  REQUIRE(qp.extend(red, 3)[1].hex() == "#00ff00");
  qp.setMetric(metrics::MetricType::CIE76);
  REQUIRE(qp.extend(red, 3)[1].hex() == "#0000ff");
  qp.setMetric(metrics::MetricType::CIEDE2000).setCvd({ { "deutan", 1.0 } });
  REQUIRE(qp.extend(red, 3)[1].hex() == "#0000ff");
}

TEST_CASE("Adjacent color optimization respects the fixed palette boundary",
          "[qualpal][adjacency][extend]")
{
  using namespace qualpal;
  using colors::RGB;

  const std::vector<RGB> fixed = { "#555555", "#ffffff" };
  Qualpal qp;
  qp.setInputHex({ "#fefefe", "#000000" }).setOptimizeAdjacency(true);
  const std::vector<RGB> expected = {
    "#555555", "#ffffff", "#000000", "#fefefe"
  };
  REQUIRE(qp.extend(fixed, 4) == expected);
  REQUIRE(qp.extend(fixed, 2) == fixed);
  REQUIRE(qp.generate(1).size() == 1);
  const auto pair = qp.generate(2);
  REQUIRE(qp.setOptimizeAdjacency(false).generate(2) == pair);
}

TEST_CASE("Qualpal::extend preserves fixed palette and adds distinct colors",
          "[qualpal][extend]")
{
  using namespace qualpal;

  SECTION("Extend to five colors")
  {
    Qualpal qp;
    std::vector<colors::RGB> input = {
      colors::RGB("#ff0000"), colors::RGB("#00ff00"), colors::RGB("#0000ff"),
      colors::RGB("#ffff00"), colors::RGB("#00ffff"), colors::RGB("#ff00ff"),
      colors::RGB("#ffffff"), colors::RGB("#000000")
    };
    qp.setInputRGB(input);

    // Fixed palette: first 3 colors
    std::vector<colors::RGB> fixed = { colors::RGB("#ff0000"),
                                       colors::RGB("#00ff00"),
                                       colors::RGB("#0000ff") };

    // Extend to 5 colors
    auto extended = qp.extend(fixed, 5);

    REQUIRE(extended.size() == 5);
    REQUIRE(extended[0] == fixed[0]);
    REQUIRE(extended[1] == fixed[1]);
    REQUIRE(extended[2] == fixed[2]);

    // The remaining colors should be from input but not in fixed
    std::vector<colors::RGB> remaining;
    for (const auto& c : input) {
      if (std::find(fixed.begin(), fixed.end(), c) == fixed.end())
        remaining.push_back(c);
    }

    REQUIRE(std::find(remaining.begin(), remaining.end(), extended[3]) !=
            remaining.end());
    REQUIRE(std::find(remaining.begin(), remaining.end(), extended[4]) !=
            remaining.end());
    REQUIRE(extended[3] != extended[4]);
  }

  SECTION("extend: palette is extended with new distinct colors")
  {
    qualpal::Qualpal qp;
    std::vector<qualpal::colors::RGB> input = {
      qualpal::colors::RGB("#ff0000"), qualpal::colors::RGB("#00ff00"),
      qualpal::colors::RGB("#0000ff"), qualpal::colors::RGB("#ffff00"),
      qualpal::colors::RGB("#00ffff"), qualpal::colors::RGB("#ff00ff"),
    };
    qp.setInputRGB(input);

    std::vector<qualpal::colors::RGB> fixed = {
      qualpal::colors::RGB("#ff0000"),
      qualpal::colors::RGB("#00ff00"),
    };

    auto extended = qp.extend(fixed, 4);

    REQUIRE(extended.size() == 4);
    REQUIRE(extended[0] == fixed[0]);
    REQUIRE(extended[1] == fixed[1]);
    // The remaining colors should be from input but not in fixed
    std::vector<qualpal::colors::RGB> remaining;
    for (const auto& c : input) {
      if (std::find(fixed.begin(), fixed.end(), c) == fixed.end())
        remaining.push_back(c);
    }
    REQUIRE(std::find(remaining.begin(), remaining.end(), extended[2]) !=
            remaining.end());
    REQUIRE(std::find(remaining.begin(), remaining.end(), extended[3]) !=
            remaining.end());
    REQUIRE(extended[2] != extended[3]);
  }

  SECTION("extend: throws if n < fixed.size()")
  {
    qualpal::Qualpal qp;
    std::vector<qualpal::colors::RGB> input = {
      qualpal::colors::RGB("#ff0000"),
      qualpal::colors::RGB("#00ff00"),
      qualpal::colors::RGB("#0000ff"),
    };
    qp.setInputRGB(input);

    std::vector<qualpal::colors::RGB> fixed = {
      qualpal::colors::RGB("#ff0000"),
      qualpal::colors::RGB("#00ff00"),
    };

    REQUIRE_THROWS_AS(qp.extend(fixed, 1), std::invalid_argument);
  }
}

TEST_CASE("Qualpal::extend - Basic functionality")
{
  qualpal::Qualpal qp;

  // Input fixed palette
  std::vector<qualpal::colors::RGB> fixed_palette = {
    { 1, 0, 0 }, // Red
    { 0, 1, 0 }  // Green
  };

  // Input candidate colors
  std::vector<qualpal::colors::RGB> candidates = {
    { 0, 0, 1 }, // Blue
    { 1, 1, 0 }, // Yellow
    { 0, 1, 1 }  // Cyan
  };

  qp.setInputRGB(candidates);

  SECTION("Extend palette to 4 colors")
  {
    auto extended_palette = qp.extend(fixed_palette, 4);

    REQUIRE(extended_palette.size() == 4);
    REQUIRE(extended_palette[0] == fixed_palette[0]); // Red
    REQUIRE(extended_palette[1] == fixed_palette[1]); // Green
  }

  SECTION("Extend palette to 5 colors")
  {
    auto extended_palette = qp.extend(fixed_palette, 5);

    REQUIRE(extended_palette.size() == 5);
    REQUIRE(extended_palette[0] == fixed_palette[0]); // Red
    REQUIRE(extended_palette[1] == fixed_palette[1]); // Green
  }
}

TEST_CASE("Qualpal::extend - Edge cases")
{
  qualpal::Qualpal qp;

  // Input candidate colors
  std::vector<qualpal::colors::RGB> candidates = {
    { 0, 0, 1 }, // Blue
    { 1, 1, 0 }, // Yellow
    { 0, 1, 1 }  // Cyan
  };

  qp.setInputRGB(candidates);

  SECTION("Empty fixed palette")
  {
    std::vector<qualpal::colors::RGB> fixed_palette = {};
    auto extended_palette = qp.extend(fixed_palette, 3);

    REQUIRE(extended_palette.size() == 3);
  }

  SECTION("Fixed palette with one color")
  {
    std::vector<qualpal::colors::RGB> fixed_palette = {
      { 1, 0, 0 } // Red
    };
    auto extended_palette = qp.extend(fixed_palette, 4);

    REQUIRE(extended_palette.size() == 4);
    REQUIRE(extended_palette[0] == fixed_palette[0]); // Red
  }

  SECTION("Fixed palette with all candidate colors")
  {
    std::vector<qualpal::colors::RGB> fixed_palette = candidates;
    auto extended_palette = qp.extend(fixed_palette, 3);

    REQUIRE(extended_palette.size() == 3);
    REQUIRE(extended_palette == fixed_palette);
  }
}

TEST_CASE("Qualpal::extend - Regression test with fixed seed")
{
  using namespace Catch::Matchers;

  qualpal::Qualpal qp;

  // Input candidate colors
  qp.setInputColorspace({ 0, 360 }, { 0.3, 0.8 }, { 0.4, 0.9 });

  // Fixed palette
  std::vector<qualpal::colors::RGB> fixed_palette = {
    { 1, 0, 0 }, // Red
    { 0, 1, 0 }  // Green
  };

  SECTION("Extend palette to 4 colors")
  {
    auto extended_palette = qp.extend(fixed_palette, 4);

    REQUIRE(extended_palette.size() == 4);
    REQUIRE(extended_palette[0] == fixed_palette[0]); // Red
    REQUIRE(extended_palette[1] == fixed_palette[1]); // Green

    REQUIRE_THAT(extended_palette[2].r(), WithinAbs(0.44583038600489072, 1e-5));
    REQUIRE_THAT(extended_palette[2].g(), WithinAbs(0.75035980850923500, 1e-5));
    REQUIRE_THAT(extended_palette[2].b(), WithinAbs(0.93832982522809871, 1e-5));
  }
}

TEST_CASE("Continuous refinement strictly improves palette quality",
          "[refinement]")
{
  using namespace qualpal;
  using namespace qualpal::colors;

  auto minDeltaE2000 = [](const std::vector<RGB>& pal) {
    metrics::CIEDE2000 dE;
    std::vector<Lab> lab;
    lab.reserve(pal.size());
    for (const auto& c : pal) {
      lab.emplace_back(c);
    }
    double m = std::numeric_limits<double>::infinity();
    for (std::size_t i = 0; i < lab.size(); ++i) {
      for (std::size_t j = i + 1; j < lab.size(); ++j) {
        m = std::min(m, dE(lab[i], lab[j]));
      }
    }
    return m;
  };

  SECTION("Refinement does not lower min CIEDE2000 vs discrete-only")
  {
    auto baseline = Qualpal{}
                      .setInputColorspace({ 0, 360 }, { 0.4, 1.0 }, { 0.3, 0.85 })
                      .setMetric(metrics::MetricType::CIEDE2000)
                      .setRefinementStarts(0)
                      .generate(5);
    auto single = Qualpal{}
                    .setInputColorspace({ 0, 360 }, { 0.4, 1.0 }, { 0.3, 0.85 })
                    .setMetric(metrics::MetricType::CIEDE2000)
                    .setRefinementStarts(1)
                    .generate(5);
    auto multi = Qualpal{}
                   .setInputColorspace({ 0, 360 }, { 0.4, 1.0 }, { 0.3, 0.85 })
                   .setMetric(metrics::MetricType::CIEDE2000)
                   .setRefinementStarts(5)
                   .generate(5);
    REQUIRE(baseline.size() == 5);
    REQUIRE(single.size() == 5);
    REQUIRE(multi.size() == 5);
    REQUIRE(minDeltaE2000(single) >= minDeltaE2000(baseline) - 1e-9);
    REQUIRE(minDeltaE2000(multi) >= minDeltaE2000(single) - 1e-9);
  }

  SECTION("setRefinementStarts rejects negative values")
  {
    REQUIRE_THROWS_AS(Qualpal{}.setRefinementStarts(-1),
                      std::invalid_argument);
  }

  SECTION("Refinement respects HSL region bounds")
  {
    const double eps = 1e-6;
    auto pal = Qualpal{}
                 .setInputColorspaceRegions(
                   { { { 0, 60 }, { 0.5, 1.0 }, { 0.3, 0.7 } },
                     { { 180, 240 }, { 0.5, 1.0 }, { 0.3, 0.7 } } },
                   ColorspaceType::HSL)
                 .generate(6);
    for (const auto& rgb : pal) {
      HSL hsl(rgb);
      bool warm = hsl.h() >= 0 - eps && hsl.h() <= 60 + eps;
      bool cool = hsl.h() >= 180 - eps && hsl.h() <= 240 + eps;
      REQUIRE((warm || cool));
      REQUIRE(hsl.s() >= 0.5 - eps);
      REQUIRE(hsl.s() <= 1.0 + eps);
      REQUIRE(hsl.l() >= 0.3 - eps);
      REQUIRE(hsl.l() <= 0.7 + eps);
    }
  }

  SECTION("Refinement preserves CVD-aware min distance")
  {
    auto pal = Qualpal{}
                 .setInputColorspace({ 0, 360 }, { 0.4, 1.0 }, { 0.3, 0.85 })
                 .setCvd({ { "deutan", 1.0 } })
                 .generate(5);
    REQUIRE(pal.size() == 5);
    metrics::CIEDE2000 dE;
    std::vector<Lab> lab_normal;
    std::vector<Lab> lab_cvd;
    for (const auto& rgb : pal) {
      lab_normal.emplace_back(rgb);
      lab_cvd.emplace_back(simulateCvd(rgb, "deutan", 1.0));
    }
    double m = std::numeric_limits<double>::infinity();
    for (std::size_t i = 0; i < pal.size(); ++i) {
      for (std::size_t j = i + 1; j < pal.size(); ++j) {
        m = std::min(m,
                     std::min(dE(lab_normal[i], lab_normal[j]),
                              dE(lab_cvd[i], lab_cvd[j])));
      }
    }
    REQUIRE(m > 5.0);
  }
}

TEST_CASE("HSL input handles narrow and pinned axes", "[colorspace-degenerate]")
{
  using namespace qualpal::colors;

  SECTION("Pinned lightness produces a usable palette")
  {
    auto pal = qualpal::Qualpal{}
                 .setInputColorspace({ 0, 360 }, { 0.4, 1.0 }, { 0.5, 0.5 })
                 .generate(5);
    REQUIRE(pal.size() == 5);
    // All candidates were drawn with HSL l == 0.5. The selected palette
    // colors should round-trip to HSL lightness near 0.5.
    for (const auto& rgb : pal) {
      HSL hsl(rgb);
      REQUIRE(hsl.l() == Catch::Approx(0.5).margin(0.02));
    }
  }

  SECTION("Pinned saturation produces a usable palette")
  {
    auto pal = qualpal::Qualpal{}
                 .setInputColorspace({ 0, 360 }, { 0.7, 0.7 }, { 0.3, 0.7 })
                 .generate(5);
    REQUIRE(pal.size() == 5);
    for (const auto& rgb : pal) {
      HSL hsl(rgb);
      REQUIRE(hsl.s() == Catch::Approx(0.7).margin(0.02));
    }
  }

  SECTION("Very narrow lightness range still yields distinct colors")
  {
    auto pal = qualpal::Qualpal{}
                 .setInputColorspace({ 0, 360 }, { 0.5, 1.0 }, { 0.49, 0.51 })
                 .generate(4);
    REQUIRE(pal.size() == 4);
    for (std::size_t i = 0; i < pal.size(); ++i) {
      for (std::size_t j = i + 1; j < pal.size(); ++j) {
        REQUIRE(pal[i] != pal[j]);
      }
    }
  }
}

TEST_CASE("Multiple colorspace regions work", "[colorspace-regions]")
{
  using namespace qualpal::colors;
  const double eps = 1e-6;

  SECTION("Two disjoint regions in HSL")
  {
    // Warm colors (reds/oranges) and cool colors (blues/cyans)
    auto result = qualpal::Qualpal{}
                    .setInputColorspaceRegions(
                      {
                        { { 0, 60 }, { 0.5, 1.0 }, { 0.3, 0.7 } },
                        { { 180, 240 }, { 0.5, 1.0 }, { 0.3, 0.7 } },
                      },
                      qualpal::ColorspaceType::HSL)
                    .generate(6);

    REQUIRE(result.size() == 6);

    // All colors should be in the specified ranges
    for (const auto& color : result) {
      HSL hsl = color;
      bool in_warm = (hsl.h() >= 0 - eps && hsl.h() <= 60 + eps);
      bool in_cool = (hsl.h() >= 180 - eps && hsl.h() <= 240 + eps);
      REQUIRE((in_warm || in_cool));
      REQUIRE(hsl.s() >= 0.5 - eps);
      REQUIRE(hsl.s() <= 1.0 + eps);
      REQUIRE(hsl.l() >= 0.3 - eps);
      REQUIRE(hsl.l() <= 0.7 + eps);
    }
  }

  SECTION("Three regions with different lightness")
  {
    // Dark, medium, and light colors
    auto result = qualpal::Qualpal{}
                    .setInputColorspaceRegions(
                      {
                        { { 0, 360 }, { 0.6, 1.0 }, { 0.1, 0.3 } },
                        { { 0, 360 }, { 0.6, 1.0 }, { 0.4, 0.6 } },
                        { { 0, 360 }, { 0.6, 1.0 }, { 0.7, 0.9 } },
                      },
                      qualpal::ColorspaceType::HSL)
                    .generate(9);

    REQUIRE(result.size() == 9);

    for (const auto& color : result) {
      HSL hsl = color;
      bool in_dark = (hsl.l() >= 0.1 - eps && hsl.l() <= 0.3 + eps);
      bool in_medium = (hsl.l() >= 0.4 - eps && hsl.l() <= 0.6 + eps);
      bool in_light = (hsl.l() >= 0.7 - eps && hsl.l() <= 0.9 + eps);
      REQUIRE((in_dark || in_medium || in_light));
    }
  }

  SECTION("Overlapping regions in LCHab")
  {
    // Two overlapping regions to emphasize certain hue range
    auto result = qualpal::Qualpal{}
                    .setInputColorspaceRegions(
                      {
                        { { 0, 120 }, { 30, 60 }, { 40, 70 } },
                        { { 60, 180 }, { 30, 60 }, { 40, 70 } },
                      },
                      qualpal::ColorspaceType::LCHab)
                    .generate(5);

    REQUIRE(result.size() == 5);

    // All colors should be within the union of the regions
    for (const auto& color : result) {
      LCHab lch = color;
      REQUIRE(lch.h() >= 0 - eps);
      REQUIRE(lch.h() <= 180 + eps);
      REQUIRE(lch.c() >= 30 - eps);
      REQUIRE(lch.c() <= 60 + eps);
      REQUIRE(lch.l() >= 40 - eps);
      REQUIRE(lch.l() <= 70 + eps);
    }
  }

  SECTION("Single region via setInputColorspaceRegions")
  {
    // Should work the same as setInputColorspace
    auto result = qualpal::Qualpal{}
                    .setInputColorspaceRegions(
                      {
                        { { 0, 360 }, { 0.3, 0.8 }, { 0.4, 0.9 } },
                      },
                      qualpal::ColorspaceType::HSL)
                    .generate(5);

    REQUIRE(result.size() == 5);

    for (const auto& color : result) {
      HSL hsl = color;
      REQUIRE(hsl.s() >= 0.3 - eps);
      REQUIRE(hsl.s() <= 0.8 + eps);
      REQUIRE(hsl.l() >= 0.4 - eps);
      REQUIRE(hsl.l() <= 0.9 + eps);
    }
  }

  SECTION("Empty regions vector throws")
  {
    qualpal::Qualpal qp;
    REQUIRE_THROWS_AS(
      qp.setInputColorspaceRegions({}, qualpal::ColorspaceType::HSL),
      std::invalid_argument);
  }

  SECTION("Invalid ranges in region throw")
  {
    qualpal::Qualpal qp;
    // Saturation out of range for HSL
    REQUIRE_THROWS_AS(qp.setInputColorspaceRegions(
                        {
                          { { 0, 360 }, { -0.1, 0.8 }, { 0.4, 0.9 } },
                        },
                        qualpal::ColorspaceType::HSL),
                      std::invalid_argument);
  }
}

TEST_CASE("setInputColorspace delegates to setInputColorspaceRegions",
          "[colorspace-regions]")
{
  using namespace qualpal::colors;
  const double eps = 1e-6;

  // Both methods should produce the same result
  auto result1 = qualpal::Qualpal{}
                   .setInputColorspace({ 0, 180 }, { 0.5, 1.0 }, { 0.3, 0.7 })
                   .setColorspaceSize(500)
                   .generate(5);

  auto result2 = qualpal::Qualpal{}
                   .setInputColorspaceRegions(
                     {
                       { { 0, 180 }, { 0.5, 1.0 }, { 0.3, 0.7 } },
                     },
                     qualpal::ColorspaceType::HSL)
                   .setColorspaceSize(500)
                   .generate(5);

  REQUIRE(result1.size() == 5);
  REQUIRE(result2.size() == 5);

  // Both should respect the same constraints
  for (const auto& color : result1) {
    HSL hsl = color;
    REQUIRE(hsl.h() >= 0 - eps);
    REQUIRE(hsl.h() <= 180 + eps);
  }

  for (const auto& color : result2) {
    HSL hsl = color;
    REQUIRE(hsl.h() >= 0 - eps);
    REQUIRE(hsl.h() <= 180 + eps);
  }
}

TEST_CASE("CVD simulations are applied independently", "[cvd][qualpal]")
{
  using namespace qualpal;
  using namespace qualpal::colors;
  using namespace Catch::Matchers;

  SECTION("Multiple CVD types produce order-independent results")
  {
    // Create a palette with multiple CVD constraints
    std::vector<RGB> input = {
      RGB(1.0, 0.0, 0.0), // Red
      RGB(1.0, 0.5, 0.0), // Orange
      RGB(0.0, 1.0, 0.0), // Green
      RGB(0.0, 0.0, 1.0), // Blue
      RGB(1.0, 1.0, 0.0), // Yellow
      RGB(0.0, 1.0, 1.0), // Cyan
    };

    // Test with protan + deutan
    Qualpal qp1;
    qp1.setInputRGB(input);
    qp1.setCvd({ { "protan", 1.0 }, { "deutan", 1.0 } });
    auto palette1 = qp1.generate(3);

    // Test with deutan + protan (different order)
    Qualpal qp2;
    qp2.setInputRGB(input);
    qp2.setCvd({ { "deutan", 1.0 }, { "protan", 1.0 } });
    auto palette2 = qp2.generate(3);

    // Results should be identical (order-independent)
    REQUIRE(palette1.size() == 3);
    REQUIRE(palette2.size() == 3);
    for (size_t i = 0; i < 3; ++i) {
      REQUIRE_THAT(palette1[i].r(), WithinAbs(palette2[i].r(), 1e-10));
      REQUIRE_THAT(palette1[i].g(), WithinAbs(palette2[i].g(), 1e-10));
      REQUIRE_THAT(palette1[i].b(), WithinAbs(palette2[i].b(), 1e-10));
    }
  }

  SECTION("CVD constraints improve palette distinguishability for CVD viewers")
  {
    // Red and orange are close under protan simulation
    std::vector<RGB> input = {
      RGB(1.0, 0.0, 0.0), // Red
      RGB(1.0, 0.5, 0.0), // Orange
      RGB(0.0, 0.0, 1.0), // Blue
      RGB(0.0, 1.0, 1.0), // Cyan
    };

    // Without CVD constraints - might select red and orange
    Qualpal qp_no_cvd;
    qp_no_cvd.setInputRGB(input);
    auto palette_no_cvd = qp_no_cvd.generate(2);

    // With protan constraints - should prefer more distinct colors
    Qualpal qp_with_cvd;
    qp_with_cvd.setInputRGB(input);
    qp_with_cvd.setCvd({ { "protan", 1.0 } });
    auto palette_with_cvd = qp_with_cvd.generate(2);

    REQUIRE(palette_no_cvd.size() == 2);
    REQUIRE(palette_with_cvd.size() == 2);

    // Verify that CVD-aware palette maintains distinguishability under protan
    auto color1_cvd = simulateCvd(palette_with_cvd[0], "protan", 1.0);
    auto color2_cvd = simulateCvd(palette_with_cvd[1], "protan", 1.0);

    // Colors should be sufficiently different under CVD simulation
    double diff_r = std::abs(color1_cvd.r() - color2_cvd.r());
    double diff_g = std::abs(color1_cvd.g() - color2_cvd.g());
    double diff_b = std::abs(color1_cvd.b() - color2_cvd.b());
    double total_diff = diff_r + diff_g + diff_b;

    // Should have some meaningful difference (not collapsed to same color)
    REQUIRE(total_diff > 0.1);
  }

  SECTION("Empty CVD map behaves like no CVD constraints")
  {
    std::vector<RGB> input = {
      RGB(1.0, 0.0, 0.0),
      RGB(0.0, 1.0, 0.0),
      RGB(0.0, 0.0, 1.0),
      RGB(1.0, 1.0, 0.0),
    };

    Qualpal qp1;
    qp1.setInputRGB(input);
    auto palette1 = qp1.generate(2);

    Qualpal qp2;
    qp2.setInputRGB(input);
    qp2.setCvd({});
    auto palette2 = qp2.generate(2);

    REQUIRE(palette1.size() == 2);
    REQUIRE(palette2.size() == 2);

    // Should produce identical results
    for (size_t i = 0; i < 2; ++i) {
      REQUIRE_THAT(palette1[i].r(), WithinAbs(palette2[i].r(), 1e-10));
      REQUIRE_THAT(palette1[i].g(), WithinAbs(palette2[i].g(), 1e-10));
      REQUIRE_THAT(palette1[i].b(), WithinAbs(palette2[i].b(), 1e-10));
    }
  }

  SECTION("CVD severity of 0 is equivalent to no CVD")
  {
    std::vector<RGB> input = {
      RGB(1.0, 0.0, 0.0),
      RGB(0.0, 1.0, 0.0),
      RGB(0.0, 0.0, 1.0),
    };

    Qualpal qp1;
    qp1.setInputRGB(input);
    auto palette1 = qp1.generate(2);

    Qualpal qp2;
    qp2.setInputRGB(input);
    qp2.setCvd({ { "protan", 0.0 }, { "deutan", 0.0 } });
    auto palette2 = qp2.generate(2);

    REQUIRE(palette1.size() == 2);
    REQUIRE(palette2.size() == 2);

    // Should produce identical results
    for (size_t i = 0; i < 2; ++i) {
      REQUIRE_THAT(palette1[i].r(), WithinAbs(palette2[i].r(), 1e-10));
      REQUIRE_THAT(palette1[i].g(), WithinAbs(palette2[i].g(), 1e-10));
      REQUIRE_THAT(palette1[i].b(), WithinAbs(palette2[i].b(), 1e-10));
    }
  }
}

#include "GameCore/Fractal/Instance.hpp"

#include <array>
#include <iostream>
#include <memory>
#include <stdexcept>

namespace {
using namespace Simulation::Fractal;
using GameCore::Fractal::Instance;
using GameCore::Fractal::EstimateDirection;

void check(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}

std::int64_t checksum(const Instance& f, bool borders = true) {
    std::int64_t sum = 0, index = 0;
    for (Id x = 0; x < f.columns + borders; ++x)
        for (Id y = 0; y < f.rows + borders; ++y)
            sum += ++index * f.samples[x][y];
    return sum;
}

void lifecycle() {
    GameCore::Random rng;
    auto f = std::make_unique<Instance>();
    check(f->width == -1 && f->height == -1 && !f->flags && f->columns == -1 && f->rows == -1 &&
          f->x_exp == -1 && f->y_exp == -1 && f->GetHeight(0, 0) == 0, "fractal defaults");
    f->Initialize(8, 4, 0, rng, wrap_x, nullptr, 2, 2);
    const auto before = f->samples;
    f->Destroy();
    check(f->width == 8 && f->height == 4 && f->flags == wrap_x && f->samples == before, "destroy stub");
    f->Reset();
    check(f->width == -1 && f->height == -1 && f->columns == -1 && f->rows == -1 &&
          !f->flags && f->x_exp == -1 && f->y_exp == -1 && f->scale_x == 500 &&
          f->scale_y == 1000 && f->samples == before, "reset preserves scales and storage");
    f.reset();
    check(rng.calls == 20, "lifetime operations preserve RNG");
}

void lattice() {
    Instance f;
    GameCore::Random rng;
    rng.Initialize(1);
    f.Initialize(8, 8, 0, rng, wrap_x, nullptr, 2, 2);
    check(f.samples == std::vector<std::vector<Id>>{
              {65,85,62,113,150}, {97,69,84,114,131}, {99,144,167,162,160},
              {99,122,134,158,179}, {65,0,62,0,150}} &&
          rng.calls == 20 && rng.seed == 3823029677u, "X-major draws, wrap copied before last pass");
    check(f.GetHeight(1, 1) == 79 && f.GetHeight(7, 7) == 121 &&
          f.GetHeight(-1, 0) == 0 && f.GetHeight(0, -1) == 0 &&
          f.GetHeight(8, 0) == 0 && f.GetHeight(0, 8) == 0, "interpolation and bounds");
    rng.Initialize(3);
    f.Initialize(16, 16, 1, rng, wrap_x | wrap_y | center_rift, nullptr, 4, 4);
    check(checksum(f) == 1030090 && rng.calls == 256 && rng.seed == 1512972035,
          "both rift bands attenuate at each resolution");
    rng.Initialize(3);
    f.Initialize(44, 26, 2, rng, wrap_x | invert);
    check(f.columns == 128 && f.rows == 64 && f.scale_x == 2909 && f.scale_y == 2461 &&
          checksum(f) == 4939922252LL && rng.seed == 3107942275u && rng.calls == 8320,
          "default exponents, truncated scales and inversion excluding boundaries");
}

void hints() {
    Instance f;
    GameCore::Random rng;
    constexpr std::array<std::uint8_t, 6> hints{0,100,200,50,150,250};
    rng.Initialize(7);
    f.InitializeHinted(4, 2, -5, rng, hints, 0, polar, nullptr, 2, 1);
    check(f.flags == 0 && rng.calls == 9 && rng.seed == 523310796 &&
          f.samples == std::vector<std::vector<Id>>{
              {0,63,50},{5,32,80},{100,124,150},{156,173,198},{200,176,250}},
          "hints supplied in row order, count ignored, polar cleared");
    rng.Initialize(12);
    f.InitializeInternal(4, 2, 0, rng, hints, 2, polar, nullptr, 2, 1);
    check(f.flags == polar && rng.calls == 9 && rng.seed == 1863541261 &&
          f.samples == std::vector<std::vector<Id>>{{0,0,0},{57,22,63},{0,0,0},{24,2,5},{0,0,0}},
          "polar reset precedes the midpoint draws");
    constexpr std::array<std::uint8_t,4> data{0,50,100,255};
    rng.Initialize(12);
    f.InitializeHinted(2, 2, 10, rng, data, 4, wrap_x | wrap_y | percent, nullptr, 1, 1);
    check(!rng.calls && rng.seed == 12 && f.GetHeight(1, 1) == 99 && f.GetHeight(1, 0) == 19 &&
          f.GetHeightFromPercent(-1) == 0 && f.GetHeightFromPercent(1) == 0 &&
          f.GetHeightFromPercent(25) == 50 && f.GetHeightFromPercent(50) == 100 &&
          f.GetHeightFromPercent(75) == 254 && f.GetHeightFromPercent(105) == 255,
          "no seed draws, percent output distinct from strict-less-than percentile search");
    f.samples[0][0] = -1;
    f.samples[0][1] = 300;
    check(f.GetHeight(0, 0) == 0 && f.GetHeight(0, 1) == 99, "clipping before percent conversion");
    bool rejected = false;
    try { f.InitializeHinted(2, 2, 1, rng, data, 4, 0, nullptr, 1, 1); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && !rng.calls, "short hints rejected before draws");
    rejected = false;
    try { f.Initialize(0, 3, 2, rng, 0); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected && !rng.calls, "invalid dimensions do not draw");
}

void tectonics() {
    GameCore::Random rng;
    Instance f, rift;
    std::vector<std::uint8_t> flat(33 * 3, 160);
    f.InitializeHinted(32, 2, 1, rng, flat, 99, 0, nullptr, 5, 1);
    check(f.YieldX(-33) == -1 && f.YieldX(-1) == 31 && f.YieldX(0) == 0 &&
          f.YieldX(31) == 31 && f.YieldX(32) == 0 && f.YieldX(65) == 33, "single wrap");
    rift.InitializeHinted(32, 2, 1, rng, flat, 99, 0, nullptr, 5, 1);
    rift.samples[24] = {128, 63, 255};
    f.TectonicAction(rift);
    check(f.samples[0] == std::vector<Id>{0,20,30} && f.samples[32] == f.samples[0] &&
          f.samples[16][0] == 160 && f.samples[15][0] == 150 && f.samples[31][0] == 10 &&
          f.samples[30][1] == 0 && f.samples[3][2] == 0, "signed truncation, both sides and final seam");
    f.InitializeHinted(32, 2, 1, rng, flat, 99, invert, &rift, 5, 1);
    check(f.samples[0][0] == 255 && f.samples[32][0] == 0 && f.samples[0][2] == 30 && !rng.calls,
          "tectonics precede interior inversion");
}

void ridges() {
    check(EstimateDirection(0, 0) == -1 && EstimateDirection(0, 1) == 0 &&
          EstimateDirection(1, 0) == 1 && EstimateDirection(0, -1) == 2 &&
          EstimateDirection(-1, -1) == 3 && EstimateDirection(-1, 1) == 4,
          "strict score, first tie and repeated last vector");
    Instance f;
    GameCore::Random rng;
    std::vector<std::uint8_t> flat(17 * 17, 80);
    f.InitializeHinted(16, 16, 4, rng, flat, 289, 0, nullptr, 4, 4);
    const auto original = f.samples;
    rng.Initialize(2);
    f.RidgeBuilder(rng, 1, 0, 3, 2);
    check(rng.seed == 2349147094u && rng.calls == 28 && checksum(f, false) == 3699801 &&
          f.samples[16][0] == 80 && f.samples[0][16] == 80,
          "minimum three seeds with retries, no noise, unchanged borders");
    f.samples = original;
    rng.Initialize(2);
    f.RidgeBuilder(rng, 3, -1, 3, 2);
    check(rng.seed == 3594257622u && rng.calls == 796 && checksum(f, false) == 3612484,
          "one draw per seed per interior sample, directional bias and weighted blend");
    rng.Initialize(4);
    f.RidgeBuilder(rng, 3, 0, 0, 0);
    check(checksum(f, false) == 0 && rng.calls == 23 && rng.seed == 838040063,
          "zero weights still place seeds");
    f.Initialize(1, 1, 0, rng, 0, nullptr, 0, 0);
    bool rejected = false;
    try { f.RidgeBuilder(rng, 3, 0, 1, 0); }
    catch (const std::domain_error&) { rejected = true; }
    check(rejected, "saturated retry grid");
}
} // namespace

int main() try {
    lifecycle();
    lattice();
    hints();
    tectonics();
    ridges();
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Fractal/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>
#include <limits>
#include <stdexcept>

namespace GameCore::Fractal {
using enum Simulation::Fractal::Flags;
namespace {
using UInt = std::uint32_t;
struct Seed { Id q, r, bias, direction, strength; };

// Both wrapped axes use the same two bands. Apply these before drawing
// each finer lattice, including the initial (all-zero) pass.
template<class Sample>
void attenuate(Id size, Id extent, Sample sample) {
    for (Id i = 0; i <= extent; ++i) {
        for (Id j = 0; j < size / 6; ++j) {
            const Id divisor = 1 + std::abs(size / 12 - j);
            sample(i, j) /= divisor;
            sample(i, j + size / 2) /= divisor;
        }
    }
}
} // namespace

// Linux XP2 RVA 0x2d32a60
Id EstimateDirection(Id dq, Id dr) {
    // The last entry repeats direction 3 in this build.
    constexpr double vectors[6][2] = {{.5, .866025}, {1, 0}, {.5, -.866025},
                                      {-.5, -.866025}, {-1, 0}, {-.5, -.866025}};
    Id result = -1;
    double best = 0;
    for (Id i = 0; i < 6; ++i) {
        const double score = dq * vectors[i][0] + dr * vectors[i][1];
        if (score > best) {
            result = i;
            best = score;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2d32ad0
Instance::Instance() : width(-1), height(-1), flags(0), columns(-1), rows(-1), x_exp(-1), y_exp(-1) {}

// Linux XP2 RVA 0x2d32af0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2d32b00
void Instance::Destroy() {}

// Linux XP2 RVA 0x2d32b10
void Instance::Reset() {
    width = height = columns = rows = x_exp = y_exp = -1;
    flags = 0;
}

// Linux XP2 RVA 0x2d32b30
void Instance::Initialize(Id w, Id h, Id grain, GameCore::Random& rng, Id options, const Instance* rift,
                          Id exp_x, Id exp_y) {
    InitializeInternal(w, h, grain, rng, {}, 0, options, rift, exp_x, exp_y);
}

// Linux XP2 RVA 0x2d32b70
void Instance::InitializeInternal(Id w, Id h, Id grain, GameCore::Random& rng,
                                  std::span<const std::uint8_t> hints, Id, Id options,
                                  const Instance* rift, Id exp_x, Id exp_y) {
    Reset();
    x_exp = exp_x < 0 ? 7 : exp_x;
    y_exp = exp_y < 0 ? 6 : exp_y;
    if (w <= 0 || h <= 0 || x_exp > 7 || y_exp > 7)
        throw std::invalid_argument("invalid fractal dimensions");
    columns = 1 << x_exp;
    rows = 1 << y_exp;
    samples.assign(columns + 1, std::vector<Id>(rows + 1));
    width = w;
    height = h;
    flags = options;
    scale_x = columns * 1000 / width;
    scale_y = rows * 1000 / height;

    const Id limit = std::min(x_exp, y_exp);
    const Id first = std::clamp(Id(UInt(limit) - UInt(grain)), 0, limit);
    const Id hint_width = (columns >> first) + !(flags & wrap_x);
    const Id hint_height = (rows >> first) + !(flags & wrap_y);
    // XP2 uses the pointer alone. Validate the backing extent independently
    // of the ignored count argument before dereferencing supplied hints.
    if (hints.data() && hints.size() < std::size_t(hint_width * hint_height))
        throw std::invalid_argument("short fractal hint buffer");

    for (Id pass = first; pass >= 0; --pass) {
        for (Id x = 0; x <= columns; ++x) {
            if (flags & wrap_y) samples[x][rows] = samples[x][0];
            else if (flags & polar) samples[x][0] = samples[x][rows] = 0;
        }
        for (Id y = 0; y <= rows; ++y) {
            if (flags & wrap_x) samples[columns][y] = samples[0][y];
            else if (flags & polar) samples[0][y] = samples[columns][y] = 0;
        }
        if (flags & center_rift) {
            if (flags & wrap_y)
                attenuate(rows, columns, [&](Id x, Id y) -> Id& { return samples[x][y]; });
            if (flags & wrap_x)
                attenuate(columns, rows, [&](Id y, Id x) -> Id& { return samples[x][y]; });
        }

        const Id step = 1 << pass;
        const Id spread = 1 << (8 - first + pass);
        for (Id x = 0; x < columns + !(flags & wrap_x); x += step) {
            for (Id y = 0; y < rows + !(flags & wrap_y); y += step) {
                if (pass == first) {
                    samples[x][y] = hints.data() ? hints[(y / step) * hint_width + x / step]
                                                : rng.Get(256);
                    continue;
                }
                Id average;
                if ((x & step) && (y & step)) {
                    average = (samples[x-step][y-step] + samples[x+step][y-step] +
                               samples[x-step][y+step] + samples[x+step][y+step]) >> 2;
                } else if (x & step) {
                    average = (samples[x-step][y] + samples[x+step][y]) >> 1;
                } else if (y & step) {
                    average = (samples[x][y-step] + samples[x][y+step]) >> 1;
                } else continue;
                samples[x][y] = std::clamp(average + rng.Get(spread) - spread / 2, 0, 255);
            }
        }
    }
    if (rift) TectonicAction(*rift);
    if (flags & invert)
        for (Id x = 0; x < columns; ++x)
            for (Id y = 0; y < rows; ++y) samples[x][y] = 255 - samples[x][y];
}

// Linux XP2 RVA 0x2d33430
void Instance::InitializeHinted(Id w, Id h, Id grain, GameCore::Random& rng, std::span<const std::uint8_t> hints,
                                Id count, Id options, const Instance* rift, Id exp_x, Id exp_y) {
    InitializeInternal(w, h, grain, rng, hints, count, options & ~polar, rift, exp_x, exp_y);
}

// Linux XP2 RVA 0x2d33470
void Instance::TectonicAction(const Instance& rift) {
    for (Id y = 0; y <= rows; ++y) {
        for (Id i = 0; i < 16; ++i) {
            const Id center = Id(UInt(rift.samples.at(3 * (columns / 4)).at(y)) * UInt(columns)
                                 - 128u * UInt(columns)) / 1024;
            const Id right = YieldX(center + i);
            const Id left = YieldX(center - i);
            auto& a = samples.at(right)[y];
            a = Id(UInt(a) * UInt(i)) / 16;
            auto& b = samples.at(left)[y];
            b = Id(UInt(b) * UInt(i)) / 16;
        }
    }
    for (Id y = 0; y <= rows; ++y) samples[columns][y] = samples[0][y];
}

// Linux XP2 RVA 0x2d335d0
Id Instance::GetHeight(Id x, Id y) const {
    if (x < 0 || y < 0 || x >= width || y >= height) return 0;
    const Id sx = x * scale_x, sy = y * scale_y;
    const Id i = std::min(sx / 1000, columns - 1);
    const Id j = std::min(sy / 1000, rows - 1);
    if (UInt(i | j) > 255) return 0;
    const UInt dx = sx - i * 1000, dy = sy - j * 1000;
    const auto row = [&](Id r) {
        return (1000 - dx) * UInt(samples[i][r]) + dx * UInt(samples[i+1][r]);
    };
    const Id value = Id(row(j) * (1000 - dy) + row(j+1) * dy) / 1000000;
    const Id clipped = std::clamp(value, 0, 255);
    return flags & percent ? clipped * 100 >> 8 : clipped;
}

// Linux XP2 RVA 0x2d33700
Id Instance::GetHeightFromPercent(Id value) const {
    value = std::clamp(value, 0, 100);
    Id low = 0, high = 255, probe = value * 255 / 100;
    while (probe != low) {
        Id below = 0;
        for (Id x = 0; x < columns; ++x)
            for (Id y = 0; y < rows; ++y) below += samples[x][y] < probe;
        if (below * 100 / (columns * rows) > value) high = probe;
        else low = probe;
        probe = (low + high) / 2;
    }
    return probe;
}

// Linux XP2 RVA 0x2d33810
Id Instance::YieldX(Id x) const {
    if (x < 0) return x + columns;
    return x >= columns ? x - columns : x;
}

// Linux XP2 RVA 0x2d33830
void Instance::RidgeBuilder(GameCore::Random& rng, Id seed_count, Id ridge_flags, Id ridge_weight,
                            Id fractal_weight) {
    if (columns <= 0 || rows <= 0) throw std::logic_error("ridges require an initialized fractal");
    std::vector<Seed> seeds;
    seed_count = std::max(seed_count, 3);
    seeds.reserve(seed_count);
    const auto crowded = [&](Id q, Id r) {
        return std::ranges::any_of(seeds, [&](const Seed& other) {
            return Simulation::Hexspace::Distance(q - other.q, r - other.r) <= 6;
        });
    };
    for (Id i = 0; i < seed_count; ++i) {
        const Id r = rng.Get(rows);
        Seed seed{Simulation::Hexspace::PlotXToX(rng.Get(columns), r), r, 0, 0, 0};
        if (rng.Get(7) >= 3) seed.bias = rng.Get(7) - 3;
        seed.direction = rng.Get(6);
        if (rng.Get(8) >= 4) seed.strength = rng.Get(8) - 4;
        Id retries = 0;
        while (crowded(seed.q, seed.r)) {
            // XP2 would loop forever on a saturated grid. Only reject when
            // no legal retry coordinate exists, never cap a feasible search.
            if (++retries == columns * rows) {
                bool available = false;
                for (Id x = 0; !available && x < columns; ++x)
                    for (Id y = 0; !available && y < rows; ++y) available = !crowded(x, y);
                if (!available) throw std::domain_error("no separated ridge seed available");
                retries = 0;
            }
            // Retries draw X first and use the raw draw as axial X.
            seed.q = rng.Get(columns);
            seed.r = rng.Get(rows);
        }
        seeds.push_back(seed);
    }

    const Id weight = std::max(Id(UInt(ridge_weight) + UInt(fractal_weight)), 1);
    for (Id x = 0; x < columns; ++x) {
        for (Id y = 0; y < rows; ++y) {
            const Id q = Simulation::Hexspace::PlotXToX(x, y);
            Id nearest = std::numeric_limits<Id>::max(), second = nearest;
            for (const Seed& seed : seeds) {
                Id distance = Simulation::Hexspace::Distance(q - seed.q, y - seed.r);
                if (ridge_flags) {
                    distance += seed.bias + rng.Get(3);
                    const Id dir = EstimateDirection(seed.q - q, seed.r - y);
                    if (dir == seed.direction) distance -= seed.strength;
                    else if (dir == (seed.direction + 3) % 6) distance += seed.strength;
                    distance = std::max(distance, 1);
                }
                if (distance < nearest) {
                    second = nearest;
                    nearest = distance;
                } else second = std::min(second, distance);
            }
            const Id ridge = nearest * 255 / second;
            samples[x][y] = Id(UInt(ridge) * UInt(ridge_weight) +
                               UInt(samples[x][y]) * UInt(fractal_weight)) / weight;
        }
    }
}

} // namespace GameCore::Fractal

namespace Simulation::Fractal {
void InitializeMap(GameCore::Fractal::Instance& fractal, GameCore::Map::Terrain::Builder& terrain, Id grain, Id extra_flags,
                   const GameCore::Fractal::Instance* rift, Id exp_x, Id exp_y) {
    const auto [width, height] = terrain.world.build.yields.map.GetGridDimensions();
    fractal.Initialize(width, height, grain, terrain.GetRandom(), terrain.GetFractalFlags() | extra_flags,
                       rift, exp_x, exp_y);
}

} // namespace Simulation::Fractal

#pragma once

#include "GameCore/Random.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace GameCore::Map::Terrain { struct Builder; }

namespace Simulation::Fractal {

using Id = std::int32_t;
enum Flags : Id { wrap_x = 1, wrap_y = 2, percent = 4, polar = 8, center_rift = 16, invert = 32 };

} // namespace Simulation::Fractal

namespace GameCore::Fractal {
using Simulation::Fractal::Id;

[[nodiscard]] Id EstimateDirection(Id dq, Id dr);

struct Instance {
    Id width, height, flags;
    Id columns, rows, x_exp, y_exp;
    Id scale_x = 0, scale_y = 0;
    // The last column and row are interpolation samples, including on wrapping maps.
    std::vector<std::vector<Id>> samples;

    Instance();
    ~Instance();
    void Destroy();
    void Reset();
    void Initialize(Id width, Id height, Id grain, GameCore::Random&, Id flags, const Instance* rift = nullptr,
                    Id x_exp = -1, Id y_exp = -1);
    void InitializeHinted(Id width, Id height, Id grain, GameCore::Random&, std::span<const std::uint8_t> hints,
                          Id hint_count, Id flags, const Instance* rift = nullptr,
                          Id x_exp = -1, Id y_exp = -1);
    void InitializeInternal(Id width, Id height, Id grain, GameCore::Random&, std::span<const std::uint8_t> hints,
                            Id hint_count, Id flags, const Instance* rift, Id x_exp, Id y_exp);
    void TectonicAction(const Instance& rift);
    [[nodiscard]] Id GetHeight(Id x, Id y) const;
    [[nodiscard]] Id GetHeightFromPercent(Id value) const;
    [[nodiscard]] Id YieldX(Id x) const;
    void RidgeBuilder(GameCore::Random&, Id seed_count, Id ridge_flags, Id ridge_weight, Id fractal_weight);
};

} // namespace GameCore::Fractal

namespace Simulation::Fractal {
// Map scripts can use the live geometry and map RNG without copying either.
void InitializeMap(GameCore::Fractal::Instance&, GameCore::Map::Terrain::Builder&, Id grain, Id extra_flags = 0,
                   const GameCore::Fractal::Instance* rift = nullptr, Id x_exp = -1, Id y_exp = -1);

} // namespace Simulation::Fractal

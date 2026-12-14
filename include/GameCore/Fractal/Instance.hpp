#pragma once

#include "GameCore/Random.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace c6::terrain { struct Builder; }

namespace c6::fractal {

using Id = std::int32_t;
enum Flags : Id { wrap_x = 1, wrap_y = 2, percent = 4, polar = 8, center_rift = 16, invert = 32 };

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
    void Initialize(Id width, Id height, Id grain, Random&, Id flags, const Instance* rift = nullptr,
                    Id x_exp = -1, Id y_exp = -1);
    void InitializeHinted(Id width, Id height, Id grain, Random&, std::span<const std::uint8_t> hints,
                          Id hint_count, Id flags, const Instance* rift = nullptr,
                          Id x_exp = -1, Id y_exp = -1);
    void InitializeInternal(Id width, Id height, Id grain, Random&, std::span<const std::uint8_t> hints,
                            Id hint_count, Id flags, const Instance* rift, Id x_exp, Id y_exp);
    void TectonicAction(const Instance& rift);
    [[nodiscard]] Id GetHeight(Id x, Id y) const;
    [[nodiscard]] Id GetHeightFromPercent(Id value) const;
    [[nodiscard]] Id YieldX(Id x) const;
    void RidgeBuilder(Random&, Id seed_count, Id ridge_flags, Id ridge_weight, Id fractal_weight);
};

// Map scripts can use the live geometry and map RNG without copying either.
void InitializeMap(Instance&, terrain::Builder&, Id grain, Id extra_flags = 0,
                   const Instance* rift = nullptr, Id x_exp = -1, Id y_exp = -1);

} // namespace c6::fractal

#pragma once

#include <cstdint>

namespace GameCore {
// GameCoreTypes.h:434. Named classes are hashes. A resolved row index
// can also occupy the same unsigned word.
enum class UnitPromotionClassTypes : std::uint32_t {
    NO_PROMOTION_CLASS = UINT32_MAX,
    PROMOTION_CLASS_HEAVY_CAVALRY = 0x15780fde,
    PROMOTION_CLASS_GIANT_DEATH_ROBOT = 0x7c2e488b,
    PROMOTION_CLASS_LIGHT_CAVALRY = 0xf056b486,
    PROMOTION_CLASS_MONK = 0xf8a352ea,
    PROMOTION_CLASS_RANGED = 0x99e11a9f,
    PROMOTION_CLASS_RECON = 0x30fa72c3,
    PROMOTION_CLASS_ROCK_BAND = 0xf3d8b4e2,
    PROMOTION_CLASS_SIEGE = 0x1ccacbf9,
    PROMOTION_CLASS_VAMPIRE = 0x0d3ca786,
};

struct HashID {
    std::uint32_t ID = UINT32_MAX;
    HashID() = default;
    HashID(std::uint32_t id);
    HashID(std::int32_t id);
    [[nodiscard]] bool IsValid() const;
    void SetInvalid();
    operator std::uint32_t() const;
};
}

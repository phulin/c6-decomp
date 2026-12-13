#pragma once

#include "c6/production.hpp"

namespace c6 {

namespace found_city { struct Plot; }
namespace world { struct Fallout; }

[[nodiscard]] bool IsHash(std::uint32_t id) noexcept;
[[nodiscard]] std::int32_t DistrictTypeIndex(std::span<const ZoningDefinition> definitions, std::int32_t type);

// Bind to one city. Domain and fallout writes update the live plot arrays when supplied.
// Keep these references valid while the queue is bound.
struct PillageEffects {
    using Index = std::int32_t;
    const Map& map;
    bool editable_map = true; // Buildings can signal even when EditMap is unavailable.
    std::span<found_city::Plot> plots{};
    world::Fallout* fallout = nullptr;
    std::optional<Index> building_repair_percent{}; // Shared with districts. Otherwise use DistrictProduction.
    std::function<bool(Index building)> bridge{};
    std::function<void(ProductionItem, Index plot, Index actor)> notify{}; // Owner, 0x0cfc1e1c
    std::function<void(Index building, bool pillaged)> building_changed{};
    std::function<void(Index building, Index plot, bool pillaged)> report_building{}; // 0xe66012a7, 0x51330671
    std::function<void(Index plot)> update_appeal{}, disable_canal{};
    std::function<void(DistrictWork&)> district_pillaged{};
};

} // namespace c6

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::HashID
namespace GameCore {
class HashID {
public:
    uint ID;  // offset 0x0
private:
    enum class  : uint { MAX_INDEX = 2047, INVALID = -1, };
public:
    // No separate body
    HashID();
    // XP2 declaration 0x264cca0
    HashID(uint id);
    // XP2 declaration 0x27807f0
    HashID(int id);
    // XP2 declaration 0x2d98960  stock other-body
    bool IsValid() const;
    // XP2 declaration 0x2817890
    void SetInvalid();
    // XP2 declaration 0x270bba0
    operator unsigned int() const;
};
}
#endif // XP2 scaffold

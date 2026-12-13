#pragma once

#include "c6/initialization.hpp"

namespace c6 { struct DistrictWork; struct RebaseMember; }
namespace c6::found_city { struct Record; }
namespace c6::world { struct Fallout; }

namespace c6::player_effects {

using initialization::Id;
using initialization::Hash;
using initialization::Player;

// Values returned by the argument processor. RandomEventType and TerrainType
// have passed their respective definition lookups. Amount is still signed Q8.
struct Arguments {
    Id random_event_type = -1, terrain_type = -1, amount_q8 = 0;
    bool ignore = false, no_damage = false;
    std::string resource_usage_type{};
};

[[nodiscard]] Id NameToResourceUsageType(Hash hash);
[[nodiscard]] Id AsInt(Id amount_q8);

struct AdjustDistrictAirSlots {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;
};

struct GrantAirSlots {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RebaseMember&) const;
    bool Remove(RebaseMember&) const;
};

struct CityRecommissionReactor {
    bool Initialize() const;
    bool Apply(const found_city::Record&, world::Fallout&) const;
    bool Remove(const found_city::Record&) const;
};

struct AdjustPlayerRandomEventsAvoided {
    Id event = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustPlayerTerrainWorkImpassableModifier {
    bool ignore = false;
    Id terrain = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

struct AdjustRandomEventNoUnitDamage {
    Id event = -1;
    bool enabled = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const Player::EventIndex& = {}) const;
    bool Remove(Player&, const Player::EventIndex& = {}) const;
};

struct AdjustRandomEventModifiedDamageOpposingPlayer {
    Id event = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const Player::EventIndex& = {}) const;
    bool Remove(Player&, const Player::EventIndex& = {}) const;
};

struct AdjustCO2GenerationReduction {
    Id amount = 0, usage = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
};

} // namespace c6::player_effects

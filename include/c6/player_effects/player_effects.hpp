#pragma once

#include "xp2/types.hpp"

#include "c6/initialization/initialization.hpp"

namespace c6 { struct PlayerDistrictProduction; }
namespace c6::civics { struct PlayerCulture; }
namespace c6 { struct DistrictWork; struct RebaseMember; }
namespace c6::found_city { struct Record; }
namespace c6::modifiers { class ArgumentProcessor; }
namespace c6::movement { struct Placement; struct PlacementPlayer; }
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

struct AdjustFeaturePrereq {
    Id civic = -1, feature = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, std::span<const std::string> features,
                    std::span<const std::string> civics);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    // XP2 declaration 0x234c170
    static const char * GetTypeName();
    // XP2 declaration 0x234c180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431c30
    void Destruct();
    // XP2 declaration 0x2489a40
    static void Construct();
};

struct PlayerAdjustFeatureRequiredForSpecialtyDistricts {
    Id feature = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, std::span<const std::string> features);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x236fe90
    static const char * GetTypeName();
    // XP2 declaration 0x236fea0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434ba0
    void Destruct();
    // XP2 declaration 0x24f5bd0
    static void Construct();
};

struct PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity {
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;

public:
    // XP2 declaration 0x23700e0
    static const char * GetTypeName();
    // XP2 declaration 0x23700f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434c00
    void Destruct();
    // XP2 declaration 0x24f6bd0
    static void Construct();
};

struct AdjustPlayerEmbarkUnitPass {
    Id unit = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, const movement::Placement&);
    bool Apply(movement::PlacementPlayer&) const;
    bool Remove(movement::PlacementPlayer&) const;

public:
    // XP2 declaration 0x234e4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234e4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432020
    void Destruct();
    // XP2 declaration 0x2494180
    static void Construct();
};

struct AdjustDistrictAirSlots {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

public:
    // XP2 declaration 0x234a0c0
    static const char * GetTypeName();
    // XP2 declaration 0x234a0d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431860
    void Destruct();
    // XP2 declaration 0x2480e30
    static void Construct();
};

struct GrantAirSlots {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RebaseMember&) const;
    bool Remove(RebaseMember&) const;

public:
    // XP2 declaration 0x23699e0
    static const char * GetTypeName();
    // XP2 declaration 0x23699f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434350
    void Destruct();
    // XP2 declaration 0x24e1f00
    static void Construct();
};

struct CityRecommissionReactor {
    bool Initialize() const;
    bool Apply(const found_city::Record&, world::Fallout&) const;
    bool Remove(const found_city::Record&) const;

public:
    // XP2 declaration 0x23d98e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d98f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438850
    void Destruct();
    // XP2 declaration 0x2618430
    static void Construct();
};

struct AdjustPlayerRandomEventsAvoided {
    Id event = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    // XP2 declaration 0x23d4220
    static const char * GetTypeName();
    // XP2 declaration 0x23d4230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437f40
    void Destruct();
    // XP2 declaration 0x26025d0
    static void Construct();
};

struct AdjustPlayerTerrainWorkImpassableModifier {
    bool ignore = false;
    Id terrain = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    // XP2 declaration 0x23d53f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24380c0
    void Destruct();
    // XP2 declaration 0x2606700
    static void Construct();
};

struct AdjustRandomEventNoUnitDamage {
    Id event = -1;
    bool enabled = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const Player::EventIndex& = {}) const;
    bool Remove(Player&, const Player::EventIndex& = {}) const;

public:
    // XP2 declaration 0x23d63d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d63e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438220
    void Destruct();
    // XP2 declaration 0x260a220
    static void Construct();
};

struct AdjustRandomEventModifiedDamageOpposingPlayer {
    Id event = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const Player::EventIndex& = {}) const;
    bool Remove(Player&, const Player::EventIndex& = {}) const;

public:
    // XP2 declaration 0x23d62b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d62c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438200
    void Destruct();
    // XP2 declaration 0x2609cc0
    static void Construct();
};

struct AdjustCO2GenerationReduction {
    Id amount = 0, usage = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    // XP2 declaration 0x23ce2f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437530
    void Destruct();
    // XP2 declaration 0x25e7f40
    static void Construct();
};

} // namespace c6::player_effects

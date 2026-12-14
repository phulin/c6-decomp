#pragma once

#include "c6/initialization.hpp"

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
};

struct PlayerAdjustFeatureRequiredForSpecialtyDistricts {
    Id feature = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, std::span<const std::string> features);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;
};

struct PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity {
    bool Initialize(const modifiers::ArgumentProcessor&);
    bool Apply(PlayerDistrictProduction&) const;
    bool Remove(PlayerDistrictProduction&) const;
};

struct AdjustPlayerEmbarkUnitPass {
    Id unit = -1;
    bool Initialize(const modifiers::ArgumentProcessor&, const movement::Placement&);
    bool Apply(movement::PlacementPlayer&) const;
    bool Remove(movement::PlacementPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEmbarkUnitPass
public:
    // XP2 declaration 0x2432020
    virtual ~AdjustPlayerEmbarkUnitPass();  // virtual slot 0
    // XP2 declaration 0x2494180
    AdjustPlayerEmbarkUnitPass();
    // XP2 declaration 0x234e4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234e4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustDistrictAirSlots {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(DistrictWork&) const;
    bool Remove(DistrictWork&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictAirSlots
public:
    // XP2 declaration 0x2431860
    virtual ~AdjustDistrictAirSlots();  // virtual slot 0
    // XP2 declaration 0x2480e30
    AdjustDistrictAirSlots();
    // XP2 declaration 0x234a0c0
    static const char * GetTypeName();
    // XP2 declaration 0x234a0d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantAirSlots {
    Id amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(RebaseMember&) const;
    bool Remove(RebaseMember&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAirSlots
public:
    // XP2 declaration 0x2434350
    virtual ~GrantAirSlots();  // virtual slot 0
    // XP2 declaration 0x24e1f00
    GrantAirSlots();
    // XP2 declaration 0x23699e0
    static const char * GetTypeName();
    // XP2 declaration 0x23699f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CityRecommissionReactor {
    bool Initialize() const;
    bool Apply(const found_city::Record&, world::Fallout&) const;
    bool Remove(const found_city::Record&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::CityRecommissionReactor
public:
    // XP2 declaration 0x2438850
    virtual ~CityRecommissionReactor();  // virtual slot 0
    // XP2 declaration 0x2618430
    CityRecommissionReactor();
    // XP2 declaration 0x23d98e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d98f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerRandomEventsAvoided {
    Id event = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomEventsAvoided
public:
    // XP2 declaration 0x2437f40
    virtual ~AdjustPlayerRandomEventsAvoided();  // virtual slot 0
    // XP2 declaration 0x26025d0
    AdjustPlayerRandomEventsAvoided();
    // XP2 declaration 0x23d4220
    static const char * GetTypeName();
    // XP2 declaration 0x23d4230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustPlayerTerrainWorkImpassableModifier {
    bool ignore = false;
    Id terrain = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerTerrainWorkImpassableModifier
public:
    // XP2 declaration 0x24380c0
    virtual ~AdjustPlayerTerrainWorkImpassableModifier();  // virtual slot 0
    // XP2 declaration 0x2606700
    AdjustPlayerTerrainWorkImpassableModifier();
    // XP2 declaration 0x23d53f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRandomEventNoUnitDamage {
    Id event = -1;
    bool enabled = false;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const Player::EventIndex& = {}) const;
    bool Remove(Player&, const Player::EventIndex& = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRandomEventNoUnitDamage
public:
    // XP2 declaration 0x2438220
    virtual ~AdjustRandomEventNoUnitDamage();  // virtual slot 0
    // XP2 declaration 0x260a220
    AdjustRandomEventNoUnitDamage();
    // XP2 declaration 0x23d63d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d63e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustRandomEventModifiedDamageOpposingPlayer {
    Id event = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&, const Player::EventIndex& = {}) const;
    bool Remove(Player&, const Player::EventIndex& = {}) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer
public:
    // XP2 declaration 0x2438200
    virtual ~AdjustRandomEventModifiedDamageOpposingPlayer();  // virtual slot 0
    // XP2 declaration 0x2609cc0
    AdjustRandomEventModifiedDamageOpposingPlayer();
    // XP2 declaration 0x23d62b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d62c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCO2GenerationReduction {
    Id amount = 0, usage = -1;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCO2GenerationReduction
public:
    // XP2 declaration 0x2437530
    virtual ~AdjustCO2GenerationReduction();  // virtual slot 0
    // XP2 declaration 0x25e7f40
    AdjustCO2GenerationReduction();
    // XP2 declaration 0x23ce2f0
    static const char * GetTypeName();
    // XP2 declaration 0x23ce300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::player_effects

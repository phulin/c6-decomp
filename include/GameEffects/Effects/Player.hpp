#pragma once
#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"

#include "Simulation/Initialization/Types.hpp"

namespace GameCore::Player {

struct Districts;

struct Culture;

} // namespace GameCore::Player

namespace Simulation { struct RebaseMember; }
namespace GameCore::City { struct Instance; }
namespace GameEffects { class ArgumentProcessor; }
namespace GameCore::Rules::Players::Shared { struct Instance; }
namespace Simulation::Movement { struct PlacementPlayer; }
namespace GameCore::Game::Fallout { struct Manager; }

namespace Simulation::PlayerEffects {

using Initialization::Id;
using Initialization::Hash;

// Values returned by the argument processor. RandomEventType and TerrainType
// have passed their respective definition lookups. Amount is still signed Q8.
struct Arguments {
    Id random_event_type = -1, terrain_type = -1, amount_q8 = 0;
    bool ignore = false, no_damage = false;
    std::string resource_usage_type{};
};

[[nodiscard]] Id NameToResourceUsageType(Hash hash);
[[nodiscard]] Id AsInt(Id amount_q8);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431c30
struct AdjustFeaturePrereq {
    Simulation::PlayerEffects::Id civic = -1, feature = -1;
    bool Initialize(const GameEffects::ArgumentProcessor&, std::span<const std::string> features,
                    std::span<const std::string> civics);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove() const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2489a40
    static void Construct();
};

// Linux XP2 RVA 0x2434ba0
struct PlayerAdjustFeatureRequiredForSpecialtyDistricts {
    Simulation::PlayerEffects::Id feature = -1;
    bool Initialize(const GameEffects::ArgumentProcessor&, std::span<const std::string> features);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f5bd0
    static void Construct();
};

// Linux XP2 RVA 0x2434c00
struct PlayerAdjustSpecialtyDistrictCannotBeBuiltAdjacentToCity {
    bool Initialize(const GameEffects::ArgumentProcessor&);
    bool Apply(GameCore::Player::Districts&) const;
    bool Remove(GameCore::Player::Districts&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f6bd0
    static void Construct();
};

// Linux XP2 RVA 0x2432020
struct AdjustPlayerEmbarkUnitPass {
    Simulation::PlayerEffects::Id unit = -1;
    bool Initialize(const GameEffects::ArgumentProcessor&, const GameCore::Rules::Players::Shared::Instance&);
    bool Apply(Simulation::Movement::PlacementPlayer&) const;
    bool Remove(Simulation::Movement::PlacementPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2494180
    static void Construct();
};

// Linux XP2 RVA 0x2431860 0x2480e30
struct AdjustDistrictAirSlots : DistrictEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2434350
struct GrantAirSlots {
    Simulation::PlayerEffects::Id amount = 0;
    bool Initialize(const Simulation::PlayerEffects::Arguments&);
    bool Apply(Simulation::RebaseMember&) const;
    bool Remove(Simulation::RebaseMember&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e1f00
    static void Construct();
};

// Linux XP2 RVA 0x2438850
struct CityRecommissionReactor {
    bool Initialize() const;
    bool Apply(const GameCore::City::Instance&, GameCore::Game::Fallout::Manager&) const;
    bool Remove(const GameCore::City::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2618430
    static void Construct();
};

// Linux XP2 RVA 0x2437f40 0x26025d0
struct AdjustPlayerRandomEventsAvoided : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::RandomEventTypes m_Event;
};

// Linux XP2 RVA 0x24380c0
struct AdjustPlayerTerrainWorkImpassableModifier {
    bool ignore = false;
    Simulation::PlayerEffects::Id terrain = -1;
    bool Initialize(const Simulation::PlayerEffects::Arguments&);
    bool Apply(GameCore::Player::Instance&) const;
    bool Remove(GameCore::Player::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2606700
    static void Construct();
};

// Linux XP2 RVA 0x2438220
struct AdjustRandomEventNoUnitDamage {
    Simulation::PlayerEffects::Id event = -1;
    bool enabled = false;
    bool Initialize(const Simulation::PlayerEffects::Arguments&);
    bool Apply(GameCore::Player::Instance&, const GameCore::Player::Instance::EventIndex& = {}) const;
    bool Remove(GameCore::Player::Instance&, const GameCore::Player::Instance::EventIndex& = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x260a220
    static void Construct();
};

// Linux XP2 RVA 0x2438200
struct AdjustRandomEventModifiedDamageOpposingPlayer {
    Simulation::PlayerEffects::Id event = -1, amount = 0;
    bool Initialize(const Simulation::PlayerEffects::Arguments&);
    bool Apply(GameCore::Player::Instance&, const GameCore::Player::Instance::EventIndex& = {}) const;
    bool Remove(GameCore::Player::Instance&, const GameCore::Player::Instance::EventIndex& = {}) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2609cc0
    static void Construct();
};

// Linux XP2 RVA 0x2437530
struct AdjustCO2GenerationReduction {
    Simulation::PlayerEffects::Id amount = 0, usage = -1;
    bool Initialize(const Simulation::PlayerEffects::Arguments&);
    bool Apply(GameCore::Player::Instance&) const;
    bool Remove(GameCore::Player::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e7f40
    static void Construct();
};

} // namespace GameEffects::Effects

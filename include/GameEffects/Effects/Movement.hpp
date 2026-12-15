#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace Simulation {
struct UnitMaintenance;
namespace Initialization { struct GrantPlayer; struct Initializer; struct StartingGrants; }

}

namespace GameCore::Unit { struct Instance; }
namespace GameCore::AI { struct ValueManager; }
namespace GameCore::Definition { struct Feature; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace GameCore::Definition { struct Terrain; }
namespace GameCore::Map::Route { class Manager; }
namespace GameCore::Unit { struct Trade; }
namespace GameCore::Unit::Sight { struct Manager; }

namespace Simulation::Movement {

struct Unit;

}

namespace GameEffects::Effects {

// Supply the argument processor's resolved values, including signed raw Q8 amounts.
// Linux XP2 RVA 0x2431ac0 0x2487470
struct AdjustEmbarkedUnitMovement : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2433640
struct AdjustUnitSeaMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c7ad0
    static void Construct();
};

// Linux XP2 RVA 0x2432f10
struct AdjustUnitExertZoc {
    bool enabled = false;
    bool Initialize(bool exert = false);
    bool Apply(GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b7cf0
    static void Construct();
};

// Linux XP2 RVA 0x2433220
struct AdjustUnitIgnoreZoc {
    std::int32_t enabled = 0;
    bool Initialize(bool ignore = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bf8a0
    static void Construct();
};

// Linux XP2 RVA 0x2432b90
struct AdjustUnitAttackAndMove {
    bool enabled = false;
    bool Initialize(bool can_move = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b0680
    static void Construct();
};

// Linux XP2 RVA 0x2433330
struct AdjustUnitMoveAndAttack {
    bool enabled = false;
    bool Initialize(bool can_attack = false);
    bool Apply(GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c1e40
    static void Construct();
};

// Linux XP2 RVA 0x24337c0
struct AdjustUnitTradeRoutePlunderImmunity {
    std::int32_t domain = -1;
    bool Initialize(const std::string& domain_type = {});
    bool Apply(GameCore::Unit::Trade&) const;
    bool Remove(GameCore::Unit::Trade&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cab60
    static void Construct();
};

// Linux XP2 RVA 0x2436660
struct AdjustUnitValidTerrain {
    std::int32_t terrain = -1;
    bool valid = false;
    bool Initialize(std::int32_t terrain_type = -1, bool is_valid = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2596e50
    static void Construct();
};

// Linux XP2 RVA 0x2433200
struct AdjustUnitIgnoreTerrainCost {
    const GameCore::AI::ValueManager& definitions;
    bool ignore = false;
    std::int32_t index = 0;
    bool terrain = false, feature = false;

    static bool MatchesTerrain(std::string_view type, const GameCore::Definition::Terrain&);
    static bool MatchesFeature(std::string_view type, const GameCore::Definition::Feature&);
    bool Initialize(bool enabled = false, std::string_view type = {});
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;
private:
    bool change(Simulation::Movement::Unit&, bool removing) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bf330
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Movement {

void SetHiddenVisibility(Initialization::Initializer&, UnitMaintenance*, bool);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433140
struct AdjustUnitHiddenVisibility {
    bool hidden = false;
    bool Initialize(bool value = false);
    bool Apply(Simulation::Initialization::Initializer&, Simulation::UnitMaintenance*) const;
    bool Remove(Simulation::Initialization::Initializer&, Simulation::UnitMaintenance*) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bd2f0
    static void Construct();
};

// Linux XP2 RVA 0x2433660
struct AdjustUnitSeeHidden {
    bool see_hidden = false;
    bool Initialize(bool value = false);
    bool Apply(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c8030
    static void Construct();
};

// Linux XP2 RVA 0x2433680
struct AdjustUnitSeeThroughFeatures {
    std::int32_t enabled = 0;
    bool Initialize(bool can_see = false);
    bool Apply(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c8590
    static void Construct();
};

// Linux XP2 RVA 0x24336a0
struct AdjustUnitSeeThroughTerrain {
    std::int32_t enabled = 0;
    bool Initialize(bool can_see = false);
    bool Apply(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c8af0
    static void Construct();
};

// Linux XP2 RVA 0x24336c0
struct AdjustUnitSight {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Sight::Manager&, GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c9050
    static void Construct();
};

// The optional source represents the modifier object's plot interface.
// Linux XP2 RVA 0x24372c0
struct AddMountainPortal {
    const GameCore::Map::Improvement::Yields& tiles;
    GameCore::Map::Route::Manager& routes;
    void AddAt(Simulation::PlotCoord source, const GameCore::Map::IInstance::Plot&) const;
    void RemoveAt(Simulation::PlotCoord source, const GameCore::Map::IInstance::Plot&) const;
    bool Apply(std::optional<Simulation::PlotCoord> source) const;
    bool Remove(std::optional<Simulation::PlotCoord> source) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e1e40
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::Movement {

struct UnitYield {
    Initialization::StartingGrants& grants;
    const GameCore::Map::Improvement::Yields& tiles;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434970
struct GrantUnitFeatureYield {
    std::int32_t feature = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t feature_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::UnitYield, const GameCore::Unit::Instance&) const;
    bool Remove(const GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f0510
    static void Construct();
};

// Linux XP2 RVA 0x24349d0
struct GrantUnitTerrainYield {
    std::int32_t terrain = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t terrain_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::UnitYield, const GameCore::Unit::Instance&) const;
    bool Remove(const GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f1530
    static void Construct();
};

// Linux XP2 RVA 0x24349b0
struct GrantUnitNaturalWonderYield {
    std::int32_t yield = -1, amount = 0;
    bool Initialize(std::int32_t yield_type = -1, std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::UnitYield, const GameCore::Unit::Instance&) const;
    bool Remove(const GameCore::Unit::Instance&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f0fd0
    static void Construct();
};

} // namespace GameEffects::Effects

#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"

#include <optional>
#include <string>
#include <string_view>

namespace c6 {
struct UnitMaintenance;
namespace initialization { struct GrantPlayer; struct Initializer; struct StartingGrants; struct StartingUnit; }
namespace plot_yield { struct Definitions; struct Feature; struct Rules; struct Terrain; }
namespace routes { class Manager; }
namespace trade { struct Unit; }
namespace unit_sight { struct Manager; }
}

namespace c6::movement {

struct Unit;
using initialization::StartingUnit;

// Supply the argument processor's resolved values, including signed raw Q8 amounts.
// Linux XP2 RVA 0x2431ac0
struct AdjustEmbarkedUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2487470
    static void Construct();
};

// Linux XP2 RVA 0x2433640
struct AdjustUnitSeaMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;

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
    bool Apply(trade::Unit&) const;
    bool Remove(trade::Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2596e50
    static void Construct();
};

// Linux XP2 RVA 0x2433200
struct AdjustUnitIgnoreTerrainCost {
    const plot_yield::Definitions& definitions;
    bool ignore = false;
    std::int32_t index = 0;
    bool terrain = false, feature = false;

    static bool MatchesTerrain(std::string_view type, const plot_yield::Terrain&);
    static bool MatchesFeature(std::string_view type, const plot_yield::Feature&);
    bool Initialize(bool enabled = false, std::string_view type = {});
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;
private:
    bool change(Unit&, bool removing) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bf330
    static void Construct();
};

void SetHiddenVisibility(initialization::Initializer&, UnitMaintenance*, bool);

// Linux XP2 RVA 0x2433140
struct AdjustUnitHiddenVisibility {
    bool hidden = false;
    bool Initialize(bool value = false);
    bool Apply(initialization::Initializer&, UnitMaintenance*) const;
    bool Remove(initialization::Initializer&, UnitMaintenance*) const;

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
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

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
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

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
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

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
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c9050
    static void Construct();
};

// The optional source represents the modifier object's plot interface.
// Linux XP2 RVA 0x24372c0
struct AddMountainPortal {
    const plot_yield::Rules& tiles;
    routes::Manager& routes;
    void AddAt(PlotCoord source, const Map::Plot&) const;
    void RemoveAt(PlotCoord source, const Map::Plot&) const;
    bool Apply(std::optional<PlotCoord> source) const;
    bool Remove(std::optional<PlotCoord> source) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e1e40
    static void Construct();
};

struct UnitYield {
    initialization::StartingGrants& grants;
    const plot_yield::Rules& tiles;
};

// Linux XP2 RVA 0x2434970
struct GrantUnitFeatureYield {
    std::int32_t feature = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t feature_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;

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
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;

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
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;
    bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f0fd0
    static void Construct();
};

} // namespace c6::movement

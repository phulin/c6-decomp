#pragma once

#include "c6/geometry.hpp"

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
struct AdjustEmbarkedUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustEmbarkedUnitMovement
public:
    // XP2 declaration 0x2431ac0
    virtual ~AdjustEmbarkedUnitMovement();  // virtual slot 0
    // XP2 declaration 0x2487470
    AdjustEmbarkedUnitMovement();
    // XP2 declaration 0x234b4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234b4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitSeaMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeaMovement
public:
    // XP2 declaration 0x2433640
    virtual ~AdjustUnitSeaMovement();  // virtual slot 0
    // XP2 declaration 0x24c7ad0
    AdjustUnitSeaMovement();
    // XP2 declaration 0x235b100
    static const char * GetTypeName();
    // XP2 declaration 0x235b110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitExertZoc {
    bool enabled = false;
    bool Initialize(bool exert = false);
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExertZoc
public:
    // XP2 declaration 0x2432f10
    virtual ~AdjustUnitExertZoc();  // virtual slot 0
    // XP2 declaration 0x24b7cf0
    AdjustUnitExertZoc();
    // XP2 declaration 0x23573d0
    static const char * GetTypeName();
    // XP2 declaration 0x23573e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitIgnoreZoc {
    std::int32_t enabled = 0;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreZoc
public:
    // XP2 declaration 0x2433220
    virtual ~AdjustUnitIgnoreZoc();  // virtual slot 0
    // XP2 declaration 0x24bf8a0
    AdjustUnitIgnoreZoc();
    // XP2 declaration 0x2359240
    static const char * GetTypeName();
    // XP2 declaration 0x2359250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAttackAndMove {
    bool enabled = false;
    bool Initialize(bool can_move = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackAndMove
public:
    // XP2 declaration 0x2432b90
    virtual ~AdjustUnitAttackAndMove();  // virtual slot 0
    // XP2 declaration 0x24b0680
    AdjustUnitAttackAndMove();
    // XP2 declaration 0x2355330
    static const char * GetTypeName();
    // XP2 declaration 0x2355340
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitMoveAndAttack {
    bool enabled = false;
    bool Initialize(bool can_attack = false);
    bool Apply(StartingUnit&) const;
    bool Remove(StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMoveAndAttack
public:
    // XP2 declaration 0x2433330
    virtual ~AdjustUnitMoveAndAttack();  // virtual slot 0
    // XP2 declaration 0x24c1e40
    AdjustUnitMoveAndAttack();
    // XP2 declaration 0x23598d0
    static const char * GetTypeName();
    // XP2 declaration 0x23598e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitTradeRoutePlunderImmunity {
    std::int32_t domain = -1;
    bool Initialize(const std::string& domain_type = {});
    bool Apply(trade::Unit&) const;
    bool Remove(trade::Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitTradeRoutePlunderImmunity
public:
    // XP2 declaration 0x24337c0
    virtual ~AdjustUnitTradeRoutePlunderImmunity();  // virtual slot 0
    // XP2 declaration 0x24cab60
    AdjustUnitTradeRoutePlunderImmunity();
    // XP2 declaration 0x235bd10
    static const char * GetTypeName();
    // XP2 declaration 0x235bd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitValidTerrain {
    std::int32_t terrain = -1;
    bool valid = false;
    bool Initialize(std::int32_t terrain_type = -1, bool is_valid = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitValidTerrain
public:
    // XP2 declaration 0x2436660
    virtual ~AdjustUnitValidTerrain();  // virtual slot 0
    // XP2 declaration 0x2596e50
    AdjustUnitValidTerrain();
    // XP2 declaration 0x23a9cd0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9ce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreTerrainCost
public:
    // XP2 declaration 0x2433200
    virtual ~AdjustUnitIgnoreTerrainCost();  // virtual slot 0
    // XP2 declaration 0x24bf330
    AdjustUnitIgnoreTerrainCost();
    // XP2 declaration 0x2358c00
    static const char * GetTypeName();
    // XP2 declaration 0x2358c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

void SetHiddenVisibility(initialization::Initializer&, UnitMaintenance*, bool);

struct AdjustUnitHiddenVisibility {
    bool hidden = false;
    bool Initialize(bool value = false);
    bool Apply(initialization::Initializer&, UnitMaintenance*) const;
    bool Remove(initialization::Initializer&, UnitMaintenance*) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHiddenVisibility
public:
    // XP2 declaration 0x2433140
    virtual ~AdjustUnitHiddenVisibility();  // virtual slot 0
    // XP2 declaration 0x24bd2f0
    AdjustUnitHiddenVisibility();
    // XP2 declaration 0x2358680
    static const char * GetTypeName();
    // XP2 declaration 0x2358690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitSeeHidden {
    bool see_hidden = false;
    bool Initialize(bool value = false);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeHidden
public:
    // XP2 declaration 0x2433660
    virtual ~AdjustUnitSeeHidden();  // virtual slot 0
    // XP2 declaration 0x24c8030
    AdjustUnitSeeHidden();
    // XP2 declaration 0x235b220
    static const char * GetTypeName();
    // XP2 declaration 0x235b230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitSeeThroughFeatures {
    std::int32_t enabled = 0;
    bool Initialize(bool can_see = false);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughFeatures
public:
    // XP2 declaration 0x2433680
    virtual ~AdjustUnitSeeThroughFeatures();  // virtual slot 0
    // XP2 declaration 0x24c8590
    AdjustUnitSeeThroughFeatures();
    // XP2 declaration 0x235b2e0
    static const char * GetTypeName();
    // XP2 declaration 0x235b2f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitSeeThroughTerrain {
    std::int32_t enabled = 0;
    bool Initialize(bool can_see = false);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSeeThroughTerrain
public:
    // XP2 declaration 0x24336a0
    virtual ~AdjustUnitSeeThroughTerrain();  // virtual slot 0
    // XP2 declaration 0x24c8af0
    AdjustUnitSeeThroughTerrain();
    // XP2 declaration 0x235b3b0
    static const char * GetTypeName();
    // XP2 declaration 0x235b3c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitSight {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(unit_sight::Manager&, StartingUnit&) const;
    bool Remove(unit_sight::Manager&, StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitSight
public:
    // XP2 declaration 0x24336c0
    virtual ~AdjustUnitSight();  // virtual slot 0
    // XP2 declaration 0x24c9050
    AdjustUnitSight();
    // XP2 declaration 0x235b480
    static const char * GetTypeName();
    // XP2 declaration 0x235b490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// The optional source represents the modifier object's plot interface.
struct AddMountainPortal {
    const plot_yield::Rules& tiles;
    routes::Manager& routes;
    void AddAt(PlotCoord source, const Map::Plot&) const;
    void RemoveAt(PlotCoord source, const Map::Plot&) const;
    bool Apply(std::optional<PlotCoord> source) const;
    bool Remove(std::optional<PlotCoord> source) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AddMountainPortal
public:
    // XP2 declaration 0x24372c0
    virtual ~AddMountainPortal();  // virtual slot 0
    // XP2 declaration 0x25e1e40
    AddMountainPortal();
    // XP2 declaration 0x23cc990
    static const char * GetTypeName();
    // XP2 declaration 0x23cc9a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct UnitYield {
    initialization::StartingGrants& grants;
    const plot_yield::Rules& tiles;
};

struct GrantUnitFeatureYield {
    std::int32_t feature = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t feature_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitFeatureYield
public:
    // XP2 declaration 0x2434970
    virtual ~GrantUnitFeatureYield();  // virtual slot 0
    // XP2 declaration 0x24f0510
    GrantUnitFeatureYield();
    // XP2 declaration 0x236dd80
    static const char * GetTypeName();
    // XP2 declaration 0x236dd90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantUnitTerrainYield {
    std::int32_t terrain = -1, yield = -1, amount = 0;
    bool Initialize(std::int32_t terrain_type = -1, std::int32_t yield_type = -1,
                    std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitTerrainYield
public:
    // XP2 declaration 0x24349d0
    virtual ~GrantUnitTerrainYield();  // virtual slot 0
    // XP2 declaration 0x24f1530
    GrantUnitTerrainYield();
    // XP2 declaration 0x236e590
    static const char * GetTypeName();
    // XP2 declaration 0x236e5a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantUnitNaturalWonderYield {
    std::int32_t yield = -1, amount = 0;
    bool Initialize(std::int32_t yield_type = -1, std::int32_t amount_q8 = 0);
    bool Apply(UnitYield, const StartingUnit&) const;
    bool Remove(const StartingUnit&) const;
    bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitNaturalWonderYield
public:
    // XP2 declaration 0x24349b0
    virtual ~GrantUnitNaturalWonderYield();  // virtual slot 0
    // XP2 declaration 0x24f0fd0
    GrantUnitNaturalWonderYield();
    // XP2 declaration 0x236e390
    static const char * GetTypeName();
    // XP2 declaration 0x236e3a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::movement

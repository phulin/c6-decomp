#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <string_view>

namespace Simulation {
struct TurnUnit;
namespace RangedOperations { struct Actor; }
namespace CoastalRaid { struct Modifiers; }
namespace UnitPillage { struct Modifiers; }
namespace Movement { struct Unit; }
namespace Combat { struct MeleeUnit; }
}

namespace GameCore::Unit {

// Borrow all parts of a single unit's combat modifiers for the full reset.
// The actor's maintenance record supplies the turn, health and movement views.
struct CombatModifiers {
    Simulation::RangedOperations::Actor& actor;
    Simulation::CoastalRaid::Modifiers& raid;
    Simulation::UnitPillage::Modifiers& pillage;
    void Reset();

public:
    // XP2 declaration 0x2c2c780
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::Unit

namespace Simulation::Combat {

void SetAdvancedPillaging(UnitPillage::Modifiers&, bool);
void SetCaptureCombatUnits(CoastalRaid::Modifiers&, bool);
void SetBypassWalls(RangedOperations::Actor&, bool);
void SetEnableWallAttack(RangedOperations::Actor&, bool);
void SetCannotAttack(RangedOperations::Actor&, bool);
void SetIgnoreRangedVsDistrictPenalty(RangedOperations::Actor&, bool);
void SetForceRetreat(RangedOperations::Actor&, bool);
[[nodiscard]] bool CanForceRetreat(const RangedOperations::Actor&);
void ChangeAntiAirStrengthModifier(RangedOperations::Actor&, std::int32_t delta);
[[nodiscard]] std::int32_t GetAntiAirStrengthModifier(const RangedOperations::Actor&);
[[nodiscard]] std::int32_t GetRangedStrengthModifier(const TurnUnit&);
void ChangeWMDFalloutResistance(TurnUnit&, std::int32_t delta);
void ChangeWaterDamageResistance(TurnUnit&, std::int32_t delta);

} // namespace Simulation::Combat

// Effect arguments are resolved by the caller. Numeric values are signed Q8.

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433350
struct AdjustUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c23a0
    static void Construct();
};

// Linux XP2 RVA 0x2432cc0
struct AdjustUnitClearTerrainStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b3180
    static void Construct();
};

// Linux XP2 RVA 0x2433040
struct AdjustUnitFriendlyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ba7f0
    static void Construct();
};

// Linux XP2 RVA 0x2438570
struct AdjustUnitEnemyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2612880
    static void Construct();
};

// Linux XP2 RVA 0x2432e60
struct AdjustUnitEnterForeignLands {
    bool enabled = false;
    bool Initialize(bool enter = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b6770
    static void Construct();
};

// Linux XP2 RVA 0x2432ea0
struct AdjustUnitEscortMobility {
    bool enabled = false;
    bool Initialize(bool escort_mobility = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b7230
    static void Construct();
};

// Linux XP2 RVA 0x2433180
struct AdjustUnitIgnoreCliffWalls {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bddb0
    static void Construct();
};

// Linux XP2 RVA 0x24331c0
struct AdjustUnitIgnoreRivers {
    std::int32_t enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24be870
    static void Construct();
};

// Linux XP2 RVA 0x24331e0
struct AdjustUnitIgnoreShores {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bedd0
    static void Construct();
};

// Linux XP2 RVA 0x2433450
struct AdjustUnitNumAttacks {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c3e80
    static void Construct();
};

// Linux XP2 RVA 0x2432bf0
struct AdjustUnitBarbarianCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b16a0
    static void Construct();
};

// Linux XP2 RVA 0x2433020
struct AdjustUnitFriendlyTerritoryCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ba290
    static void Construct();
};

// Linux XP2 RVA 0x2433160
struct AdjustUnitHolyCitiesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bd850
    static void Construct();
};

// Linux XP2 RVA 0x2433310
struct AdjustUnitMilitaryPoliciesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c18e0
    static void Construct();
};

// Linux XP2 RVA 0x24333c0
struct AdjustUnitNeighborCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c2e60
    static void Construct();
};

// Linux XP2 RVA 0x2433490
struct AdjustUnitPerLuxuryAttackModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c4940
    static void Construct();
};

// Linux XP2 RVA 0x24334b0
struct AdjustUnitPlunderYields {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c4ea0
    static void Construct();
};

// Linux XP2 RVA 0x2433730
struct AdjustUnitStrengthReductionForDamageModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c9b10
    static void Construct();
};

// Linux XP2 RVA 0x2433820
struct AdjustUnitWaterProtection {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t water_damage_q8 = 0);
    bool Apply(Simulation::TurnUnit&) const;
    bool Remove(Simulation::TurnUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cbb80
    static void Construct();
};

// Linux XP2 RVA 0x2437360
struct AdjustAdjacentLevyCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e3920
    static void Construct();
};

// Linux XP2 RVA 0x2437be0
struct AdjustNumberAlliesCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f9970
    static void Construct();
};

// Linux XP2 RVA 0x2438460
struct AdjustUnitAgainstDistrictCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26102e0
    static void Construct();
};

// Linux XP2 RVA 0x2438480
struct AdjustUnitAntiAirStrength {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2610840
    static void Construct();
};

// Linux XP2 RVA 0x2438630
struct AdjustUnitPerUnusedMovementCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26148c0
    static void Construct();
};

// Linux XP2 RVA 0x2432b70
struct AdjustUnitAdvancedPillaging {
    bool enabled = false;
    bool Initialize(bool use_advanced_pillaging = false);
    bool Apply(Simulation::UnitPillage::Modifiers&) const;
    bool Remove(Simulation::UnitPillage::Modifiers&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b0120
    static void Construct();
};

// Linux XP2 RVA 0x2432c80
struct AdjustUnitBypassWalls {
    bool enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b26c0
    static void Construct();
};

// Linux XP2 RVA 0x2432ca0
struct AdjustUnitCannotAttack {
    bool enabled = false;
    bool Initialize(bool disable = false);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b2c20
    static void Construct();
};

// Linux XP2 RVA 0x2432e00
struct AdjustUnitEnableWallAttack {
    std::int32_t enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b5760
    static void Construct();
};

// Linux XP2 RVA 0x2432fb0
struct AdjustUnitForceRetreat {
    bool enabled = false;
    bool Initialize(bool force_retreat = false);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b97d0
    static void Construct();
};

// Linux XP2 RVA 0x2433430
struct AdjustUnitNoReductionForDamage {
    bool enabled = true;
    bool Initialize(bool no_reduction = true);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c3920
    static void Construct();
};

// Linux XP2 RVA 0x24385b0
struct AdjustUnitIgnoreRangedVsDistrictPenalty {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2613340
    static void Construct();
};

// Linux XP2 RVA 0x2433800
struct AdjustUnitWMDProtection {
    std::int32_t blast = 0, fallout = 0;
    bool Initialize(std::int32_t blast_q8 = 0, std::int32_t fallout_q8 = 0);
    bool Apply(Simulation::TurnUnit&) const;
    bool Remove(Simulation::TurnUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24cb620
    static void Construct();
};

// Linux XP2 RVA 0x2436500
struct AdjustUnitDiploVizCombatModifier {
    std::int32_t amount = 0;
    bool delta = false;
    bool Initialize(std::int32_t amount_q8 = 0, bool delta_with_opponent = false);
    bool Apply(Simulation::Combat::MeleeUnit&) const;
    bool Remove(Simulation::Combat::MeleeUnit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2594320
    static void Construct();
};

// Linux XP2 RVA 0x2432d00
struct AdjustUnitCombatStrength {
    enum class Type : std::int32_t { none, melee, ranged, bombard, anti_air };
    std::int32_t amount = 0;
    Type type = Type::none;
    bool Initialize(std::int32_t amount_q8 = 0, std::string_view kind = {});
    bool Apply(Simulation::RangedOperations::Actor&) const;
    bool Remove(Simulation::RangedOperations::Actor&) const;

private:
    void change(Simulation::RangedOperations::Actor&, std::int32_t delta) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b3c40
    static void Construct();
};

} // namespace GameEffects::Effects

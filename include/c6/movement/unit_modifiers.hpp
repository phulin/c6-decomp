#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

#include <cstdint>
#include <string_view>

namespace c6 {
struct TurnUnit;
namespace ranged_operations { struct Actor; }
namespace coastal_raid { struct Modifiers; }
namespace unit_pillage { struct Modifiers; }
namespace movement { struct Unit; }
namespace combat { struct MeleeUnit; }
}

namespace c6::combat {

// Borrow all parts of a single unit's combat modifiers for the full reset.
// The actor's maintenance record supplies the turn, health and movement views.
struct CombatModifiers {
    ranged_operations::Actor& actor;
    coastal_raid::Modifiers& raid;
    unit_pillage::Modifiers& pillage;
    void Reset();

public:
    // XP2 declaration 0x2c2c780
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

void SetAdvancedPillaging(unit_pillage::Modifiers&, bool);
void SetCaptureCombatUnits(coastal_raid::Modifiers&, bool);
void SetBypassWalls(ranged_operations::Actor&, bool);
void SetEnableWallAttack(ranged_operations::Actor&, bool);
void SetCannotAttack(ranged_operations::Actor&, bool);
void SetIgnoreRangedVsDistrictPenalty(ranged_operations::Actor&, bool);
void SetForceRetreat(ranged_operations::Actor&, bool);
[[nodiscard]] bool CanForceRetreat(const ranged_operations::Actor&);
void ChangeAntiAirStrengthModifier(ranged_operations::Actor&, std::int32_t delta);
[[nodiscard]] std::int32_t GetAntiAirStrengthModifier(const ranged_operations::Actor&);
[[nodiscard]] std::int32_t GetRangedStrengthModifier(const TurnUnit&);
void ChangeWMDFalloutResistance(TurnUnit&, std::int32_t delta);
void ChangeWaterDamageResistance(TurnUnit&, std::int32_t delta);

} // namespace c6::combat

// Effect arguments are resolved by the caller. Numeric values are signed Q8.

namespace c6::movement {

// Linux XP2 RVA 0x2433350
struct AdjustUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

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
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24bedd0
    static void Construct();
};

} // namespace c6::movement

namespace c6::combat {

// Linux XP2 RVA 0x2433450
struct AdjustUnitNumAttacks {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(unit_pillage::Modifiers&) const;
    bool Remove(unit_pillage::Modifiers&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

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
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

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
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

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
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

private:
    void change(ranged_operations::Actor&, std::int32_t delta) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b3c40
    static void Construct();
};

} // namespace c6::combat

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

struct AdjustUnitMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2359990
    static const char * GetTypeName();
    // XP2 declaration 0x23599a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433350
    void Destruct();
    // XP2 declaration 0x24c23a0
    static void Construct();
};

struct AdjustUnitClearTerrainStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2355be0
    static const char * GetTypeName();
    // XP2 declaration 0x2355bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432cc0
    void Destruct();
    // XP2 declaration 0x24b3180
    static void Construct();
};

struct AdjustUnitFriendlyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2357ad0
    static const char * GetTypeName();
    // XP2 declaration 0x2357ae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433040
    void Destruct();
    // XP2 declaration 0x24ba7f0
    static void Construct();
};

struct AdjustUnitEnemyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x23d7d70
    static const char * GetTypeName();
    // XP2 declaration 0x23d7d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438570
    void Destruct();
    // XP2 declaration 0x2612880
    static void Construct();
};

struct AdjustUnitEnterForeignLands {
    bool enabled = false;
    bool Initialize(bool enter = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2357040
    static const char * GetTypeName();
    // XP2 declaration 0x2357050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e60
    void Destruct();
    // XP2 declaration 0x24b6770
    static void Construct();
};

struct AdjustUnitEscortMobility {
    bool enabled = false;
    bool Initialize(bool escort_mobility = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2357220
    static const char * GetTypeName();
    // XP2 declaration 0x2357230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ea0
    void Destruct();
    // XP2 declaration 0x24b7230
    static void Construct();
};

struct AdjustUnitIgnoreCliffWalls {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2358850
    static const char * GetTypeName();
    // XP2 declaration 0x2358860
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433180
    void Destruct();
    // XP2 declaration 0x24bddb0
    static void Construct();
};

struct AdjustUnitIgnoreRivers {
    std::int32_t enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2358a40
    static const char * GetTypeName();
    // XP2 declaration 0x2358a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24331c0
    void Destruct();
    // XP2 declaration 0x24be870
    static void Construct();
};

struct AdjustUnitIgnoreShores {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

public:
    // XP2 declaration 0x2358b30
    static const char * GetTypeName();
    // XP2 declaration 0x2358b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24331e0
    void Destruct();
    // XP2 declaration 0x24bedd0
    static void Construct();
};

} // namespace c6::movement

namespace c6::combat {

struct AdjustUnitNumAttacks {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;

public:
    // XP2 declaration 0x2359de0
    static const char * GetTypeName();
    // XP2 declaration 0x2359df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433450
    void Destruct();
    // XP2 declaration 0x24c3e80
    static void Construct();
};

struct AdjustUnitBarbarianCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23555b0
    static const char * GetTypeName();
    // XP2 declaration 0x23555c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432bf0
    void Destruct();
    // XP2 declaration 0x24b16a0
    static void Construct();
};

struct AdjustUnitFriendlyTerritoryCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23579f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433020
    void Destruct();
    // XP2 declaration 0x24ba290
    static void Construct();
};

struct AdjustUnitHolyCitiesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x2358770
    static const char * GetTypeName();
    // XP2 declaration 0x2358780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433160
    void Destruct();
    // XP2 declaration 0x24bd850
    static void Construct();
};

struct AdjustUnitMilitaryPoliciesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23597f0
    static const char * GetTypeName();
    // XP2 declaration 0x2359800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433310
    void Destruct();
    // XP2 declaration 0x24c18e0
    static void Construct();
};

struct AdjustUnitNeighborCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x2359b50
    static const char * GetTypeName();
    // XP2 declaration 0x2359b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24333c0
    void Destruct();
    // XP2 declaration 0x24c2e60
    static void Construct();
};

struct AdjustUnitPerLuxuryAttackModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x2359f70
    static const char * GetTypeName();
    // XP2 declaration 0x2359f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433490
    void Destruct();
    // XP2 declaration 0x24c4940
    static void Construct();
};

struct AdjustUnitPlunderYields {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x235a050
    static const char * GetTypeName();
    // XP2 declaration 0x235a060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24334b0
    void Destruct();
    // XP2 declaration 0x24c4ea0
    static void Construct();
};

struct AdjustUnitStrengthReductionForDamageModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x235b770
    static const char * GetTypeName();
    // XP2 declaration 0x235b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433730
    void Destruct();
    // XP2 declaration 0x24c9b10
    static void Construct();
};

struct AdjustUnitWaterProtection {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t water_damage_q8 = 0);
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

public:
    // XP2 declaration 0x235c130
    static const char * GetTypeName();
    // XP2 declaration 0x235c140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433820
    void Destruct();
    // XP2 declaration 0x24cbb80
    static void Construct();
};

struct AdjustAdjacentLevyCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23cd050
    static const char * GetTypeName();
    // XP2 declaration 0x23cd060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437360
    void Destruct();
    // XP2 declaration 0x25e3920
    static void Construct();
};

struct AdjustNumberAlliesCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23d2360
    static const char * GetTypeName();
    // XP2 declaration 0x23d2370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2437be0
    void Destruct();
    // XP2 declaration 0x25f9970
    static void Construct();
};

struct AdjustUnitAgainstDistrictCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23d76d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d76e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438460
    void Destruct();
    // XP2 declaration 0x26102e0
    static void Construct();
};

struct AdjustUnitAntiAirStrength {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

public:
    // XP2 declaration 0x23d77b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d77c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438480
    void Destruct();
    // XP2 declaration 0x2610840
    static void Construct();
};

struct AdjustUnitPerUnusedMovementCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23d8300
    static const char * GetTypeName();
    // XP2 declaration 0x23d8310
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438630
    void Destruct();
    // XP2 declaration 0x26148c0
    static void Construct();
};

struct AdjustUnitAdvancedPillaging {
    bool enabled = false;
    bool Initialize(bool use_advanced_pillaging = false);
    bool Apply(unit_pillage::Modifiers&) const;
    bool Remove(unit_pillage::Modifiers&) const;

public:
    // XP2 declaration 0x2355260
    static const char * GetTypeName();
    // XP2 declaration 0x2355270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432b70
    void Destruct();
    // XP2 declaration 0x24b0120
    static void Construct();
};

struct AdjustUnitBypassWalls {
    bool enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

public:
    // XP2 declaration 0x2355a40
    static const char * GetTypeName();
    // XP2 declaration 0x2355a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432c80
    void Destruct();
    // XP2 declaration 0x24b26c0
    static void Construct();
};

struct AdjustUnitCannotAttack {
    bool enabled = false;
    bool Initialize(bool disable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

public:
    // XP2 declaration 0x2355b10
    static const char * GetTypeName();
    // XP2 declaration 0x2355b20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432ca0
    void Destruct();
    // XP2 declaration 0x24b2c20
    static void Construct();
};

struct AdjustUnitEnableWallAttack {
    std::int32_t enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

public:
    // XP2 declaration 0x2356e00
    static const char * GetTypeName();
    // XP2 declaration 0x2356e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432e00
    void Destruct();
    // XP2 declaration 0x24b5760
    static void Construct();
};

struct AdjustUnitForceRetreat {
    bool enabled = false;
    bool Initialize(bool force_retreat = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

public:
    // XP2 declaration 0x2357840
    static const char * GetTypeName();
    // XP2 declaration 0x2357850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432fb0
    void Destruct();
    // XP2 declaration 0x24b97d0
    static void Construct();
};

struct AdjustUnitNoReductionForDamage {
    bool enabled = true;
    bool Initialize(bool no_reduction = true);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x2359d00
    static const char * GetTypeName();
    // XP2 declaration 0x2359d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433430
    void Destruct();
    // XP2 declaration 0x24c3920
    static void Construct();
};

struct AdjustUnitIgnoreRangedVsDistrictPenalty {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

public:
    // XP2 declaration 0x23d7f40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24385b0
    void Destruct();
    // XP2 declaration 0x2613340
    static void Construct();
};

struct AdjustUnitWMDProtection {
    std::int32_t blast = 0, fallout = 0;
    bool Initialize(std::int32_t blast_q8 = 0, std::int32_t fallout_q8 = 0);
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

public:
    // XP2 declaration 0x235bf30
    static const char * GetTypeName();
    // XP2 declaration 0x235bf40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2433800
    void Destruct();
    // XP2 declaration 0x24cb620
    static void Construct();
};

struct AdjustUnitDiploVizCombatModifier {
    std::int32_t amount = 0;
    bool delta = false;
    bool Initialize(std::int32_t amount_q8 = 0, bool delta_with_opponent = false);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

public:
    // XP2 declaration 0x23a9200
    static const char * GetTypeName();
    // XP2 declaration 0x23a9210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436500
    void Destruct();
    // XP2 declaration 0x2594320
    static void Construct();
};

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
    // XP2 declaration 0x2355e40
    static const char * GetTypeName();
    // XP2 declaration 0x2355e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432d00
    void Destruct();
    // XP2 declaration 0x24b3c40
    static void Construct();
};

} // namespace c6::combat

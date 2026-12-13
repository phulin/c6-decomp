#pragma once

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMovement
public:
    // XP2 declaration 0x2433350
    virtual ~AdjustUnitMovement();  // virtual slot 0
    // XP2 declaration 0x24c23a0
    AdjustUnitMovement();
    // XP2 declaration 0x2359990
    static const char * GetTypeName();
    // XP2 declaration 0x23599a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitClearTerrainStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitClearTerrainStartMovement
public:
    // XP2 declaration 0x2432cc0
    virtual ~AdjustUnitClearTerrainStartMovement();  // virtual slot 0
    // XP2 declaration 0x24b3180
    AdjustUnitClearTerrainStartMovement();
    // XP2 declaration 0x2355be0
    static const char * GetTypeName();
    // XP2 declaration 0x2355bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitFriendlyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement
public:
    // XP2 declaration 0x2433040
    virtual ~AdjustUnitFriendlyTerritoryStartMovement();  // virtual slot 0
    // XP2 declaration 0x24ba7f0
    AdjustUnitFriendlyTerritoryStartMovement();
    // XP2 declaration 0x2357ad0
    static const char * GetTypeName();
    // XP2 declaration 0x2357ae0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEnemyTerritoryStartMovement {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement
public:
    // XP2 declaration 0x2438570
    virtual ~AdjustUnitEnemyTerritoryStartMovement();  // virtual slot 0
    // XP2 declaration 0x2612880
    AdjustUnitEnemyTerritoryStartMovement();
    // XP2 declaration 0x23d7d70
    static const char * GetTypeName();
    // XP2 declaration 0x23d7d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEnterForeignLands {
    bool enabled = false;
    bool Initialize(bool enter = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnterForeignLands
public:
    // XP2 declaration 0x2432e60
    virtual ~AdjustUnitEnterForeignLands();  // virtual slot 0
    // XP2 declaration 0x24b6770
    AdjustUnitEnterForeignLands();
    // XP2 declaration 0x2357040
    static const char * GetTypeName();
    // XP2 declaration 0x2357050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEscortMobility {
    bool enabled = false;
    bool Initialize(bool escort_mobility = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEscortMobility
public:
    // XP2 declaration 0x2432ea0
    virtual ~AdjustUnitEscortMobility();  // virtual slot 0
    // XP2 declaration 0x24b7230
    AdjustUnitEscortMobility();
    // XP2 declaration 0x2357220
    static const char * GetTypeName();
    // XP2 declaration 0x2357230
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitIgnoreCliffWalls {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreCliffWalls
public:
    // XP2 declaration 0x2433180
    virtual ~AdjustUnitIgnoreCliffWalls();  // virtual slot 0
    // XP2 declaration 0x24bddb0
    AdjustUnitIgnoreCliffWalls();
    // XP2 declaration 0x2358850
    static const char * GetTypeName();
    // XP2 declaration 0x2358860
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitIgnoreRivers {
    std::int32_t enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRivers
public:
    // XP2 declaration 0x24331c0
    virtual ~AdjustUnitIgnoreRivers();  // virtual slot 0
    // XP2 declaration 0x24be870
    AdjustUnitIgnoreRivers();
    // XP2 declaration 0x2358a40
    static const char * GetTypeName();
    // XP2 declaration 0x2358a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitIgnoreShores {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreShores
public:
    // XP2 declaration 0x24331e0
    virtual ~AdjustUnitIgnoreShores();  // virtual slot 0
    // XP2 declaration 0x24bedd0
    AdjustUnitIgnoreShores();
    // XP2 declaration 0x2358b30
    static const char * GetTypeName();
    // XP2 declaration 0x2358b40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::movement

namespace c6::combat {

struct AdjustUnitNumAttacks {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNumAttacks
public:
    // XP2 declaration 0x2433450
    virtual ~AdjustUnitNumAttacks();  // virtual slot 0
    // XP2 declaration 0x24c3e80
    AdjustUnitNumAttacks();
    // XP2 declaration 0x2359de0
    static const char * GetTypeName();
    // XP2 declaration 0x2359df0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitBarbarianCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBarbarianCombat
public:
    // XP2 declaration 0x2432bf0
    virtual ~AdjustUnitBarbarianCombat();  // virtual slot 0
    // XP2 declaration 0x24b16a0
    AdjustUnitBarbarianCombat();
    // XP2 declaration 0x23555b0
    static const char * GetTypeName();
    // XP2 declaration 0x23555c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitFriendlyTerritoryCombat {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat
public:
    // XP2 declaration 0x2433020
    virtual ~AdjustUnitFriendlyTerritoryCombat();  // virtual slot 0
    // XP2 declaration 0x24ba290
    AdjustUnitFriendlyTerritoryCombat();
    // XP2 declaration 0x23579f0
    static const char * GetTypeName();
    // XP2 declaration 0x2357a00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitHolyCitiesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier
public:
    // XP2 declaration 0x2433160
    virtual ~AdjustUnitHolyCitiesCombatModifier();  // virtual slot 0
    // XP2 declaration 0x24bd850
    AdjustUnitHolyCitiesCombatModifier();
    // XP2 declaration 0x2358770
    static const char * GetTypeName();
    // XP2 declaration 0x2358780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitMilitaryPoliciesCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier
public:
    // XP2 declaration 0x2433310
    virtual ~AdjustUnitMilitaryPoliciesCombatModifier();  // virtual slot 0
    // XP2 declaration 0x24c18e0
    AdjustUnitMilitaryPoliciesCombatModifier();
    // XP2 declaration 0x23597f0
    static const char * GetTypeName();
    // XP2 declaration 0x2359800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitNeighborCombatModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNeighborCombatModifier
public:
    // XP2 declaration 0x24333c0
    virtual ~AdjustUnitNeighborCombatModifier();  // virtual slot 0
    // XP2 declaration 0x24c2e60
    AdjustUnitNeighborCombatModifier();
    // XP2 declaration 0x2359b50
    static const char * GetTypeName();
    // XP2 declaration 0x2359b60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitPerLuxuryAttackModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier
public:
    // XP2 declaration 0x2433490
    virtual ~AdjustUnitPerLuxuryAttackModifier();  // virtual slot 0
    // XP2 declaration 0x24c4940
    AdjustUnitPerLuxuryAttackModifier();
    // XP2 declaration 0x2359f70
    static const char * GetTypeName();
    // XP2 declaration 0x2359f80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitPlunderYields {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPlunderYields
public:
    // XP2 declaration 0x24334b0
    virtual ~AdjustUnitPlunderYields();  // virtual slot 0
    // XP2 declaration 0x24c4ea0
    AdjustUnitPlunderYields();
    // XP2 declaration 0x235a050
    static const char * GetTypeName();
    // XP2 declaration 0x235a060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitStrengthReductionForDamageModifier {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier
public:
    // XP2 declaration 0x2433730
    virtual ~AdjustUnitStrengthReductionForDamageModifier();  // virtual slot 0
    // XP2 declaration 0x24c9b10
    AdjustUnitStrengthReductionForDamageModifier();
    // XP2 declaration 0x235b770
    static const char * GetTypeName();
    // XP2 declaration 0x235b780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitWaterProtection {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t water_damage_q8 = 0);
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWaterProtection
public:
    // XP2 declaration 0x2433820
    virtual ~AdjustUnitWaterProtection();  // virtual slot 0
    // XP2 declaration 0x24cbb80
    AdjustUnitWaterProtection();
    // XP2 declaration 0x235c130
    static const char * GetTypeName();
    // XP2 declaration 0x235c140
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustAdjacentLevyCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdjacentLevyCombatBonus
public:
    // XP2 declaration 0x2437360
    virtual ~AdjustAdjacentLevyCombatBonus();  // virtual slot 0
    // XP2 declaration 0x25e3920
    AdjustAdjacentLevyCombatBonus();
    // XP2 declaration 0x23cd050
    static const char * GetTypeName();
    // XP2 declaration 0x23cd060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustNumberAlliesCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumberAlliesCombatBonus
public:
    // XP2 declaration 0x2437be0
    virtual ~AdjustNumberAlliesCombatBonus();  // virtual slot 0
    // XP2 declaration 0x25f9970
    AdjustNumberAlliesCombatBonus();
    // XP2 declaration 0x23d2360
    static const char * GetTypeName();
    // XP2 declaration 0x23d2370
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAgainstDistrictCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus
public:
    // XP2 declaration 0x2438460
    virtual ~AdjustUnitAgainstDistrictCombatBonus();  // virtual slot 0
    // XP2 declaration 0x26102e0
    AdjustUnitAgainstDistrictCombatBonus();
    // XP2 declaration 0x23d76d0
    static const char * GetTypeName();
    // XP2 declaration 0x23d76e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAntiAirStrength {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAntiAirStrength
public:
    // XP2 declaration 0x2438480
    virtual ~AdjustUnitAntiAirStrength();  // virtual slot 0
    // XP2 declaration 0x2610840
    AdjustUnitAntiAirStrength();
    // XP2 declaration 0x23d77b0
    static const char * GetTypeName();
    // XP2 declaration 0x23d77c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitPerUnusedMovementCombatBonus {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus
public:
    // XP2 declaration 0x2438630
    virtual ~AdjustUnitPerUnusedMovementCombatBonus();  // virtual slot 0
    // XP2 declaration 0x26148c0
    AdjustUnitPerUnusedMovementCombatBonus();
    // XP2 declaration 0x23d8300
    static const char * GetTypeName();
    // XP2 declaration 0x23d8310
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAdvancedPillaging {
    bool enabled = false;
    bool Initialize(bool use_advanced_pillaging = false);
    bool Apply(unit_pillage::Modifiers&) const;
    bool Remove(unit_pillage::Modifiers&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAdvancedPillaging
public:
    // XP2 declaration 0x2432b70
    virtual ~AdjustUnitAdvancedPillaging();  // virtual slot 0
    // XP2 declaration 0x24b0120
    AdjustUnitAdvancedPillaging();
    // XP2 declaration 0x2355260
    static const char * GetTypeName();
    // XP2 declaration 0x2355270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitBypassWalls {
    bool enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWalls
public:
    // XP2 declaration 0x2432c80
    virtual ~AdjustUnitBypassWalls();  // virtual slot 0
    // XP2 declaration 0x24b26c0
    AdjustUnitBypassWalls();
    // XP2 declaration 0x2355a40
    static const char * GetTypeName();
    // XP2 declaration 0x2355a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitCannotAttack {
    bool enabled = false;
    bool Initialize(bool disable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCannotAttack
public:
    // XP2 declaration 0x2432ca0
    virtual ~AdjustUnitCannotAttack();  // virtual slot 0
    // XP2 declaration 0x24b2c20
    AdjustUnitCannotAttack();
    // XP2 declaration 0x2355b10
    static const char * GetTypeName();
    // XP2 declaration 0x2355b20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEnableWallAttack {
    std::int32_t enabled = false;
    bool Initialize(bool enable = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttack
public:
    // XP2 declaration 0x2432e00
    virtual ~AdjustUnitEnableWallAttack();  // virtual slot 0
    // XP2 declaration 0x24b5760
    AdjustUnitEnableWallAttack();
    // XP2 declaration 0x2356e00
    static const char * GetTypeName();
    // XP2 declaration 0x2356e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitForceRetreat {
    bool enabled = false;
    bool Initialize(bool force_retreat = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitForceRetreat
public:
    // XP2 declaration 0x2432fb0
    virtual ~AdjustUnitForceRetreat();  // virtual slot 0
    // XP2 declaration 0x24b97d0
    AdjustUnitForceRetreat();
    // XP2 declaration 0x2357840
    static const char * GetTypeName();
    // XP2 declaration 0x2357850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitNoReductionForDamage {
    bool enabled = true;
    bool Initialize(bool no_reduction = true);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNoReductionForDamage
public:
    // XP2 declaration 0x2433430
    virtual ~AdjustUnitNoReductionForDamage();  // virtual slot 0
    // XP2 declaration 0x24c3920
    AdjustUnitNoReductionForDamage();
    // XP2 declaration 0x2359d00
    static const char * GetTypeName();
    // XP2 declaration 0x2359d10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitIgnoreRangedVsDistrictPenalty {
    bool enabled = false;
    bool Initialize(bool ignore = false);
    bool Apply(ranged_operations::Actor&) const;
    bool Remove(ranged_operations::Actor&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty
public:
    // XP2 declaration 0x24385b0
    virtual ~AdjustUnitIgnoreRangedVsDistrictPenalty();  // virtual slot 0
    // XP2 declaration 0x2613340
    AdjustUnitIgnoreRangedVsDistrictPenalty();
    // XP2 declaration 0x23d7f40
    static const char * GetTypeName();
    // XP2 declaration 0x23d7f50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitWMDProtection {
    std::int32_t blast = 0, fallout = 0;
    bool Initialize(std::int32_t blast_q8 = 0, std::int32_t fallout_q8 = 0);
    bool Apply(TurnUnit&) const;
    bool Remove(TurnUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitWMDProtection
public:
    // XP2 declaration 0x2433800
    virtual ~AdjustUnitWMDProtection();  // virtual slot 0
    // XP2 declaration 0x24cb620
    AdjustUnitWMDProtection();
    // XP2 declaration 0x235bf30
    static const char * GetTypeName();
    // XP2 declaration 0x235bf40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitDiploVizCombatModifier {
    std::int32_t amount = 0;
    bool delta = false;
    bool Initialize(std::int32_t amount_q8 = 0, bool delta_with_opponent = false);
    bool Apply(MeleeUnit&) const;
    bool Remove(MeleeUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDiploVizCombatModifier
public:
    // XP2 declaration 0x2436500
    virtual ~AdjustUnitDiploVizCombatModifier();  // virtual slot 0
    // XP2 declaration 0x2594320
    AdjustUnitDiploVizCombatModifier();
    // XP2 declaration 0x23a9200
    static const char * GetTypeName();
    // XP2 declaration 0x23a9210
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatStrength
public:
    // XP2 declaration 0x2432d00
    virtual ~AdjustUnitCombatStrength();  // virtual slot 0
    // XP2 declaration 0x24b3c40
    AdjustUnitCombatStrength();
    // XP2 declaration 0x2355e40
    static const char * GetTypeName();
    // XP2 declaration 0x2355e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::combat

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::CombatModifiers
namespace GameCore::Unit {
class CombatModifiers {
public:
    // No separate body
    void SetPostCombatHeal(int);
    // No separate body
    GameCore::UnitTypes GetCapturedCombatUnitType() const;
    int m_iBonusAttacks;  // offset 0x0
    int m_iVersusBarbarians;  // offset 0x4
    int m_iFriendlyTerritoryCombatMod;  // offset 0x8
    int m_iFlankingBonusModifier;  // offset 0xc
    int m_iSupportBonusModifier;  // offset 0x10
    int m_iPerLuxuryAttackModifier;  // offset 0x14
    int m_iPlunderYieldModifier;  // offset 0x18
    int m_iRaidBonus;  // offset 0x1c
    int m_iPostCombatHeal;  // offset 0x20
    GameCore::UnitTypes m_eCapturedCombatUnitType;  // offset 0x24
    int m_iStrengthReductionForDamageModifier;  // offset 0x28
    int m_iHigherDiploVizCombatMod;  // offset 0x2c
    int m_iEachDiploVizCombatMod;  // offset 0x30
    int m_iAdjacentLevyCombatModifier;  // offset 0x34
    int m_iNumberAlliesCombatModifier;  // offset 0x38
    int m_iStrengthReductionInsufficientFuel;  // offset 0x3c
    int m_iPerUnusedMovementCombatModifier;  // offset 0x40
    int m_iAdvancedCoastalRaid;  // offset 0x44
    int m_iCombatBonusAgainstDistrict;  // offset 0x48
    int m_iWMDBlastResistance;  // offset 0x4c
    int m_iWMDFalloutResistance;  // offset 0x50
    int m_iWaterDamageResistance;  // offset 0x54
    int m_iNumberHolyCitiesCombatModifier;  // offset 0x58
    int m_iNumberMilitaryPoliciesCombatModifier;  // offset 0x5c
    int m_iNumberNeighborCombatBonus;  // offset 0x60
    int m_iDirectLoyaltyDamage;  // offset 0x64
    int m_iCombatStrengthModifier;  // offset 0x68
    int m_iRangedStrengthModifier;  // offset 0x6c
    int m_iBombardStrengthModifier;  // offset 0x70
    int m_iAntiAirStrengthModifier;  // offset 0x74
    bool m_bBypassWalls;  // offset 0x78
    bool m_bEnableWallAttack;  // offset 0x79
    bool m_bCannotAttack;  // offset 0x7a
    bool m_bAdvancedPillaging;  // offset 0x7b
    bool m_bBypassCombatUnits;  // offset 0x7c
    bool m_bConductRaid;  // offset 0x7d
    bool m_bNoReductionForDamage;  // offset 0x7e
    bool m_bCaptureCombatUnits;  // offset 0x7f
    bool m_bCanForceRetreat;  // offset 0x80
    bool m_bIgnoreRangedVsDistrictPenalty;  // offset 0x81
    bool m_bFightWhileEmbarked;  // offset 0x82
    // XP2 declaration 0x2c2c780
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

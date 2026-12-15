#include "GameEffects/Effects/UnitCombat.hpp"
#include "UnitCombatFixture.hpp"

#include <array>
#include <stdexcept>

namespace {
using unit_combat_tests::Fixture;
using namespace Simulation;
using namespace Simulation::Combat;
using Int = std::int32_t;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

template<class Effect, class Unit, class Read>
void amount_effect(Unit& unit, Read read, const char* why) {
    Effect effect;
    check(effect.Initialize(-257) && effect.amount == -2, why);
    check(effect.Initialize() && effect.amount == 0 && effect.Apply(unit) && read() == 0, why);
    check(effect.Initialize(3 * 256 + 255) && effect.amount == 3 && effect.Apply(unit) && read() == 3, why);
    check(effect.Apply(unit) && read() == 6 && effect.Remove(unit) && read() == 3, why);
    check(effect.Remove(unit) && read() == 0, why);
}

template<class Effect, class Unit, class Read>
void flag_effect(Unit& unit, Read read, const char* why, bool default_value = false) {
    Effect effect;
    check(effect.Initialize() && effect.Apply(unit) && read() == default_value, why);
    check(effect.Remove(unit) && read() != default_value, why);
    check(effect.Initialize(false) && effect.Apply(unit) && !read() && effect.Remove(unit) && read(), why);
    check(effect.Initialize(true) && effect.Apply(unit) && read() && effect.Remove(unit) && !read(), why);
}

void movement_effects() {
    using namespace Simulation::Movement;
    Unit u;
    auto& m = u.modifiers;
    amount_effect<GameEffects::Effects::AdjustUnitMovement>(u, [&] { return m.GetExtraMoves(); }, "extra moves");
    amount_effect<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>(u, [&] { return m.GetClearTerrainStartMovement(); },
                                                       "clear terrain");
    amount_effect<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>(u, [&] { return m.GetFriendlyTerritoryStartMovement(); },
                                                            "friendly territory");
    amount_effect<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>(u, [&] { return m.GetEnemyTerritoryStartMovement(); },
                                                         "enemy territory");
    flag_effect<GameEffects::Effects::AdjustUnitEnterForeignLands>(u, [&] { return u.IsEnterForeignLands(); }, "foreign lands");
    flag_effect<GameEffects::Effects::AdjustUnitEscortMobility>(u, [&] { return u.HasEscortMobility(); }, "escort mobility");
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreRivers>(u, [&] { return u.CanIgnoreRivers(); }, "rivers");
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreShores>(u, [&] { return u.CanIgnoreShores(); }, "shores");
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>(u, [&] { return u.CanIgnoreCliffs(); }, "cliffs");

    GameEffects::Effects::AdjustUnitMovement extra;
    GameEffects::Effects::AdjustUnitClearTerrainStartMovement clear;
    u.base_moves = 4;
    u.remaining_q8 = 500;
    m.plot_cost = 1;
    check(extra.Initialize(-1) && extra.Apply(u) && clear.Initialize(-1) && clear.Apply(u)
        && u.GetMaxMoves() == 3 && u.remaining_q8 == 500, "negative movement and floor");
    check(extra.Remove(u) && clear.Remove(u) && u.GetMaxMoves() == 5,
          "removal adds one even when application hit the floor");
}

void combat_effects() {
    Fixture f;
    auto& h = f.health;
    auto& a = f.actor;
    auto& u = f.move;
    amount_effect<GameEffects::Effects::AdjustUnitNumAttacks>(u, [&] { return u.GetBonusAttacks(); }, "attacks");
    amount_effect<GameEffects::Effects::AdjustUnitBarbarianCombat>(h, [&] { return h.GetVersusBarbarian(); }, "barbarians");
    amount_effect<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>(h, [&] { return h.GetFriendlyTerritoryCombatMod(); },
                                                    "friendly combat");
    amount_effect<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>(h, [&] { return h.GetNumberHolyCitiesCombatModifier(); },
                                                      "holy cities");
    amount_effect<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>(h,
        [&] { return h.GetNumberMilitaryPoliciesCombatModifier(); }, "military policies");
    amount_effect<GameEffects::Effects::AdjustUnitNeighborCombatModifier>(h, [&] { return h.GetNumberNeighborCombatModifier(); },
                                                   "neighbors");
    amount_effect<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>(h, [&] { return h.GetPerLuxuryAttackModifier(); }, "luxury");
    amount_effect<GameEffects::Effects::AdjustUnitPlunderYields>(h, [&] { return h.GetPlunderYieldModifier(); }, "plunder");
    amount_effect<GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier>(h,
        [&] { return h.GetStrengthReductionForDamageModifier(); }, "damage reduction");
    amount_effect<GameEffects::Effects::AdjustUnitWaterProtection>(f.turn, [&] { return f.turn.GetWaterDamageResistance(); }, "water");
    amount_effect<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>(h, [&] { return h.GetAdjacentLevyCombatModifier(); }, "levies");
    amount_effect<GameEffects::Effects::AdjustNumberAlliesCombatBonus>(h, [&] { return h.GetNumberAlliesCombatModifier(); }, "allies");
    amount_effect<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>(h, [&] { return h.GetCombatBonusAgainstDistrict(); },
                                                        "district");
    amount_effect<GameEffects::Effects::AdjustUnitAntiAirStrength>(a, [&] { return GetAntiAirStrengthModifier(a); }, "anti air");
    amount_effect<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>(h,
        [&] { return h.GetPerUnusedMovementCombatModifier(); }, "unused moves");
    flag_effect<GameEffects::Effects::AdjustUnitAdvancedPillaging>(f.pillage, [&] { return f.pillage.GetAdvancedPillaging(); },
                                            "advanced pillage");
    flag_effect<GameEffects::Effects::AdjustUnitBypassWalls>(a, [&] { return a.IsBypassWalls(); }, "bypass");
    flag_effect<GameEffects::Effects::AdjustUnitCannotAttack>(a, [&] { return a.IsCannotAttack(); }, "cannot attack");
    flag_effect<GameEffects::Effects::AdjustUnitEnableWallAttack>(a, [&] { return a.IsEnableWallAttack(); }, "wall attack");
    flag_effect<GameEffects::Effects::AdjustUnitForceRetreat>(a, [&] { return CanForceRetreat(a); }, "retreat");
    flag_effect<GameEffects::Effects::AdjustUnitNoReductionForDamage>(h, [&] { return h.IsNoReductionForDamage(); }, "no reduction", true);
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreRangedVsDistrictPenalty>(a,
        [&] { return a.GetIgnoreRangedVsDistrictPenalty(); }, "district penalty");

    GameEffects::Effects::AdjustUnitWMDProtection protection;
    check(protection.Initialize(-257, 513) && protection.Apply(f.turn) && h.GetWMDBlastResistance() == -2
        && f.turn.GetWMDFalloutResistance() == 2, "independent Q8 resistance amounts");
    check(protection.Remove(f.turn) && !h.GetWMDBlastResistance() && !f.turn.GetWMDFalloutResistance()
        && protection.Initialize() && !protection.blast && !protection.fallout, "resistance removal and defaults");

    GameEffects::Effects::AdjustUnitDiploVizCombatModifier visibility;
    check(visibility.Initialize(1025) && visibility.Apply(h) && h.GetEachDiploVizCombatModifier() == 4
        && !h.GetHigherDiploVizCombatModifier() && visibility.Remove(h) && !h.GetEachDiploVizCombatModifier(),
        "default visibility branch");
    check(visibility.Initialize(60 * 256, true) && visibility.Apply(h) && visibility.Apply(h)
        && !h.GetEachDiploVizCombatModifier() && h.GetHigherDiploVizCombatModifier() == 100
        && visibility.Remove(h) && h.GetHigherDiploVizCombatModifier() == 40,
        "opponent delta branch and non-invertible cap");
    check(visibility.Initialize() && !visibility.delta && !visibility.amount, "visibility defaults");

    GameEffects::Effects::AdjustUnitCombatStrength strength;
    auto values = [&] {
        return std::array{h.GetCombatStrengthModifier(), GetRangedStrengthModifier(f.turn),
                          h.GetBombardStrengthModifier(), GetAntiAirStrengthModifier(a)};
    };
    const std::array<Int, 4> zero{};
    strength.amount = 8;
    check(strength.Apply(a) && values() == zero && strength.Remove(a) && values() == zero, "unknown strength id");
    for (const auto& [name, index] : std::array<std::pair<const char*, int>, 6>{
             {{"MELEE", 0}, {"RANGED", 1}, {"BOMBARD", 2}, {"ANTIAIR", 3}, {"ranged", 0}, {"", 0}}}) {
        auto expected = zero;
        expected[index] = -2;
        check(strength.Initialize(-257, name) && strength.Apply(a) && values() == expected
            && strength.Remove(a) && values() == zero, "combat strength selector");
    }
    check(strength.Initialize() && !strength.amount && strength.type == GameEffects::Effects::AdjustUnitCombatStrength::Type::melee,
          "default melee");
    check(!f.random.GetCallCount(), "effects do not draw randomness");
}

} // namespace

int main() {
    movement_effects();
    combat_effects();
}

// XP2 test 0x25e3920 AdjustAdjacentLevyCombatBonus::AdjustAdjacentLevyCombatBonus

// XP2 test 0x25f9970 AdjustNumberAlliesCombatBonus::AdjustNumberAlliesCombatBonus

// XP2 test 0x24b0120 AdjustUnitAdvancedPillaging::AdjustUnitAdvancedPillaging

// XP2 test 0x26102e0 AdjustUnitAgainstDistrictCombatBonus::AdjustUnitAgainstDistrictCombatBonus

// XP2 test 0x2610840 AdjustUnitAntiAirStrength::AdjustUnitAntiAirStrength

// XP2 test 0x24b16a0 AdjustUnitBarbarianCombat::AdjustUnitBarbarianCombat

// XP2 test 0x24b26c0 AdjustUnitBypassWalls::AdjustUnitBypassWalls

// XP2 test 0x24b2c20 AdjustUnitCannotAttack::AdjustUnitCannotAttack

// XP2 test 0x24b3180 AdjustUnitClearTerrainStartMovement::AdjustUnitClearTerrainStartMovement

// XP2 test 0x24b3c40 AdjustUnitCombatStrength::AdjustUnitCombatStrength

// XP2 test 0x2594320 AdjustUnitDiploVizCombatModifier::AdjustUnitDiploVizCombatModifier

// XP2 test 0x24b5760 AdjustUnitEnableWallAttack::AdjustUnitEnableWallAttack

// XP2 test 0x2612880 AdjustUnitEnemyTerritoryStartMovement::AdjustUnitEnemyTerritoryStartMovement

// XP2 test 0x24b6770 AdjustUnitEnterForeignLands::AdjustUnitEnterForeignLands

// XP2 test 0x24b7230 AdjustUnitEscortMobility::AdjustUnitEscortMobility

// XP2 test 0x24b97d0 AdjustUnitForceRetreat::AdjustUnitForceRetreat

// XP2 test 0x24ba290 AdjustUnitFriendlyTerritoryCombat::AdjustUnitFriendlyTerritoryCombat

// XP2 test 0x24ba7f0 AdjustUnitFriendlyTerritoryStartMovement::AdjustUnitFriendlyTerritoryStartMovement

// XP2 test 0x24bd850 AdjustUnitHolyCitiesCombatModifier::AdjustUnitHolyCitiesCombatModifier

// XP2 test 0x24bddb0 AdjustUnitIgnoreCliffWalls::AdjustUnitIgnoreCliffWalls

// XP2 test 0x2613340 AdjustUnitIgnoreRangedVsDistrictPenalty::AdjustUnitIgnoreRangedVsDistrictPenalty

// XP2 test 0x24be870 AdjustUnitIgnoreRivers::AdjustUnitIgnoreRivers

// XP2 test 0x24bedd0 AdjustUnitIgnoreShores::AdjustUnitIgnoreShores

// XP2 test 0x24c18e0 AdjustUnitMilitaryPoliciesCombatModifier::AdjustUnitMilitaryPoliciesCombatModifier

// XP2 test 0x24c23a0 AdjustUnitMovement::AdjustUnitMovement

// XP2 test 0x24c2e60 AdjustUnitNeighborCombatModifier::AdjustUnitNeighborCombatModifier

// XP2 test 0x24c3920 AdjustUnitNoReductionForDamage::AdjustUnitNoReductionForDamage

// XP2 test 0x24c3e80 AdjustUnitNumAttacks::AdjustUnitNumAttacks

// XP2 test 0x24c4940 AdjustUnitPerLuxuryAttackModifier::AdjustUnitPerLuxuryAttackModifier

// XP2 test 0x26148c0 AdjustUnitPerUnusedMovementCombatBonus::AdjustUnitPerUnusedMovementCombatBonus

// XP2 test 0x24c4ea0 AdjustUnitPlunderYields::AdjustUnitPlunderYields

// XP2 test 0x24c9b10 AdjustUnitStrengthReductionForDamageModifier::AdjustUnitStrengthReductionForDamageModifier

// XP2 test 0x24cb620 AdjustUnitWMDProtection::AdjustUnitWMDProtection

// XP2 test 0x24cbb80 AdjustUnitWaterProtection::AdjustUnitWaterProtection

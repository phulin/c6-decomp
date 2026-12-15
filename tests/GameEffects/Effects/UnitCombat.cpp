#include "GameEffects/Effects/UnitCombat.hpp"
#include "UnitCombatFixture.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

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
    owner_tests::Fixture f;
    auto& unit = *f.grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Test::UnitAmountFixture live{f.cities, unit};
    auto& u = f.moving(unit);
    auto& m = u.modifiers;
    auto friendly = Test::CreateAmount<GameEffects::Effects::AdjustUnitFriendlyTerritoryStartMovement>(live, "3.99609375");
    auto enemy = Test::CreateAmount<GameEffects::Effects::AdjustUnitEnemyTerritoryStartMovement>(live, "2");
    auto extra = Test::CreateAmount<GameEffects::Effects::AdjustUnitMovement>(live, "-0.00390625");
    auto clear = Test::CreateAmount<GameEffects::Effects::AdjustUnitClearTerrainStartMovement>(live, "-0.00390625");
    auto zero = Test::CreateAmount<GameEffects::Effects::AdjustUnitMovement>(live, nullptr);
    u.base_moves = 4;
    u.remaining_q8 = 500;
    m.plot_cost = 1;
    m.territory = Simulation::Movement::Territory::friendly;
    check(zero->Apply(live.subject, 1) && !m.GetExtraMoves() &&
          friendly->Apply(live.subject, 2) && friendly->Apply(live.subject, 3) &&
          enemy->Apply(live.subject, 4) && u.GetMaxMoves() == 10, "friendly start movement stacks");
    m.territory = Simulation::Movement::Territory::enemy;
    check(u.GetMaxMoves() == 6 && enemy->Remove(live.subject, 4) &&
          friendly->Remove(live.subject, 3) && friendly->Remove(live.subject, 2) &&
          !m.GetFriendlyTerritoryStartMovement() && !m.GetEnemyTerritoryStartMovement(), "territory removal");
    check(extra->Apply(live.subject, 5) && clear->Apply(live.subject, 6)
        && u.GetMaxMoves() == 3 && u.remaining_q8 == 500, "negative movement and floor");
    check(extra->Remove(live.subject, 5) && clear->Remove(live.subject, 6) && u.GetMaxMoves() == 5,
          "removal adds one even when application hit the floor");
    f.unchanged_rng();
    flag_effect<GameEffects::Effects::AdjustUnitEnterForeignLands>(u, [&] { return u.IsEnterForeignLands(); }, "foreign lands");
    flag_effect<GameEffects::Effects::AdjustUnitEscortMobility>(u, [&] { return u.HasEscortMobility(); }, "escort mobility");
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreRivers>(u, [&] { return u.CanIgnoreRivers(); }, "rivers");
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreShores>(u, [&] { return u.CanIgnoreShores(); }, "shores");
    flag_effect<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>(u, [&] { return u.CanIgnoreCliffs(); }, "cliffs");
}

struct UnitAmounts : owner_tests::Fixture {
    GameCore::AI::ValueManager values{{0, 1, 2, 3, 4, 5}};
    GameCore::Map::Improvement::Yields plots{map, values};
    Modifiers::Events::Objects objects{cities, plots, {}};
    GameEffects::Instance effects{objects.pool, {.unit_grants = &grants}};
    std::shared_ptr<GameEffects::SimpleModifierDefinition> definition =
        std::make_shared<GameEffects::SimpleModifierDefinition>();
    Modifiers::Object owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    GameEffects::EffectParameters params{effects, std::make_shared<Modifiers::DefinitionRef>(definition), owner};
    GameCore::Unit::Instance& unit = *grants.InitUnit(0, owner_tests::warrior, owner_tests::center);
    Modifiers::Object subject = objects.MakeObject(&unit);
    UnitAmounts() {
        game.player_to_index[0] = game.player_to_id[0] = game.players[0].id = 0;
    }
};

template<class Product, class Read>
void combat_amount(UnitAmounts& live, Read read) {
    const auto* name = Product::GetTypeName();
    const auto refs = live.owner.use_count();
    auto missing = Test::CreateAmount<Product>(live, nullptr);
    check(missing->Apply(live.subject, 8) && !read() && missing->Remove(live.subject, 8) && !read(), name);
    auto negative = Test::CreateAmount<Product>(live, "-1.00390625");
    auto positive = Test::CreateAmount<Product>(live, "3.99609375");
    check(live.owner.use_count() == refs && negative->Apply(live.subject, 8) && read() == -2 &&
          negative->Remove(live.subject, 8) && !read(), name);
    check(positive->Apply(live.subject, 9) && read() == 3 &&
          positive->Apply(live.subject, 10) && read() == 6, name);
    live.game.player_to_index[0] = -1;
    check(!positive->Apply(live.subject, 8) && !positive->Remove(live.subject, 8) && read() == 6, name);
    live.game.player_to_index[0] = 0;
    check(positive->Remove(live.subject, 10) && read() == 3 &&
          positive->Remove(live.subject, 9) && !read(), name);
}

void combat_amounts() {
    UnitAmounts live;
    auto& unit = live.unit;
    auto& h = unit.EditCombatModifiers();
    combat_amount<GameEffects::Effects::AdjustAdjacentLevyCombatBonus>(live, [&] { return h.GetAdjacentLevyCombatModifier(); });
    combat_amount<GameEffects::Effects::AdjustNumberAlliesCombatBonus>(live, [&] { return h.GetNumberAlliesCombatModifier(); });
    combat_amount<GameEffects::Effects::AdjustUnitAgainstDistrictCombatBonus>(live, [&] { return h.GetCombatBonusAgainstDistrict(); });
    combat_amount<GameEffects::Effects::AdjustUnitAntiAirStrength>(live, [&] { return h.anti_air_modifier; });
    combat_amount<GameEffects::Effects::AdjustUnitBarbarianCombat>(live, [&] { return h.GetVersusBarbarian(); });
    combat_amount<GameEffects::Effects::AdjustUnitFriendlyTerritoryCombat>(live, [&] { return h.GetFriendlyTerritoryCombatMod(); });
    combat_amount<GameEffects::Effects::AdjustUnitHolyCitiesCombatModifier>(live, [&] { return h.GetNumberHolyCitiesCombatModifier(); });
    combat_amount<GameEffects::Effects::AdjustUnitMilitaryPoliciesCombatModifier>(live, [&] { return h.GetNumberMilitaryPoliciesCombatModifier(); });
    combat_amount<GameEffects::Effects::AdjustUnitNeighborCombatModifier>(live, [&] { return h.GetNumberNeighborCombatModifier(); });
    combat_amount<GameEffects::Effects::AdjustUnitNumAttacks>(live, [&] { return live.moving(unit).GetMaxNumAttacks() - 1; });
    combat_amount<GameEffects::Effects::AdjustUnitPerLuxuryAttackModifier>(live, [&] { return h.GetPerLuxuryAttackModifier(); });
    combat_amount<GameEffects::Effects::AdjustUnitPerUnusedMovementCombatBonus>(live, [&] { return h.GetPerUnusedMovementCombatModifier(); });
    using Reduction = GameEffects::Effects::AdjustUnitStrengthReductionForDamageModifier;
    auto reduction = [&] { return h.GetStrengthReductionForDamageModifier(); };
    // XP2 0x2423120 clamps each change to [0, 100]. Leave room for the signed delta.
    h.ChangeStrengthReductionForDamageModifier(2);
    combat_amount<Reduction>(live, [&] { return reduction() - 2; });
    auto negative = Test::CreateAmount<Reduction>(live, "-3");
    check(negative->Apply(live.subject, 8) && reduction() == 0 &&
          negative->Remove(live.subject, 8) && reduction() == 3, "damage reduction lower bound");
    auto positive = Test::CreateAmount<Reduction>(live, "98");
    check(positive->Apply(live.subject, 9) && reduction() == 100 &&
          positive->Remove(live.subject, 9) && reduction() == 2, "damage reduction upper bound");
    h.ChangeBonusAttacks(INT32_MAX);
    h.ChangeBonusAttacks(1);
    check(h.GetBonusAttacks() == INT32_MIN && live.moving(unit).GetMaxNumAttacks() == INT32_MIN + 1,
          "movement reads the live wrapped combat bonus");
    live.unchanged_rng();
}

void combat_effects() {
    Fixture f;
    auto& h = f.health;
    auto& a = f.actor;
    amount_effect<GameEffects::Effects::AdjustUnitPlunderYields>(h, [&] { return h.GetPlunderYieldModifier(); }, "plunder");
    amount_effect<GameEffects::Effects::AdjustUnitWaterProtection>(f.turn, [&] { return f.turn.GetWaterDamageResistance(); }, "water");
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
    combat_amounts();
    combat_effects();
}

// XP2 test 0x24b0120 AdjustUnitAdvancedPillaging::AdjustUnitAdvancedPillaging

// XP2 test 0x24b26c0 AdjustUnitBypassWalls::AdjustUnitBypassWalls

// XP2 test 0x24b2c20 AdjustUnitCannotAttack::AdjustUnitCannotAttack

// XP2 test 0x24b3c40 AdjustUnitCombatStrength::AdjustUnitCombatStrength

// XP2 test 0x2594320 AdjustUnitDiploVizCombatModifier::AdjustUnitDiploVizCombatModifier

// XP2 test 0x24b5760 AdjustUnitEnableWallAttack::AdjustUnitEnableWallAttack

// XP2 test 0x24b6770 AdjustUnitEnterForeignLands::AdjustUnitEnterForeignLands

// XP2 test 0x24b7230 AdjustUnitEscortMobility::AdjustUnitEscortMobility

// XP2 test 0x24b97d0 AdjustUnitForceRetreat::AdjustUnitForceRetreat

// XP2 test 0x24bddb0 AdjustUnitIgnoreCliffWalls::AdjustUnitIgnoreCliffWalls

// XP2 test 0x2613340 AdjustUnitIgnoreRangedVsDistrictPenalty::AdjustUnitIgnoreRangedVsDistrictPenalty

// XP2 test 0x24be870 AdjustUnitIgnoreRivers::AdjustUnitIgnoreRivers

// XP2 test 0x24bedd0 AdjustUnitIgnoreShores::AdjustUnitIgnoreShores

// XP2 test 0x24c3920 AdjustUnitNoReductionForDamage::AdjustUnitNoReductionForDamage

// XP2 test 0x24c4ea0 AdjustUnitPlunderYields::AdjustUnitPlunderYields

// XP2 test 0x24cb620 AdjustUnitWMDProtection::AdjustUnitWMDProtection

// XP2 test 0x24cbb80 AdjustUnitWaterProtection::AdjustUnitWaterProtection

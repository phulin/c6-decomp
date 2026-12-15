#include "GameEffects/Effects/UnitCombat.hpp"
#include "Simulation/TurnUnit.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

#include <array>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Combat;
using Int = std::int32_t;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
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
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitEnterForeignLands>(live, live.subject, "Enter", false,
        [&] { return u.IsEnterForeignLands(); });
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitEscortMobility>(live, live.subject, "EscortMobility", false,
        [&] { return u.HasEscortMobility(); });
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitIgnoreRivers>(live, live.subject, "Ignore", false,
        [&] { return u.CanIgnoreRivers(); });
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitIgnoreShores>(live, live.subject, "Ignore", false,
        [&] { return u.CanIgnoreShores(); });
    Test::CheckBoolean<GameEffects::Effects::AdjustUnitIgnoreCliffWalls>(live, live.subject, "Ignore", false,
        [&] { return u.CanIgnoreCliffs(); });
    f.unchanged_rng();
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
    using namespace GameEffects::Effects;
    UnitAmounts live;
    auto& h = live.unit.EditCombatModifiers();
    auto& subject = live.subject;
    TurnUnit turn{live.moving(live.unit), h, live.unit.operations};
    combat_amount<AdjustUnitPlunderYields>(live, [&] { return h.GetPlunderYieldModifier(); });
    auto water = Test::CreateAmount<AdjustUnitWaterProtection>(live, "-1.00390625", "WaterDamage");
    check(water->Apply(subject, 1) && turn.GetWaterDamageResistance() == -2 &&
          water->Remove(subject, 1) && !turn.GetWaterDamageResistance(), "water resistance");
    Test::CheckBoolean<AdjustUnitAdvancedPillaging>(live, subject, "UseAdvancedPillaging", false,
        [&] { return h.GetAdvancedPillaging(); });
    Test::CheckBoolean<AdjustUnitBypassWalls>(live, subject, "Enable", false, [&] { return h.bypass_walls; });
    Test::CheckBoolean<AdjustUnitCannotAttack>(live, subject, "Disable", false, [&] { return h.cannot_attack; });
    Test::CheckBoolean<AdjustUnitEnableWallAttack>(live, subject, "Enable", false, [&] { return h.enable_wall_attack; });
    Test::CheckBoolean<AdjustUnitForceRetreat>(live, subject, "ForceRetreat", false, [&] { return h.force_retreat; });
    Test::CheckBoolean<AdjustUnitNoReductionForDamage>(live, subject, "NoReduction", true,
        [&] { return h.IsNoReductionForDamage(); });
    Test::CheckBoolean<AdjustUnitIgnoreRangedVsDistrictPenalty>(live, subject, "Ignore", false,
        [&] { return h.ignore_district_penalty; });

    live.definition->arguments = {{"Blast", "-1.00390625"}, {"Fallout", "2.00390625"}};
    auto protection = GameEffects::Factories::EffectFactory<AdjustUnitWMDProtection>().Create(live.params);
    live.definition->arguments.clear();
    check(protection && protection->Apply(subject, 2) && h.GetWMDBlastResistance() == -2 &&
          turn.GetWMDFalloutResistance() == 2, "independent Q8 resistance amounts");
    check(protection->Remove(subject, 2) && !h.GetWMDBlastResistance() && !turn.GetWMDFalloutResistance(),
          "resistance removal");
    protection = Test::CreateAmount<AdjustUnitWMDProtection>(live, nullptr);
    check(protection->Apply(subject, 2) && !h.GetWMDBlastResistance() && !turn.GetWMDFalloutResistance(),
          "resistance defaults");

    auto visibility = Test::CreateAmount<AdjustUnitDiploVizCombatModifier>(live, "4.00390625");
    check(visibility->Apply(subject, 3) && h.GetEachDiploVizCombatModifier() == 4 &&
          !h.GetHigherDiploVizCombatModifier() && visibility->Remove(subject, 3) && !h.GetEachDiploVizCombatModifier(),
          "default visibility branch");
    live.definition->arguments = {{"Amount", "60"}, {"DeltaWithOpponent", "true"}};
    visibility = GameEffects::Factories::EffectFactory<AdjustUnitDiploVizCombatModifier>().Create(live.params);
    check(visibility && visibility->Apply(subject, 4) && visibility->Apply(subject, 5) &&
          !h.GetEachDiploVizCombatModifier() && h.GetHigherDiploVizCombatModifier() == 100 &&
          visibility->Remove(subject, 5) && h.GetHigherDiploVizCombatModifier() == 40,
          "opponent delta branch and non-invertible cap");

    auto values = [&] {
        return std::array{h.GetCombatStrengthModifier(), GetRangedStrengthModifier(turn),
                          h.GetBombardStrengthModifier(), h.anti_air_modifier};
    };
    const std::array<Int, 4> zero{};
    for (const auto& [name, index] : std::array<std::pair<const char*, int>, 6>{
             {{"MELEE", 0}, {"RANGED", 1}, {"BOMBARD", 2}, {"ANTIAIR", 3}, {"ranged", 0}, {"", 0}}}) {
        auto expected = zero;
        expected[index] = -2;
        live.definition->arguments = {{"Amount", "-1.00390625"}, {"Type", name}};
        auto strength = GameEffects::Factories::EffectFactory<AdjustUnitCombatStrength>().Create(live.params);
        check(strength && strength->Apply(subject, 6) && values() == expected &&
              strength->Remove(subject, 6) && values() == zero, "combat strength selector");
    }
    auto strength = Test::CreateAmount<AdjustUnitCombatStrength>(live, "2");
    check(strength->Apply(subject, 7) && h.GetCombat() == 22 &&
          strength->Remove(subject, 7) && h.GetCombat() == 20, "default melee");
    live.unchanged_rng();
}

} // namespace

int main() {
    movement_effects();
    combat_amounts();
    combat_effects();
}

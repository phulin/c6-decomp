#include "GameCore/Unit/Progression.hpp"
#include "GameEffects/Effects/UnitProgression.hpp"

#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"

namespace {
using namespace owner_tests;
using namespace Simulation::UnitProgression;

void experience() {
    Fixture f;
    f.grants.experience = f.transfer.experience;
    auto& type = f.grants.types[warrior];
    check(GetInitialLevel(type) == 1, "default initial level");
    type.initial_level = 2;
    auto& unit = *f.grants.InitUnit(1, warrior, center);
    auto& xp = unit.EditExperience();
    check(GetInitialLevel(type) == 2 && &xp == &f.xp(unit) && xp.points == 15 && xp.can_promote,
          "initial threshold uses live experience");
    check(GetPlayer(xp, f.game) == &f.game.players[1] && EditPlayer(xp, f.game) == &f.game.players[1],
          "parent owner selects player");
    f.processor.players[1].valid = false;
    check(!GetPlayer(xp, f.game) && !EditPlayer(xp, f.game), "manager hides invalid player");

    f.processor.players[1].valid = true;
    Test::UnitAmountFixture live{f.cities, unit};
    auto zero = Test::CreateAmount<GameEffects::Effects::AdjustUnitExperienceModifier>(live, nullptr);
    auto attack = Test::CreateAmount<GameEffects::Effects::AdjustUnitAttackExperienceModifier>(live, "-24.984375");
    auto general = Test::CreateAmount<GameEffects::Effects::AdjustUnitExperienceModifier>(live, "25.99609375");
    check(zero->Apply(live.subject, 1) && xp.general_q8 == 256, "empty modifier arguments");
    check(attack->Apply(live.subject, 2) &&
          xp.GetExperienceModifier(true, 0) == 192 && xp.GetExperienceModifier(false, 0) == 256,
          "attack percentage is conditional");
    check(general->Apply(live.subject, 3) && xp.GetExperienceModifier(true, 0) == 256 &&
          xp.GetExperienceModifier(false, 0) == 320, "general and attack stack");
    check(attack->Remove(live.subject, 2) && !xp.attacking_q8 && general->Remove(live.subject, 3) && xp.general_q8 == 256,
          "remove both modifiers");
    general = Test::CreateAmount<GameEffects::Effects::AdjustUnitExperienceModifier>(live, "1");
    check(general->Apply(live.subject, 3) && xp.general_q8 == 258 &&
          general->Remove(live.subject, 3) && xp.general_q8 == 255, "negative percentage is converted on removal");

    GameEffects::Effects::AdjustUnitExperienceLevel level;
    check(level.Initialize() && !level.amount && !level.Apply(nullptr), "missing subject");
    Id reported = 0;
    xp.report = [&](Hash event, Id value) {
        check(event == 0xa038d885 && value == xp.level, "level written before report");
        reported = value;
    };
    check(level.Initialize(2 * 256 + 90) && level.Apply(&xp) && reported == 3 && xp.points == 15 &&
          xp.can_promote && xp.notify_needed && xp.at_threshold, "changing level leaves XP flags intact");
    xp.level = INT32_MAX;
    check(level.Apply(&xp) && reported == INT32_MIN + 1 && !level.SupportsRemove() && !level.Remove() &&
          xp.level == reported, "level wraps and cannot be removed");
    f.unchanged_rng();
}

void formations() {
    Fixture f;
    auto& player = f.grants.State(0);
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    PlayerUnitProduction costs;
    UnitTraining training{{}, costs, nullptr};
    auto& grant_player = f.grants.State(0);
    f.techs.nodes = {{6}, {7}};
    f.culture.nodes = {{4}};
    grant_player.techs.acquired.resize(8);
    grant_player.culture.acquired.resize(5);
    grant_player.culture.acquired[4] = true;
    training.creation = &f.live;
    training.has_civic = [](Id) -> bool { throw std::runtime_error("live civic query was overridden"); };
    training.has_tech = [](Id) -> bool { throw std::runtime_error("live technology query was overridden"); };
    GameEffects::Effects::AdjustCorpsArmyPrereq unlock;
    check(unlock.Initialize() && unlock.corps && unlock.domain == 2 && unlock.Apply(costs) &&
          training.CanFormMilitaryFormation(2, 1), "empty land unlock");
    check(unlock.Initialize(true, "DOMAIN_LAND", 4, 6) && unlock.Apply(costs) &&
          !training.CanFormMilitaryFormation(2, 1) && training.CanFormMilitaryFormation(0, 1),
          "land corps restricted");
    check(!training.CanFormMilitaryFormation(2, 1), "technology also required");
    grant_player.techs.acquired[6] = true;
    check(training.CanFormMilitaryFormation(2, 1) && unlock.Initialize(true, "DOMAIN_LAND", -1, 7) &&
          unlock.Apply(costs) && costs.GetCorpsArmyUnlockCivic(true, true) == 4 &&
          !training.CanFormMilitaryFormation(2, 1), "unspecified prerequisite retained");
    check(unlock.Initialize(false, "unknown", 11) && unlock.Apply(costs) && !unlock.Remove() &&
          !unlock.SupportsRemove() && costs.GetCorpsArmyUnlockCivic(false, false) == 11,
          "other domains target naval slot");

    check(NameToMilitaryFormationType(GameCore::Utilities::MakeHash("STANDARD_MILITARY_FORMATION")) == 0 &&
          NameToMilitaryFormationType(GameCore::Utilities::MakeHash("CORPS_MILITARY_FORMATION")) == 1 &&
          NameToMilitaryFormationType(GameCore::Utilities::MakeHash("ARMY_MILITARY_FORMATION")) == 2 &&
          NameToMilitaryFormationType(0) == -1, "formation hashes");
    GameEffects::Effects::AdjustUnitMilitaryFormation formation;
    GameEffects::Effects::AdjustCorpsArmyModifiedStrength strength;
    check(formation.Initialize() && formation.formation == -1 && !formation.Apply(nullptr, f.live) &&
          strength.Initialize() && strength.corps && strength.domain == 2 && !strength.amount,
          "formation defaults and missing unit");
    f.live.formation_report = [&](Hash event, const Unit& subject) {
        check(event == 0x577efb25 && &subject == &unit && subject.health.GetCombat() == 30,
              "formation report on live subject");
        f.trace += "report ";
    };
    f.live.formation_signal = [&](const Unit&) { f.trace += "signal "; };
    check(formation.Initialize("CORPS_MILITARY_FORMATION") && formation.Apply(&unit, f.live) &&
          !formation.Remove() && !formation.SupportsRemove() && unit.military_formation == 1 &&
          f.trace == "report signal ", "permanent corps");
    check(strength.Initialize(true, "DOMAIN_LAND", 3 * 256 + 1) && strength.Apply(player) &&
          unit.health.GetCombat() == 33 && strength.Remove(player) && unit.health.GetCombat() == 30,
          "formation combat refresh");
    check(strength.Initialize(false, "DOMAIN_SEA", -1) && strength.Apply(player) &&
          player.GetModifiedArmyCorpsStrength(false, false) == -1 && strength.Remove(player) &&
          !player.GetModifiedArmyCorpsStrength(false, false), "naval army adjustment");
    check(formation.Initialize() && formation.Apply(&unit, f.live) && unit.military_formation == -1 &&
          unit.health.GetCombat() == 20, "default resets rank");
    f.unchanged_rng();
}

void religion_and_owner() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(barbarians, apostle, center);
    GameEffects::Effects::AdjustUnitNWDeferredCharges charges;
    check(&unit.EditReligion() == &unit.GetReligion() && charges.Initialize() && !charges.amount &&
          charges.Initialize(-257) && charges.Apply(unit) && unit.GetReligion().GetNWDeferredCharges() == -2 &&
          charges.Remove(unit) && unit.GetReligion().GetNWDeferredCharges() == 0, "deferred charges stay signed");
    GameEffects::Effects::AdjustUnitRelicUponDeath relic;
    unit.religion.SetRelicUponDeath(Relics::martyred_apostle);
    check(relic.Initialize("RELIC_SOURCE_GOVERNOR") && relic.Apply(unit) &&
          Hash(unit.religion.IsRelicUponDeath()) == Relics::governor && relic.Remove(unit) &&
          unit.religion.IsRelicUponDeath() == -1, "removal clears the source");
    check(relic.Initialize() && relic.source == -1, "empty source");
    GameEffects::Effects::AdjustUnitOwner transfer;
    check(!transfer.Initialize({}) && transfer.Initialize(0) && !transfer.Initialize({}) && !transfer.owner &&
          transfer.Apply(nullptr, f.transfer), "owner interface and null subject");
    Unit* acquired = nullptr;
    f.transfer.unit_signal = [&](Unit& next) { acquired = &next; };
    check(transfer.Apply(&unit, f.transfer) && unit.operations.IsDelayedDeath() && acquired &&
          !acquired->levied && acquired->GetOwner() == 0 && acquired->GetLocation() == center &&
          !transfer.SupportsRemove() && !transfer.Remove(), "permanent ownership replacement");
    f.unchanged_rng();
}

void ability_and_operation() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    PlayerUnitProduction costs;
    UnitTraining training{{}, costs, nullptr};
    ResourceClimate climate;
    GameCore::Unit::Upgrade::Manager manager{f.lifetime, training, f.live, climate, f, f, f.transfer.experience};
    manager.abilities = {{}, {.all_combat_units = true}};
    GameEffects::Effects::GrantAbility ability;
    check(ability.Initialize() && ability.ability == -1 && ability.Apply(unit, manager) &&
          ability.Remove(unit, manager) && unit.veteran.abilities.empty(), "missing ability still reports success");
    check(ability.Initialize(0) && ability.Apply(unit, manager) && !unit.veteran.HasAbility(0),
          "ability incompatibility ignored by effect");
    auto& veteran = unit.veteran;
    check(ability.Initialize(1) && ability.Apply(unit, manager) && ability.Apply(unit, manager) &&
          veteran.abilities[1] == 2 && ability.Remove(unit, manager) && veteran.HasAbility(1) &&
          ability.Remove(unit, manager) && !veteran.HasAbility(1), "stacked ability counts");

    UnitOperations::Definitions rows({{ops::move_to_hash}, {ops::skip_hash}});
    UnitOperations::Disabled disabled{rows, {false, false}};
    ops::Context context{};
    context.skip_id = 1;
    context.disabled_operations = &disabled;
    context.turn_active = context.tactical_commands = context.has_plot = true;
    GameCore::Unit::Operations::Manager orders{f.moving(unit), unit.operations, nullptr, context, f};
    GameEffects::Effects::ChangeUnitOperationAvailable change;
    check(change.Initialize() && change.operation == -1 && !change.available && change.Apply(disabled) &&
          orders.CanStart(), "unknown index ignored");
    check(change.Initialize(1) && change.Apply(disabled) && !orders.CanStart() &&
          !disabled.IsOperationDisabled(0) && change.Remove(disabled) && orders.CanStart(),
          "operation admission reads effect");
    check(change.Initialize(1, true) && change.Apply(disabled) && orders.CanStart() &&
          change.Remove(disabled) && !orders.CanStart(), "removal writes the inverse without saving state");
    f.unchanged_rng();
}

} // namespace

int main() {
    experience();
    formations();
    religion_and_owner();
    ability_and_operation();
}

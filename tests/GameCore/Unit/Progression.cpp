#include "PlayerAmountEffectFixture.hpp"
#include "EffectDefinition.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/Unit/Progression.hpp"
#include "GameEffects/Effects/UnitProgression.hpp"

#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Repository.hpp"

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

    using Level = GameEffects::Effects::AdjustUnitExperienceLevel;
    auto level = Test::CreateAmount<Level>(live, nullptr);
    check(!level->Apply({}, 4) && !static_cast<Level&>(*level).Apply(nullptr), "missing subject");
    Id reported = 0;
    xp.report = [&](Hash event, Id value) {
        check(event == 0xa038d885 && value == xp.level, "level written before report");
        reported = value;
    };
    level = Test::CreateAmount<Level>(live, "2.3515625");
    check(level->Apply(live.subject, 4) && reported == 3 && xp.points == 15 &&
          xp.can_promote && xp.notify_needed && xp.at_threshold, "changing level leaves XP flags intact");
    xp.level = INT32_MAX;
    check(level->Apply(live.subject, 4) && reported == INT32_MIN + 1 && !level->SupportsRemove() &&
          !level->Remove(live.subject, 4) &&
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
    Simulation::Test::SetResearchNodes(f.techs, {{6}, {7}});
    Simulation::Test::SetResearchNodes(f.culture, {{4}});
    grant_player.techs.acquired.resize(8);
    grant_player.culture.acquired.resize(5);
    grant_player.culture.acquired[4] = true;
    training.creation = &f.live;
    training.has_civic = [](Id) -> bool { throw std::runtime_error("live civic query was overridden"); };
    training.has_tech = [](Id) -> bool { throw std::runtime_error("live technology query was overridden"); };
    Test::EffectCatalog catalog{f.game};
    Test::GrantAmountFixture owner{f};
    init::UnitManager manager{player, training, f.pool};
    player.unit_manager = &manager;
    using namespace GameCore::Definitions;
    Test::AddEffectDefinition(GetCivicDefinitions(), &GameCore::Definition::Civic::SetCivicType, "C4", 4);
    Test::AddEffectDefinition(GetCivicDefinitions(), &GameCore::Definition::Civic::SetCivicType, "C11", 11);
    Test::AddEffectDefinition(GetTechnologyDefinitions(), &GameCore::Definition::Technology::SetTechnologyType, "T6", 6);
    Test::AddEffectDefinition(GetTechnologyDefinitions(), &GameCore::Definition::Technology::SetTechnologyType, "T7", 7);
    using Unlock = GameEffects::Effects::AdjustCorpsArmyPrereq;
    auto unlock = Test::CreateAmount<Unlock>(owner, nullptr);
    check(unlock->Apply(owner.recipient, 0) && training.CanFormMilitaryFormation(2, 1), "empty land unlock");
    owner.definition->arguments = {{"CivicType", "C4"}, {"TechnologyType", "T6"}};
    unlock = GameEffects::Factories::EffectFactory<Unlock>().Create(owner.params);
    check(unlock && unlock->Apply(owner.recipient, 0) && !training.CanFormMilitaryFormation(2, 1) &&
          training.CanFormMilitaryFormation(0, 1), "land corps restricted");
    grant_player.techs.acquired[6] = true;
    unlock = Test::CreateAmount<Unlock>(owner, "T7", "TechnologyType");
    check(training.CanFormMilitaryFormation(2, 1) && unlock->Apply(owner.recipient, 0) &&
          costs.GetCorpsArmyUnlockCivic(true, true) == 4 &&
          !training.CanFormMilitaryFormation(2, 1), "unspecified prerequisite retained");
    owner.definition->arguments = {{"Corps", "false"}, {"Domain", "unknown"}, {"CivicType", "C11"}};
    unlock = GameEffects::Factories::EffectFactory<Unlock>().Create(owner.params);
    check(unlock && unlock->Apply(owner.recipient, 0) && !unlock->Remove(owner.recipient, 0) &&
          !unlock->SupportsRemove() && costs.GetCorpsArmyUnlockCivic(false, false) == 11,
          "other domains target naval slot");

    check(NameToMilitaryFormationType(GameCore::Utilities::MakeHash("STANDARD_MILITARY_FORMATION")) == 0 &&
          NameToMilitaryFormationType(GameCore::Utilities::MakeHash("CORPS_MILITARY_FORMATION")) == 1 &&
          NameToMilitaryFormationType(GameCore::Utilities::MakeHash("ARMY_MILITARY_FORMATION")) == 2 &&
          NameToMilitaryFormationType(0) == -1, "formation hashes");
    Test::UnitAmountFixture live{f.cities, unit};
    live.effects.units()->training = &f.live;
    using Formation = GameEffects::Effects::AdjustUnitMilitaryFormation;
    auto formation = Test::CreateAmount<Formation>(live, nullptr);
    using Strength = GameEffects::Effects::AdjustCorpsArmyModifiedStrength;
    auto strength = Test::CreateAmount<Strength>(owner, nullptr);
    check(!static_cast<Formation&>(*formation).Apply(nullptr) &&
          strength->Apply(owner.recipient, 0) && !player.GetModifiedArmyCorpsStrength(true, true),
          "formation defaults and missing unit");
    f.live.formation_report = [&](Hash event, const Unit& subject) {
        check(event == 0x577efb25 && &subject == &unit && subject.health.GetCombat() == 30,
              "formation report on live subject");
        f.trace += "report ";
    };
    f.live.formation_signal = [&](const Unit&) { f.trace += "signal "; };
    formation = Test::CreateAmount<Formation>(live, "CORPS_MILITARY_FORMATION", "MilitaryFormationType");
    check(formation->Apply(live.subject, 1) && !formation->Remove(live.subject, 1) &&
          !formation->SupportsRemove() && unit.military_formation == 1 &&
          f.trace == "report signal ", "permanent corps");
    strength = Test::CreateAmount<Strength>(owner, "3.00390625");
    check(strength->Apply(owner.recipient, 0) &&
          unit.health.GetCombat() == 33 && strength->Remove(owner.recipient, 0) && unit.health.GetCombat() == 30,
          "formation combat refresh");
    owner.definition->arguments = {{"Corps", "false"}, {"Domain", "DOMAIN_SEA"}, {"Amount", "-0.00390625"}};
    strength = GameEffects::Factories::EffectFactory<Strength>().Create(owner.params);
    check(strength && strength->Apply(owner.recipient, 0) &&
          player.GetModifiedArmyCorpsStrength(false, false) == -1 && strength->Remove(owner.recipient, 0) &&
          !player.GetModifiedArmyCorpsStrength(false, false), "naval army adjustment");
    formation = Test::CreateAmount<Formation>(live, nullptr);
    check(formation->Apply(live.subject, 2) && unit.military_formation == -1 &&
          unit.health.GetCombat() == 20, "default resets rank");
    player.unit_manager = nullptr;
    f.unchanged_rng();
}

void religion_and_owner() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(barbarians, apostle, center);
    Test::UnitAmountFixture live{f.cities, unit};
    using Charges = GameEffects::Effects::AdjustUnitNWDeferredCharges;
    auto charges = Test::CreateAmount<Charges>(live, nullptr);
    check(charges->Apply(live.subject, 0) && !unit.GetReligion().GetNWDeferredCharges(), "default amount");
    charges = Test::CreateAmount<Charges>(live, "-1.00390625");
    check(&unit.EditReligion() == &unit.GetReligion() && charges->Apply(live.subject, 0) &&
          unit.GetReligion().GetNWDeferredCharges() == -2 && charges->Remove(live.subject, 0) &&
          !unit.GetReligion().GetNWDeferredCharges(), "deferred charges stay signed");
    using Relic = GameEffects::Effects::AdjustUnitRelicUponDeath;
    auto relic = Test::CreateAmount<Relic>(live, "RELIC_SOURCE_GOVERNOR", "RelicSource");
    unit.religion.SetRelicUponDeath(Relics::martyred_apostle);
    check(relic->Apply(live.subject, 1) && Hash(unit.religion.IsRelicUponDeath()) == Relics::governor &&
          relic->Remove(live.subject, 1) && unit.religion.IsRelicUponDeath() == -1, "removal clears the source");
    unit.religion.SetRelicUponDeath(Relics::martyred_apostle);
    relic = Test::CreateAmount<Relic>(live, nullptr);
    check(relic->Apply(live.subject, 2) && unit.religion.IsRelicUponDeath() == -1, "empty source");
    live.effects.units()->ownership = &f.transfer;
    GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitOwner> factory;
    check(!factory.Create(live.params), "owner lacks player interface");
    f.game.players[0].id = 0;
    live.params.Owner = live.objects.MakeObject(&f.game.players[0]);
    const auto refs = live.params.Owner.use_count();
    auto transfer = factory.Create(live.params);
    check(transfer && live.params.Owner.use_count() == refs && !transfer->Apply({}, 3), "only player ID retained");
    live.params.Owner.reset();
    Unit* acquired = nullptr;
    f.transfer.unit_signal = [&](Unit& next) { acquired = &next; };
    check(transfer->Apply(live.subject, 3) && unit.operations.IsDelayedDeath() && acquired &&
          !acquired->levied && acquired->GetOwner() == 0 && acquired->GetLocation() == center &&
          !transfer->SupportsRemove() && !transfer->Remove(live.subject, 3), "permanent ownership replacement");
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
    check(!manager.AddAbilityCount(unit, -1) && !manager.AddAbilityCount(unit, 0),
          "invalid and incompatible ability");
    auto& veteran = unit.veteran;
    check(manager.AddAbilityCount(unit, 1) && manager.AddAbilityCount(unit, 1) &&
          veteran.abilities[1] == 2 && manager.RemoveAbilityCount(unit, 1) && veteran.HasAbility(1) &&
          manager.RemoveAbilityCount(unit, 1) && !veteran.HasAbility(1), "stacked ability counts");

    UnitOperations::Definitions rows({{ops::move_to_hash}, {ops::skip_hash}});
    auto& disabled = unit.disabled_operations.emplace(rows, std::vector<bool>{false, false});
    ops::Context context{};
    context.skip_id = 1;
    context.disabled_operations = &disabled;
    context.turn_active = context.tactical_commands = context.has_plot = true;
    GameCore::Unit::Operations::Manager orders{f.moving(unit), unit.operations, nullptr, context, f};
    Test::DefinitionContext catalog{f.game};
    auto& repo = *(catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>());
    auto& definitions = const_cast<GameCore::Definition::UnitOperationCollection&>(repo.GetUnitOperationDefinitions());
    auto operation = std::make_unique<GameCore::Definition::UnitOperation>();
    operation->SetOperationType("UNITOPERATION_SKIP");
    operation->SetCollectionIndex(1);
    definitions.push_back(std::move(operation));
    Test::UnitAmountFixture live{f.cities, unit};
    using Change = GameEffects::Effects::ChangeUnitOperationAvailable;
    auto change = Test::CreateAmount<Change>(live, nullptr);
    check(change->Apply(live.subject, 1) && orders.CanStart(), "unknown index ignored");
    change = Test::CreateAmount<Change>(live, "UNITOPERATION_SKIP", "OperationType");
    check(change->Apply(live.subject, 2) && !orders.CanStart() && !disabled.IsOperationDisabled(0) &&
          change->Remove(live.subject, 2) && orders.CanStart(), "operation admission reads effect");
    live.definition->arguments = {{"OperationType", "UNITOPERATION_SKIP"}, {"Available", "true"}};
    change = GameEffects::Factories::EffectFactory<Change>().Create(live.params);
    check(change && change->Apply(live.subject, 3) && orders.CanStart() &&
          change->Remove(live.subject, 3) && !orders.CanStart(), "removal writes the inverse without saving state");
    f.unchanged_rng();
}

} // namespace

int main() {
    experience();
    formations();
    religion_and_owner();
    ability_and_operation();
}

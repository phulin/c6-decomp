#include "c6/unit_progression/unit_progression.hpp"

#include "c6/relics/relics.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/unit_upgrade/unit_upgrade.hpp"
#include "unit_owner_fixture.hpp"

namespace {
using namespace owner_tests;
using namespace c6::unit_progression;

void experience() {
    Fixture f;
    f.grants.experience = f.transfer.experience;
    auto& type = f.grants.types[warrior];
    check(GetInitialLevel(type) == 1, "default initial level");
    type.initial_level = 2;
    auto& unit = *f.grants.InitUnit(1, warrior, center);
    auto& xp = EditExperience(f.grants, unit);
    check(GetInitialLevel(type) == 2 && &xp == &f.xp(unit) && xp.points == 15 && xp.can_promote,
          "initial threshold uses live experience");
    check(GetPlayer(xp, f.game) == &f.game.players[1] && EditPlayer(xp, f.game) == &f.game.players[1],
          "parent owner selects player");
    f.processor.players[1].valid = false;
    check(!GetPlayer(xp, f.game) && !EditPlayer(xp, f.game), "manager hides invalid player");

    AdjustUnitAttackExperienceModifier attack;
    AdjustUnitExperienceModifier general;
    check(attack.Initialize() && !attack.amount && general.Initialize() && !general.amount,
          "empty modifier arguments");
    check(attack.Initialize(-25 * 256 + 4) && attack.amount == -25 && attack.Apply(xp) &&
          xp.GetExperienceModifier(true, 0) == 192 && xp.GetExperienceModifier(false, 0) == 256,
          "attack percentage is conditional");
    check(general.Initialize(25 * 256 + 255) && general.Apply(xp) && xp.GetExperienceModifier(true, 0) == 256 &&
          xp.GetExperienceModifier(false, 0) == 320, "general and attack stack");
    check(attack.Remove(xp) && !xp.attacking_q8 && general.Remove(xp) && xp.general_q8 == 256,
          "remove both modifiers");
    check(general.Initialize(256) && general.Apply(xp) && xp.general_q8 == 258 &&
          general.Remove(xp) && xp.general_q8 == 255, "negative percentage is converted on removal");

    AdjustUnitExperienceLevel level;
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

void promotions() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    auto& xp = f.xp(unit);
    f.classes[warrior].random_choices = 1;
    f.promotions[1].prerequisites = {0};
    f.promotions[2].promotion_class = 42;
    f.pool.selections = {{0, 1}, {1, 4}, {2, 3}};
    std::vector<Id> order;
    xp.promoted = [&](Id id) { order.push_back(id); };
    GrantPromotion effect;
    std::array<Id, 33> choices{};
    choices[0] = 1;
    choices[1] = 0;
    choices[2] = 2;
    choices[3] = 1;
    choices[32] = 3;
    check(effect.Initialize(choices) && effect.promotions.size() == 32 && !xp.CanEarnPromotion(0, false),
          "bounded argument list with no proposal");
    check(effect.Apply(xp) && order == std::vector<Id>{0, 1} && f.pool.selections[0].count == 2 &&
          f.pool.selections[1].count == 5 && f.pool.selections[2].count == 3,
          "ignore proposals while enforcing class, order, prerequisites and duplicates");
    check(!effect.SupportsRemove() && !effect.Remove() && unit.promotions == std::set<Id>{0, 1} &&
          effect.Initialize() && effect.promotions.empty() && effect.Apply(xp) && order.size() == 2,
          "permanent promotions and empty reinitialization");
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
    AdjustCorpsArmyPrereq unlock;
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

    check(NameToMilitaryFormationType(init::MakeHash("STANDARD_MILITARY_FORMATION")) == 0 &&
          NameToMilitaryFormationType(init::MakeHash("CORPS_MILITARY_FORMATION")) == 1 &&
          NameToMilitaryFormationType(init::MakeHash("ARMY_MILITARY_FORMATION")) == 2 &&
          NameToMilitaryFormationType(0) == -1, "formation hashes");
    AdjustUnitMilitaryFormation formation;
    AdjustCorpsArmyModifiedStrength strength;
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

void charges() {
    Fixture f;
    auto& player = f.grants.State(0);
    player.extra_build_by_type = {0, 1};
    AdjustUnitBuildCharges effect;
    check(effect.Initialize(f.grants, {}) && !effect.amount && effect.type == -1, "builder fallback missing");
    effect.AttachModifier(1);
    effect.DetachModifier(1);
    f.grants.types[apostle].hash = init::MakeHash("UNIT_BUILDER");
    GrantPlayer* target = &player;
    const auto owner = [&] { return target; };
    check(effect.Initialize(f.grants, owner, 767) && effect.type == apostle && effect.amount == 2,
          "builder definition fallback");
    effect.AttachModifier(2);
    target = nullptr;
    effect.DetachModifier(3);
    check(player.extra_build_by_type == std::vector<Id>{2, 1}, "absent player at detach");
    target = &player;
    effect.DetachModifier(4);
    check(!player.extra_build_by_type[0], "owner queried again");

    auto& builder = *f.grants.InitUnit(1, apostle, center);
    check(effect.Initialize(f.grants, owner, 512, warrior) && effect.type == warrior,
          "explicit unit index overrides fallback");
    effect.AttachModifier(5);
    check(player.extra_build_by_type[1] == 3 && !builder.build_charges && effect.Apply(builder, f, f.lifetime) &&
          builder.build_charges == 2 && !builder.operations.IsDelayedDeath(), "separate player and unit changes");
    check(effect.Remove(builder, f, f.lifetime) && builder.operations.IsDelayedDeath() &&
          f.trace == "event event death sight " && f.events.back().first == 0,
          "last charge reports before delayed death");
    effect.DetachModifier(5);
    check(player.extra_build_by_type[1] == 1, "remove player count");
    auto& fighter = *f.grants.InitUnit(0, warrior, center);
    fighter.health.embarked = true;
    check(effect.Initialize(f.grants, owner, -4 * 256) && effect.Apply(fighter, f, f.lifetime) &&
          !fighter.build_charges && !fighter.operations.IsDelayedDeath(), "combat unit survives clamped charges");
    auto& civilian = *f.grants.InitUnit(0, apostle, {4, 4});
    check(effect.Apply(civilian, f, f.lifetime) && civilian.operations.IsDelayedDeath(),
          "negative apply can also cause death");
    f.unchanged_rng();
}

void religion_and_owner() {
    Fixture f;
    auto& unit = *f.grants.InitUnit(barbarians, apostle, center);
    AdjustUnitNWDeferredCharges charges;
    check(&EditReligion(unit) == &unit.GetReligion() && charges.Initialize() && !charges.amount &&
          charges.Initialize(-257) && charges.Apply(unit) && unit.GetReligion().GetNWDeferredCharges() == -2 &&
          charges.Remove(unit) && unit.GetReligion().GetNWDeferredCharges() == 0, "deferred charges stay signed");
    AdjustUnitRelicUponDeath relic;
    unit.religion.SetRelicUponDeath(relics::martyred_apostle);
    check(relic.Initialize("RELIC_SOURCE_GOVERNOR") && relic.Apply(unit) &&
          Hash(unit.religion.IsRelicUponDeath()) == relics::governor && relic.Remove(unit) &&
          unit.religion.IsRelicUponDeath() == -1, "removal clears the source");
    check(relic.Initialize() && relic.source == -1, "empty source");
    AdjustUnitOwner transfer;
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
    unit_upgrade::Manager manager{f.lifetime, training, f.live, climate, f, f, f.transfer.experience};
    manager.abilities = {{}, {.all_combat_units = true}};
    GrantAbility ability;
    check(ability.Initialize() && ability.ability == -1 && ability.Apply(unit, manager) &&
          ability.Remove(unit, manager) && unit.veteran.abilities.empty(), "missing ability still reports success");
    check(ability.Initialize(0) && ability.Apply(unit, manager) && !unit.veteran.HasAbility(0),
          "ability incompatibility ignored by effect");
    auto& veteran = unit.veteran;
    check(ability.Initialize(1) && ability.Apply(unit, manager) && ability.Apply(unit, manager) &&
          veteran.abilities[1] == 2 && ability.Remove(unit, manager) && veteran.HasAbility(1) &&
          ability.Remove(unit, manager) && !veteran.HasAbility(1), "stacked ability counts");

    unit_operations::Definitions rows({{ops::move_to_hash}, {ops::skip_hash}});
    unit_operations::Disabled disabled{rows, {false, false}};
    ops::Context context{};
    context.skip_id = 1;
    context.disabled_operations = &disabled;
    context.turn_active = context.tactical_commands = context.has_plot = true;
    ops::Manager orders{f.moving(unit), unit.operations, nullptr, context, f};
    ChangeUnitOperationAvailable change;
    check(change.Initialize() && change.operation == -1 && !change.available && change.Apply(disabled) &&
          orders.CanStart(), "unknown index ignored");
    check(change.Initialize(1) && change.Apply(disabled) && !orders.CanStart() &&
          !disabled.IsOperationDisabled(0) && change.Remove(disabled) && orders.CanStart(),
          "operation admission reads effect");
    check(change.Initialize(1, true) && change.Apply(disabled) && orders.CanStart() &&
          change.Remove(disabled) && !orders.CanStart(), "removal writes the inverse without saving state");
    f.unchanged_rng();
}

void grant_unit() {
    Fixture f;
    auto& player = f.grants.State(0);
    f.stats.player = &player;
    f.grants.experience = f.transfer.experience;
    auto& source = *f.grants.InitUnit(0, apostle, center);
    GrantUnitWithExperience grant;
    check(grant.Initialize() && grant.type == -1 && !grant.unique_override && !grant.experience &&
          grant.Apply(source, f.live) && player.units.size() == 1, "invalid type still succeeds");
    player.build_units[apostle] = -1;
    check(grant.Initialize(-1, apostle, true) && grant.Apply(source, f.live) && player.units.size() == 1,
          "missing unique replacement does not fall back");
    player.build_units[apostle] = warrior;
    Unit unplaced{0, apostle, 12345};
    unplaced.operations.location = init::invalid;
    check(grant.Apply(unplaced, f.live) && player.units.size() == 1, "invalid plot skips grant");

    Unit* created = nullptr;
    f.grants.dispatch = [&](init::GrantStep step, Id, Unit* unit, Id) {
        if (step == init::GrantStep::game_unit) f.xp(*unit).points = 4;
    };
    f.live.created = [&](Unit& unit, Hash city) {
        check(city == init::none && unit.owner == source.owner && &source != &unit &&
              f.stats.GetNumUnitsConstructed(unit.type) == 0, "unit signal before stats with no city");
        created = &unit;
    };
    check(grant.Initialize(3 * 256 + 1, apostle) && grant.Apply(source, f.live) && created &&
          created->type == apostle && f.xp(*created).points == 7 &&
          f.stats.GetNumUnitsConstructed(apostle) == 1, "positive experience adds to existing XP");
    f.unchanged_rng();
    f.classes[warrior].random_choices = 1;
    f.pool.selections = {{0, 4}, {1, 1}, {2, 3}};
    created = nullptr;
    f.live.created = [&](Unit& unit, Hash city) {
        check(city == init::none && unit.type == warrior && f.xp(unit).points == 15 &&
              f.xp(unit).can_promote && f.xp(unit).notify_needed && f.pool.IsProposedPromotion(unit.id, 1) &&
              f.stats.GetNumUnitsConstructed(warrior) == 0, "fill to next level before signal");
        created = &unit;
    };
    check(grant.Initialize(-1, apostle, true) && grant.experience == -1 && grant.Apply(source, f.live) &&
          created && f.stats.GetNumUnitsConstructed(warrior) == 1 && player.max_melee == 20 &&
          !grant.SupportsRemove() && !grant.Remove() && player.units.size() == 3 && !f.xp(source).points,
          "unique unit construction and permanent result");
    check(f.gameplay.GetCallCount() == 3 && f.gameplay.GetSeed() == 1668141782 &&
          !f.map_rng.GetCallCount() && f.map_rng.GetSeed() == 321, "only promotion choices consume RNG");
}
} // namespace

int main() {
    experience();
    promotions();
    formations();
    charges();
    religion_and_owner();
    ability_and_operation();
    grant_unit();
}

// XP2 test 0x23a4190 AdjustCorpsArmyModifiedStrength::GetTypeName
// XP2 test 0x23a41a0 AdjustCorpsArmyModifiedStrength::GetTypeInfo
// XP2 test 0x2435cf0 AdjustCorpsArmyModifiedStrength::~AdjustCorpsArmyModifiedStrength
// XP2 test 0x257fe30 AdjustCorpsArmyModifiedStrength::AdjustCorpsArmyModifiedStrength

// XP2 test 0x2349bb0 AdjustCorpsArmyPrereq::GetTypeName
// XP2 test 0x2349bc0 AdjustCorpsArmyPrereq::GetTypeInfo
// XP2 test 0x24317d0 AdjustCorpsArmyPrereq::~AdjustCorpsArmyPrereq
// XP2 test 0x247fda0 AdjustCorpsArmyPrereq::AdjustCorpsArmyPrereq

// XP2 test 0x23553f0 AdjustUnitAttackExperienceModifier::GetTypeName
// XP2 test 0x2355400 AdjustUnitAttackExperienceModifier::GetTypeInfo
// XP2 test 0x2432bb0 AdjustUnitAttackExperienceModifier::~AdjustUnitAttackExperienceModifier
// XP2 test 0x24b0be0 AdjustUnitAttackExperienceModifier::AdjustUnitAttackExperienceModifier

// XP2 test 0x2355890 AdjustUnitBuildCharges::GetTypeName
// XP2 test 0x23558a0 AdjustUnitBuildCharges::GetTypeInfo
// XP2 test 0x2432c10 AdjustUnitBuildCharges::~AdjustUnitBuildCharges
// XP2 test 0x2432c40 AdjustUnitBuildCharges::~AdjustUnitBuildCharges
// XP2 test 0x24b1c00 AdjustUnitBuildCharges::AdjustUnitBuildCharges

// XP2 test 0x2357490 AdjustUnitExperienceLevel::GetTypeName
// XP2 test 0x23574a0 AdjustUnitExperienceLevel::GetTypeInfo
// XP2 test 0x2432f30 AdjustUnitExperienceLevel::~AdjustUnitExperienceLevel
// XP2 test 0x24b8250 AdjustUnitExperienceLevel::AdjustUnitExperienceLevel

// XP2 test 0x23575a0 AdjustUnitExperienceModifier::GetTypeName
// XP2 test 0x23575b0 AdjustUnitExperienceModifier::GetTypeInfo
// XP2 test 0x2432f50 AdjustUnitExperienceModifier::~AdjustUnitExperienceModifier
// XP2 test 0x24b87b0 AdjustUnitExperienceModifier::AdjustUnitExperienceModifier

// XP2 test 0x23596e0 AdjustUnitMilitaryFormation::GetTypeName
// XP2 test 0x23596f0 AdjustUnitMilitaryFormation::GetTypeInfo
// XP2 test 0x24332f0 AdjustUnitMilitaryFormation::~AdjustUnitMilitaryFormation
// XP2 test 0x24c1380 AdjustUnitMilitaryFormation::AdjustUnitMilitaryFormation

// XP2 test 0x2359a70 AdjustUnitNWDeferredCharges::GetTypeName
// XP2 test 0x2359a80 AdjustUnitNWDeferredCharges::GetTypeInfo
// XP2 test 0x2433370 AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges
// XP2 test 0x24333a0 AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges
// XP2 test 0x24c2900 AdjustUnitNWDeferredCharges::AdjustUnitNWDeferredCharges

// XP2 test 0x2359ec0 AdjustUnitOwner::GetTypeName
// XP2 test 0x2359ed0 AdjustUnitOwner::GetTypeInfo
// XP2 test 0x2433470 AdjustUnitOwner::~AdjustUnitOwner
// XP2 test 0x24c43e0 AdjustUnitOwner::AdjustUnitOwner

// XP2 test 0x235afa0 AdjustUnitRelicUponDeath::GetTypeName
// XP2 test 0x235afb0 AdjustUnitRelicUponDeath::GetTypeInfo
// XP2 test 0x2433620 AdjustUnitRelicUponDeath::~AdjustUnitRelicUponDeath
// XP2 test 0x24c7570 AdjustUnitRelicUponDeath::AdjustUnitRelicUponDeath

// XP2 test 0x23d97e0 ChangeUnitOperationAvailable::GetTypeName
// XP2 test 0x23d97f0 ChangeUnitOperationAvailable::GetTypeInfo
// XP2 test 0x2438830 ChangeUnitOperationAvailable::~ChangeUnitOperationAvailable
// XP2 test 0x2617ef0 ChangeUnitOperationAvailable::ChangeUnitOperationAvailable

// XP2 test 0x2369910 GrantAbility::GetTypeName
// XP2 test 0x2369920 GrantAbility::GetTypeInfo
// XP2 test 0x2434330 GrantAbility::~GrantAbility
// XP2 test 0x24e19a0 GrantAbility::GrantAbility

// XP2 test 0x236c770 GrantPromotion::GetTypeName
// XP2 test 0x236c780 GrantPromotion::GetTypeInfo
// XP2 test 0x2434790 GrantPromotion::~GrantPromotion
// XP2 test 0x24347c0 GrantPromotion::~GrantPromotion
// XP2 test 0x24ecd10 GrantPromotion::GrantPromotion

// XP2 test 0x236e8b0 GrantUnitWithExperience::GetTypeName
// XP2 test 0x236e8c0 GrantUnitWithExperience::GetTypeInfo
// XP2 test 0x2434a10 GrantUnitWithExperience::~GrantUnitWithExperience
// XP2 test 0x24f1ff0 GrantUnitWithExperience::GrantUnitWithExperience

#include "GameEffects/Effects/UnitProgression.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "UnitOwnerFixture.hpp"

namespace {
using namespace owner_tests;
using namespace Simulation::UnitProgression;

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
    GameEffects::Effects::GrantPromotion effect;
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

void charges() {
    Fixture f;
    auto& player = f.grants.State(0);
    player.extra_build_by_type = {0, 1};
    GameEffects::Effects::AdjustUnitBuildCharges effect;
    check(effect.Initialize(f.grants, {}) && !effect.amount && effect.type == -1, "builder fallback missing");
    effect.AttachModifier(1);
    effect.DetachModifier(1);
    f.grants.types[apostle].hash = GameCore::Utilities::MakeHash("UNIT_BUILDER");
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

void grant_unit() {
    Fixture f;
    auto& player = f.grants.State(0);
    f.stats.player = &player;
    f.grants.experience = f.transfer.experience;
    auto& source = *f.grants.InitUnit(0, apostle, center);
    GameEffects::Effects::GrantUnitWithExperience grant;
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
    promotions();
    charges();
    grant_unit();
}

// XP2 test 0x257fe30 AdjustCorpsArmyModifiedStrength::AdjustCorpsArmyModifiedStrength

// XP2 test 0x247fda0 AdjustCorpsArmyPrereq::AdjustCorpsArmyPrereq

// XP2 test 0x24b0be0 AdjustUnitAttackExperienceModifier::AdjustUnitAttackExperienceModifier

// XP2 test 0x24b1c00 AdjustUnitBuildCharges::AdjustUnitBuildCharges

// XP2 test 0x24b8250 AdjustUnitExperienceLevel::AdjustUnitExperienceLevel

// XP2 test 0x24b87b0 AdjustUnitExperienceModifier::AdjustUnitExperienceModifier

// XP2 test 0x24c1380 AdjustUnitMilitaryFormation::AdjustUnitMilitaryFormation

// XP2 test 0x24c2900 AdjustUnitNWDeferredCharges::AdjustUnitNWDeferredCharges

// XP2 test 0x24c43e0 AdjustUnitOwner::AdjustUnitOwner

// XP2 test 0x24c7570 AdjustUnitRelicUponDeath::AdjustUnitRelicUponDeath

// XP2 test 0x2617ef0 ChangeUnitOperationAvailable::ChangeUnitOperationAvailable

// XP2 test 0x24e19a0 GrantAbility::GrantAbility

// XP2 test 0x24ecd10 GrantPromotion::GrantPromotion

// XP2 test 0x24f1ff0 GrantUnitWithExperience::GrantUnitWithExperience

// XP2 test 0x24c5f50 AdjustUnitPromoteNoFinishMoves::AdjustUnitPromoteNoFinishMoves

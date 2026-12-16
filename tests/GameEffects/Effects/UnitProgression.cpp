#include "EffectDefinition.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameEffects/Effects/UnitProgression.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "UnitOwnerFixture.hpp"
#include "UnitAmountEffectFixture.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Definition/Unit.hpp"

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
    f.grants.experience = f.transfer.experience;
    Test::EffectCatalog catalog{f.game};
    Test::UnitAmountFixture live{f.cities, unit};
    for (unsigned i = 0; i < 4; ++i)
        Test::AddEffectDefinition(GameCore::Definitions::GetUnitPromotionDefinitions(),
                                  &GameCore::Definition::UnitPromotion::SetUnitPromotionType,
                                  ("PROMO_" + std::to_string(i)).c_str(), i);
    std::string choices = "PROMO_1, PROMO_0, PROMO_2, PROMO_1";
    for (int i = 4; i < 32; ++i) choices += ",PROMO_0";
    choices += ",PROMO_3";
    auto effect = Test::CreateAmount<GameEffects::Effects::GrantPromotion>(live, choices.c_str(), "PromotionType");
    check(!xp.CanEarnPromotion(GameCore::UnitPromotionTypes{0}, false), "bounded argument list with no proposal");
    check(effect->Apply(live.subject, 1) && order == std::vector<Id>{0, 1} && f.pool.selections[0].count == 2 &&
          f.pool.selections[1].count == 5 && f.pool.selections[2].count == 3,
          "ignore proposals while enforcing class, order, prerequisites and duplicates");
    live.definition->arguments.clear();
    check(!effect->SupportsRemove() && !effect->Remove(live.subject, 1) && unit.promotions == std::set<Id>{0, 1} &&
          effect->Initialize(live.params) && effect->Apply(live.subject, 2) && order.size() == 2,
          "permanent promotions and empty reinitialization");
    f.unchanged_rng();
}

void charges() {
    Fixture f;
    auto& player = f.grants.State(0);
    player.extra_build_by_type = {0, 1};
    auto& builder = *f.grants.InitUnit(1, apostle, center);
    Test::GrantAmountFixture owner{f};
    Test::UnitAmountFixture live{f.cities, builder};
    Test::EffectCatalog catalog{f.game};
    using Charges = GameEffects::Effects::AdjustUnitBuildCharges;
    auto effect = Test::CreateAmount<Charges>(live, nullptr);
    effect->AttachModifier(1);
    effect->DetachModifier(1);
    check(!effect->Apply(live.subject, 1) && !builder.build_charges, "unbound reports reject mutation");
    live.effects.units()->unit_reports = &f;
    live.effects.units()->lifetime = &f.lifetime;
    const auto& definitions = GameCore::Definitions::GetUnitDefinitions();
    Test::AddEffectDefinition(definitions, &GameCore::Definition::Unit::SetUnitType, "UNIT_BUILDER", apostle);
    Test::AddEffectDefinition(definitions, &GameCore::Definition::Unit::SetUnitType, "UNIT_WARRIOR", warrior);
    live.params.Owner = owner.recipient;
    const auto refs = owner.recipient.use_count();
    effect = Test::CreateAmount<Charges>(live, "2.99609375");
    check(owner.recipient.use_count() == refs + 1, "retain modifier owner");
    effect->AttachModifier(2);
    f.processor.players[0].valid = false;
    effect->DetachModifier(3);
    check(player.extra_build_by_type == std::vector<Id>{2, 1}, "builder fallback and absent player at detach");
    f.processor.players[0].valid = true;
    effect->DetachModifier(4);
    check(!player.extra_build_by_type[0], "owner queried again");
    live.definition->arguments = {{"Amount", "2"}, {"UnitType", "UNIT_WARRIOR"}};
    effect = GameEffects::Factories::EffectFactory<Charges>().Create(live.params);
    effect->AttachModifier(5);
    check(player.extra_build_by_type[1] == 3 && !builder.build_charges && effect->Apply(live.subject, 5) &&
          builder.build_charges == 2 && !builder.operations.IsDelayedDeath(), "separate player and unit changes");
    check(effect->Remove(live.subject, 5) && builder.operations.IsDelayedDeath() &&
          f.trace == "event event death sight " && f.events.back().first == 0,
          "last charge reports before delayed death");
    effect->DetachModifier(5);
    effect.reset();
    check(player.extra_build_by_type[1] == 1 && owner.recipient.use_count() == refs, "remove count and release owner");
    auto& fighter = *f.grants.InitUnit(0, warrior, center);
    fighter.health.embarked = true;
    effect = Test::CreateAmount<Charges>(live, "-4");
    check(effect->Apply(live.objects.MakeObject(&fighter, 0, 0), 6) &&
          !fighter.build_charges && !fighter.operations.IsDelayedDeath(), "combat unit survives clamped charges");
    auto& civilian = *f.grants.InitUnit(0, apostle, {4, 4});
    check(effect->Apply(live.objects.MakeObject(&civilian, 0, 0), 7) && civilian.operations.IsDelayedDeath(),
          "negative apply can also cause death");
    f.unchanged_rng();
}

void promotion_moves() {
    Fixture f;
    f.grants.experience = f.transfer.experience;
    auto& unit = *f.grants.InitUnit(0, warrior, center);
    auto& xp = unit.EditExperience();
    Test::UnitAmountFixture live{f.cities, unit};
    using Product = GameEffects::Effects::AdjustUnitPromoteNoFinishMoves;
    auto effect = Test::CreateAmount<Product>(live, nullptr);
    xp.no_finish_moves = -1;
    check(effect->SupportsRemove() && effect->Apply(live.subject, 1) && !xp.no_finish_moves,
          "missing NoFinishMoves passes a negative increment");
    effect = Test::CreateAmount<Product>(live, "true", "NoFinishMoves");
    check(effect->Apply(live.subject, 2) && xp.no_finish_moves == 1 &&
          effect->Remove(live.subject, 2) && xp.no_finish_moves == 2, "XP2 increments even on removal");
    f.unchanged_rng();
}

void grant_unit() {
    Fixture f;
    auto& player = f.grants.State(0);
    f.stats.player = &player;
    f.grants.experience = f.transfer.experience;
    auto& source = *f.grants.InitUnit(0, apostle, center);
    Test::DefinitionContext catalog{f.game};
    auto& repo = *(catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>());
    auto& definitions = const_cast<GameCore::Definition::UnitCollection&>(repo.GetUnitDefinitions());
    auto row = std::make_unique<GameCore::Definition::Unit>();
    row->SetUnitType("UNIT_APOSTLE");
    row->SetCollectionIndex(apostle);
    definitions.push_back(std::move(row));
    Test::UnitAmountFixture live{f.cities, source};
    player.statistics = &f.stats;
    using Grant = GameEffects::Effects::GrantUnitWithExperience;
    auto grant = Test::CreateAmount<Grant>(live, nullptr);
    check(grant->Apply(live.subject, 1) && player.units.size() == 1, "invalid type still succeeds");
    player.build_units[apostle] = -1;
    auto make = [&](const char* xp, bool unique) {
        live.definition->arguments = {{"UnitType", "UNIT_APOSTLE"}, {"Experience", xp}};
        if (unique) live.definition->arguments.push_back({"UniqueOverride", "true"});
        return GameEffects::Factories::EffectFactory<Grant>().Create(live.params);
    };
    grant = make("-0.00390625", true);
    check(grant && grant->Apply(live.subject, 2) && player.units.size() == 1,
          "missing unique replacement does not fall back");
    player.build_units[apostle] = warrior;
    Unit unplaced{0, apostle, 12345};
    unplaced.operations.location = init::invalid;
    unplaced.roster = source.roster;
    check(static_cast<Grant&>(*grant).Apply(&unplaced) && player.units.size() == 1, "invalid plot skips grant");

    Unit* created = nullptr;
    int signals = 0;
    auto listener = f.game.GetSignals().unit_created.SubscribeHandle([&](auto* unit, const auto* city) {
        check(unit && !city && unit->owner == source.owner && &source != unit &&
              f.stats.GetNumUnitsConstructed(unit->type) == 0, "unit signal before stats with no city");
        if (++signals % 2) {
            check(!unit->GetLocation().IsValid(), "initial creation before placement");
            f.xp(*unit).points = 4;
            return;
        }
        check(unit->GetLocation().IsValid(), "grant reports after placement");
        if (unit->type == warrior) {
            check(f.xp(*unit).points == 15 && f.xp(*unit).can_promote && f.xp(*unit).notify_needed &&
                  f.pool.IsProposedPromotion(unit->id, 1), "fill to next level before signal");
        } else check(f.xp(*unit).points == 7, "grant experience before signal");
        created = unit;
    });
    grant = make("3.00390625", false);
    check(grant && grant->Apply(live.subject, 3) && created &&
          created->type == apostle && f.xp(*created).points == 7 &&
          f.stats.GetNumUnitsConstructed(apostle) == 1, "positive experience adds to existing XP");
    f.unchanged_rng();
    f.classes[warrior].random_choices = 1;
    f.pool.selections = {{0, 4}, {1, 1}, {2, 3}};
    created = nullptr;
    grant = make("-0.00390625", true);
    check(grant && grant->Apply(live.subject, 4) &&
          signals == 4 && created && created->type == warrior && f.stats.GetNumUnitsConstructed(warrior) == 1 && player.max_melee == 20 &&
          !grant->SupportsRemove() && !grant->Remove(live.subject, 4) && player.units.size() == 3 && !f.xp(source).points,
          "unique unit construction and permanent result");
    check(f.gameplay.GetCallCount() == 3 && f.gameplay.GetSeed() == 1668141782 &&
          !f.map_rng.GetCallCount() && f.map_rng.GetSeed() == 321, "only promotion choices consume RNG");
}

} // namespace

int main() {
    promotions();
    charges();
    grant_unit();
    promotion_moves();
}

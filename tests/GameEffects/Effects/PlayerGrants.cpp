#include "EffectDefinition.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueueNode.hpp"
#include "GameCore/City/ProductionItem.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "CityProductionFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::PlayerEffects;
using List = std::vector<Id>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

void queue_removal() {
    GameCore::Player::Instance player;
    Grants grants{player};
    GameCore::City::BuildQueue q;
    const GameCore::City::BuildQueueNode project{{ProductionKind::project, 1}}, unit{{ProductionKind::unit, 1}};
    q.entries = {project, unit, project, project};
    q.projects_q8 = {17, 44};
    List trace;
    q.effects.new_front[0] = [&] { trace.push_back(8); return true; };
    q.effects.report_removed = [&](Id index) { trace.push_back(index); };
    q.effects.report = [&](QueueChange change) { trace.push_back(change == QueueChange::cleared ? 5 : 6); };
    q.effects.choose_production = [&] { trace.push_back(7); };
    grants.report_order = [&](GameCore::City::BuildQueue& source, Id order, Id item) {
        check(&source == &q && order == 3 && item == -1, "removed project report");
        trace.push_back(9);
    };
    check(grants.JustRemoveProject(q, 1) && q.entries == std::vector{unit} &&
          q.projects_q8 == List{17, 0} && q.pending_front && trace == List{9,0,9,1,9,1},
          "restart after removal, discard project progress and defer next front");
    check(!grants.RemoveProject(q, 0) && q.projects_q8[0] == 0 && q.pending_front,
          "no order match leaves pending front alone");
    q.entries.insert(q.entries.begin(), project);
    check(grants.RemoveProject(q, 1) && !q.pending_front && trace == List{9,0,9,1,9,1,9,0,8,6},
          "new front after all matches removed");
    trace.clear();
    q.entries = {project};
    check(grants.RemoveProject(q, 1) && q.entries.empty() && trace == List{9,5,7},
          "cleared and production choice order");
    q.entries = {project};
    q.effects.delayed_death = true;
    trace.clear();
    check(grants.JustRemoveProject(q, 1) && trace.empty() &&
          !grants.JustRemoveProject(q, -1), "delayed death suppresses all removal reports");
}

void projects() {
    GameCore::Player::Instance player;
    player.city_order = {8, 3};
    player.allowed_projects.resize(2);
    Grants grants{player};
    GameCore::City::BuildQueue a, b;
    List calls;
    grants.city = [&](Id city) -> GameCore::City::BuildQueue& {
        calls.push_back(city);
        return city == 8 ? a : b;
    };
    std::vector<ProjectDefinition> types(2);
    types[1].unlocks_from_effect = true;
    ProjectStats stats{{0, 0}};
    ProjectProduction work{types, stats};
    grants.Bind(work);
    a.effects.projects = &work;
    a.projects_q8 = {0, 25};
    b.projects_q8 = {0, 36};
    a.entries = {{{ProductionKind::project, 1}}};
    check(!a.CanAdvance(1, false, false, nullptr), "locked project");
    grants.AddSpecialAllowedProject(1);
    check(a.CanAdvance(1, false, false, nullptr), "grant feeds project eligibility");
    grants.AddSpecialAllowedProject(1);
    grants.RemoveSpecialAllowedProject(1);
    check(grants.GetSpecialAllowedProject(1) && calls.empty() && a.entries.size() == 1,
          "stacked grant remains");
    grants.RemoveSpecialAllowedProject(1);
    check(!grants.GetSpecialAllowedProject(1) && calls == List{8,3} &&
          a.entries.empty() && !a.projects_q8[1] && !b.projects_q8[1], "last grant clears all cities");
    grants.RemoveSpecialAllowedProject(1);
    check(!grants.GetSpecialAllowedProject(1) && player.allowed_projects[1] == -1 && calls.size() == 2,
          "negative count does not repeat cleanup");
    Id lookups = 0;
    grants.project_index = [&](Id raw) { check(raw == 45, "raw key"); ++lookups; return 0; };
    grants.AddSpecialAllowedProject(45);
    check(grants.GetSpecialAllowedProject(45), "index lookup");
    grants.RemoveSpecialAllowedProject(45);
    check(lookups == 4 && calls == List{8,3,8,3}, "decrement and zero check resolve separately");
}

template<class Row, class Collection>
void definitions(const Collection& collection, void (Row::*set)(const char*)) {
    auto& rows = const_cast<Collection&>(collection);
    for (const auto* name : {"OTHER", "TARGET"}) {
        auto row = std::make_unique<Row>();
        row->SetCollectionIndex(rows.size());
        (row.get()->*set)(name);
        rows.push_back(std::move(row));
    }
}

void index_products() {
    using namespace GameCore::Definitions;
    namespace def = GameCore::Definition;
    auto live = std::make_unique<Test::CityProductionFixture>();
    definitions(GetProjectDefinitions(), &def::Project::SetProjectType);
    definitions(GetDistrictDefinitions(), &def::District::SetDistrictType);
    definitions(GetImprovementDefinitions(), &def::Improvement::SetImprovementType);
    definitions(GetRandomEventDefinitions(), &def::RandomEvent::SetRandomEventType);
    definitions(GetUnitAbilityDefinitions(), &def::UnitAbility::SetUnitAbilityType);
    definitions(GetUnitPromotionClassDefinitions(), &def::UnitPromotionClass::SetPromotionClassType);
    const auto hash = GameCore::Utilities::MakeHash("TARGET");
    auto& player = live->game.players[0];
    player.id = 0;
    player.allowed_projects.resize(2);
    auto& unit = live->grants.State(0).units.try_emplace(7, 0, 0, 7).first->second;
    unit.roster = &live->grants;
    unit.veteran.abilities.resize(2);
    live->grants.types.resize(1);
    live->grants.abilities = {{}, {.all_units = true}};
    live->game.game_attached = true;
    std::vector<bool> signals;
    auto& game = live->game.GetSignals();
    auto earned = game.unit_ability_earned.Subscribe([&](const auto* subject, int index) {
        check(subject == &unit && index == 1, "ability earned subject");
        signals.push_back(true);
    });
    auto revoked = game.unit_ability_revoked.Subscribe([&](const auto* subject, int index) {
        check(subject == &unit && index == 1, "ability revoked subject");
        signals.push_back(false);
    });
    auto p = std::make_shared<GameEffects::Objects::Player>(live->objects, &player, 0, 0);
    auto u = live->objects.MakeObject(&unit);
    struct Product {
        const char* name;
        const char* key;
        Modifiers::Object subject;
        std::function<int()> count;
    };
    auto count = [hash](const auto& map) { return map.contains(hash) ? int(map.at(hash)) : 0; };
    const Product products[] = {
        {"EFFECT_ADD_PLAYER_PROJECT_AVAILABILITY", "ProjectType", p, [&] { return player.allowed_projects[1]; }},
        {"EFFECT_GRANT_ABILITY", "AbilityType", u, [&] { return unit.GetAbilityCount(live->grants, 1); }},
        {"EFFECT_ADJUST_CITY_ALLOWED_IMPROVEMENT", "ImprovementType", live->objects.MakeObject(&live->city),
            [&] { return std::ranges::count(live->city.plot_state.allowed_improvements, 1); }},
        {"EFFECT_DISTRICT_ADD_NAVAL_UNIT", "DistrictType", p, [&] { return std::ranges::count(player.naval_districts, GameCore::DistrictTypes{1}); }},
        {"EFFECT_ADJUST_PLAYER_RANDOM_EVENT_AVOID", "RandomEventType", p, [&] { return std::ranges::count(player.avoided_events, 1); }},
        {"EFFECT_SETTLED_FOREIGN_CONTINENT_UNIT_CLASS", "UnitPromotionClassType", p,
            [&] { return std::ranges::count(player.foreign_continent_units, GameCore::UnitPromotionClassTypes{1}); }},
        {"EFFECT_ADJUST_UNIT_BYPASS_WALLS_PROMOTION_CLASS", "PromotionClass", u, [&] { return count(unit.bypass_classes); }},
        {"EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_PROMOTION_CLASS", "PromotionClass", u,
            [&] { return count(unit.wall_attack_classes); }}
    };
    Modifiers::ModifierRegistry registry;
    for (auto& product : products)
        registry.rows.insert(registry.rows.begin(), {0, GameCore::Utilities::MakeHash(product.name), 1});
    Modifiers::RegisterEffects(registry, live->effects);
    Modifiers::RegisterEffects(registry, live->effects);
    check(registry.effects.size() == std::size(products), "one registration per product");
    for (std::size_t i = 0; i < std::size(products); ++i) {
        const auto& [name, key, subject, read] = products[i];
        const auto& factory = registry.effects[i];
        check(factory->type == GameCore::Utilities::MakeHash(name), "native registration order");
        for (const char* value : {"UNKNOWN", ""}) {
            live->definition->arguments.clear();
            if (*value) live->definition->arguments = {{key, value}};
            auto effect = factory->create(live->definition, live->owner);
            check(effect && !effect->apply(live->owner, 1) && !effect->remove(live->owner, 1) &&
                  effect->apply(subject, 1) && read() == 0, name);
            check(player.allowed_project_fallback == (i == 0) &&
                  live->city.plot_state.allowed_improvements == (i == 2 ? List{-1} : List{}) &&
                  (i == 3 ? player.naval_districts.size() == 1 && player.naval_districts[0] == GameCore::DistrictTypes{-1}
                          : player.naval_districts.empty()) && player.avoided_events.empty() &&
                  (i == 5 ? player.foreign_continent_units.size() == 1 &&
                            player.foreign_continent_units[0] == GameCore::UnitPromotionClassTypes::NO_PROMOTION_CLASS
                          : player.foreign_continent_units.empty()), "invalid definition fallback");
            check(effect->remove(subject, 1) && !read() && !player.allowed_project_fallback, name);
        }
        if (i == 0) {
            live->queue.projects_q8 = {15, 20};
            live->queue.entries = {{{ProductionKind::project, 1}}};
        }
        live->definition->arguments = {{key, "TARGET"}, {key, "OTHER"}};
        auto first = factory->create(live->definition, live->owner);
        auto second = factory->create(live->definition, live->owner);
        live->definition->arguments.clear();
        check(first && second && first->apply(subject, 1) && second->apply(subject, 2) && read() == 2 &&
              first->remove(subject, 1) && read() == 1, name);
        first.reset();
        if (i == 0) check(player.GetSpecialAllowedProject(GameCore::ProjectTypes(1)) && !live->queue.IsEmpty(),
                          "stacked project still allowed");
        if (i == 2) check(live->city.GetCityAllowedImprovement(GameCore::ImprovementTypes(1)), "city allowance");
        if (i == 4) check(player.GetAvoidedRandomEvents(GameCore::RandomEventTypes(1)), "avoided event");
        check(second->remove(subject, 2) && read() == 0, name);
        if (i == 0) check(live->queue.IsEmpty() && live->queue.projects_q8 == List{15, 0}, "last grant clears live queue");
    }
    live->definition->arguments = {{"AbilityType", "OTHER"}};
    auto incompatible = registry.effects[1]->create(live->definition, live->owner);
    check(incompatible && incompatible->apply(u, 3) && !unit.veteran.HasAbility(0) &&
          incompatible->remove(u, 3), "ability effect succeeds despite incompatible unit");
    earned();
    revoked();
    check(signals == std::vector<bool>{true, false} && unit.bypass_classes.empty() && unit.wall_attack_classes.empty() &&
          player.foreign_continent_units.empty() && player.naval_districts.empty() && player.avoided_events.empty() &&
          live->city.plot_state.allowed_improvements.empty() && live->owner.use_count() == 2, "grant teardown");
}


namespace def = GameCore::Definition;
using namespace GameCore::Definitions;
using GameCore::ImprovementTypes;
using GameCore::FeatureTypes;
using GameCore::YieldTypes;
using GameCore::PlunderTypes;
using GameCore::DistrictTypes;

void improvements() {
    Test::PlayerAmountFixture live;
    auto& player = live.game.players[0];
    const auto& definitions = GetImprovementDefinitions();
    for (int i : {1, 2, 3, 4})
        Test::AddEffectDefinition(definitions, &def::Improvement::SetImprovementType, ("I" + std::to_string(i)).c_str(), i);
    using Allow = GameEffects::Effects::AdjustPlayerValidImprovement;
    auto effect = Test::CreateAmount<Allow>(live, "I2, I3, UNKNOWN, I4, I3", "ImprovementType");
    player.AddSpecialAllowedImprovement(ImprovementTypes(3));
    check(effect->Apply(live.recipient, 0) && player.GetSpecialAllowedImprovement(ImprovementTypes(3)),
          "ordered duplicate grants");
    player.RemoveSpecialAllowedImprovement(ImprovementTypes(3));
    check(player.allowed_improvements == List{2,3,4,3}, "first matching entry removed");
    live.definition->arguments.clear();
    check(effect->Remove(live.recipient, 0) && !player.GetSpecialAllowedImprovement(ImprovementTypes(3)) &&
          player.allowed_improvements.empty() && effect->Initialize(live.params) && effect->Apply(live.recipient, 1) &&
          player.allowed_improvements.empty(), "reset grant list");
    player.hut_replacements.resize(4, -1);
    player.SetModifiedGoody(ImprovementTypes(1), ImprovementTypes(2));
    using Goody = GameEffects::Effects::AdjustImprovementGoodyHut;
    live.definition->arguments = {{"ImprovementType", "I1"}, {"GoodyHutImprovementType", "I3"}};
    auto change = GameEffects::Factories::EffectFactory<Goody>().Create(live.params);
    check(change && !change->Apply(live.owner, 0) && change->Apply(live.recipient, 0) &&
          player.GetModifiedGoody(ImprovementTypes(1)) == ImprovementTypes(3) && change->Remove(live.recipient, 0) &&
          player.hut_replacements[1] == -1, "replacement clears without restoring overwritten entry");
    player.RemoveModifiedGoody(ImprovementTypes(1));
    check(player.hut_replacements == List(4, -1), "removal idempotent");
}

void chopping() {
    Test::PlayerAmountFixture live;
    auto& player = live.game.players[0];
    Test::AddEffectDefinition(GetFeatureDefinitions(), &def::Feature::SetFeatureType, "FOREST", 2);
    Test::AddEffectDefinition(GetYieldDefinitions(), &def::Yield::SetYieldType, "SCIENCE", 3);
    using Bonus = GameEffects::Effects::AdjustPlayerAddChopYield;
    using Ban = GameEffects::Effects::AdjustPlayerBanChop;
    live.definition->arguments = {{"FeatureType", "FOREST"}, {"YieldType", "SCIENCE"}, {"Amount", "4.00390625"}};
    auto bonus = GameEffects::Factories::EffectFactory<Bonus>().Create(live.params);
    auto ban = Test::CreateAmount<Ban>(live, "FOREST", "FeatureType");
    check(bonus && bonus->SupportsRemove() && !bonus->Apply(live.owner, 0) &&
          bonus->Apply(live.recipient, 0) && player.GetChopExtraYield(2, 3) == 4 &&
          ban->SupportsRemove() && ban->Apply(live.recipient, 1) && player.IsChopBanned(2), "live harvest bonuses");
    player.AddChopFeatureBehavior(FeatureTypes(2), false, YieldTypes(6), 14);
    player.AddChopFeatureBehavior(FeatureTypes(2), true, YieldTypes(3), 22);
    player.AddChopFeatureBehavior(FeatureTypes(0), false, YieldTypes(3), 18);
    check(bonus->Remove(live.recipient, 0) && player.chop_behaviors.size() == 2 && player.IsChopBanned(2) &&
          player.GetChopExtraYield(2, 3) == 0 && player.GetChopExtraYield(2, 6) == 0,
          "equal feature and either matching ban or matching yield");
    check(ban->Remove(live.recipient, 1) && !player.IsChopBanned(2) && player.GetChopExtraYield(0, 3) == 18,
          "other feature preserved");
    player.RemoveChopFeatureBehavior(FeatureTypes(0), true, YieldTypes(3));
    check(player.chop_behaviors.empty(), "yield match alone on same feature");
}

void pillage_grants() {
    using UnitPillage::Plunder;
    Test::PlayerAmountFixture live;
    auto& player = live.game.players[0];
    Grants grants{player};
    Test::AddEffectDefinition(GetImprovementDefinitions(), &def::Improvement::SetImprovementType, "MINE", 4);
    Test::AddEffectDefinition(GetDistrictDefinitions(), &def::District::SetDistrictType, "PORT", 3);
    using Pillage = GameEffects::Effects::AdjustAdditionalPillaging;
    live.definition->arguments = {{"ImprovementType", "MINE"}, {"DistrictType", "PORT"},
                                  {"Amount", "-0.00390625"}, {"PlunderType", "PLUNDER_GOLD"}};
    auto bonus = GameEffects::Factories::EffectFactory<Pillage>().Create(live.params);
    check(bonus && !bonus->Apply(live.owner, 0) && bonus->Apply(live.recipient, 0), "plunder name");
    player.AddAdditionalPillaging(PlunderTypes(1), ImprovementTypes(4), DistrictTypes(3), 5);
    player.AddAdditionalPillaging(PlunderTypes(2), ImprovementTypes(4), DistrictTypes(7), 8);
    player.AddAdditionalPillaging(PlunderTypes(1), ImprovementTypes(4), DistrictTypes(3), -1);
    check(grants.GetAdditionalPillagingPlunderTypesDistrict(3) == List{1,1,1} &&
          grants.GetAdditionalPillagingPlunderTypesImprovement(4) == List{1,1,2,1},
          "preserve plunder type order and duplicates");
    check(bonus->Remove(live.recipient, 0) && player.GetAdditionalPillagingAmountImprovement(4, int(Plunder::gold))
          == List{5,-1}, "remove only first exact match");
    player.RemoveAdditionalPillaging(PlunderTypes(1), ImprovementTypes(4), DistrictTypes(3), 5);
    bonus = Test::CreateAmount<Pillage>(live, nullptr);
    check(player.GetAdditionalPillagingAmountDistrict(3, int(Plunder::gold)) == List{-1} &&
          bonus->Apply(live.recipient, 1) && player.additional_pillage.back().plunder == -1,
          "district query and unknown plunder");
}
} // namespace

int main() try {
    queue_removal();
    projects();
    index_products();
    improvements();
    chopping();
    pillage_grants();
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}

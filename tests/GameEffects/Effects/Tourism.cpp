#include "TourismEffectFixture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "DistrictAmountEffectFixture.hpp"
#include "YieldEffectFixture.hpp"
#include "GameEffects/Effects/Tourism.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/City/Districts.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "AmountEffectFixture.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "Simulation/Modifiers/EffectFactory.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace t = Simulation::Tourism;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void thanh_tourism() {
    Test::ConstructionFixture f;
    Test::DistrictAmountFixture live(f);
    Test::YieldEffectFixture args;
    auto& yields = live.site.yields;
    yields.ChangeBaseYieldChange(3, 5);
    t::District district{yields};
    using GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier;
    auto effect = args.Create<AdjustDistrictTourismAdjacencyYieldModifier>("YIELD_CULTURE", "100");
    check(effect->Apply(live.subject, 1) && effect->Apply(live.subject, 2) &&
          district.CalculateTourismAdjacencyYieldModifier(3) == 10 && effect->Remove(live.subject, 1) &&
          district.CalculateTourismAdjacencyYieldModifier(3) == 5, "Thanh culture adjacency converts to tourism");
    auto reduction = args.Create<AdjustDistrictTourismAdjacencyYieldModifier>("YIELD_CULTURE", "-1.25");
    check(reduction->Apply(live.subject, 3) && district.GetTourismAdjacencyYieldModifier(3) == 98 &&
          reduction->Remove(live.subject, 3) && district.GetTourismAdjacencyYieldModifier(3) == 100,
          "signed Q8 floors before removal negates");
    check(effect->Remove(live.subject, 2) && !district.GetTourismAdjacencyYieldModifier(3) &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "last removal and no RNG calls");
}

void city_rules() {
    Test::CityProductionFixture f;
    t::Rules rules{f.cities};
    t::City city{f.city, rules};
    Test::AddTourismRow(GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(),
                        &GameCore::Definition::GreatWorkObjectType::SetGreatWorkObjectType, "GREATWORKOBJECT_WRITING", 3);
    Test::AddTourismRow(GameCore::Definitions::GetImprovementDefinitions(),
                        &GameCore::Definition::Improvement::SetImprovementType, "IMPROVEMENT_TEST", 2);
    Test::AddTourismRow(GameCore::Definitions::GetEraDefinitions(),
                        &GameCore::Definition::Era::SetEraType, "ERA_TEST", 3);
    auto tourism = Test::CreateTourismEffect<GameEffects::Effects::AdjustCityTourism>(f, {
        {"ScalingFactor", "135.99609375"}, {"GreatWorkObjectType", "GREATWORKOBJECT_WRITING"},
        {"ImprovementType", "IMPROVEMENT_TEST"}, {"BoostsWonders", "true"}, {"Religious", "true"}});
    check(tourism->Apply(f.subject, 12) && city.GetWonderTourismModifier() == 135
          && city.GetGreatWorkTourismModifier(3) == 135 && city.GetReligiousTourismModifier() == 135
          && city.GetImprovementTourismModifier(2) == 135, "resolved categories and scaling");
    f.processor.players[0].valid = false;
    check(!tourism->Apply(f.subject, 13) && !tourism->Remove(f.subject, 12)
          && city.modifiers.size() == 1, "unavailable city leaves active source intact");
    f.processor.players[0].valid = true;
    check(tourism->Apply(f.subject, 13) && tourism->Apply(f.subject, 13)
          && tourism->Remove(f.subject, 12) && city.GetWonderTourismModifier() == 170
          && tourism->Remove(f.subject, 13) && city.modifiers.empty(), "source-specific removal");
    auto unknown = Test::CreateTourismEffect<GameEffects::Effects::AdjustCityTourism>(f, {
        {"ScalingFactor", "110"}, {"GreatWorkObjectType", "UNKNOWN"}, {"ImprovementType", "UNKNOWN"}});
    check(unknown->Apply(f.subject, 9) && city.modifiers.front() == t::Modifier{-1, -1, false, false, 110, 9}
          && unknown->Remove(f.subject, 9) && city.modifiers.empty(), "unresolved categories and flag defaults");

    auto& culture = f.city.turn.culture;
    auto late = Test::CreateTourismEffect<GameEffects::Effects::AdjustCityTourismLateEras>(
        f, {{"Modifier", "-1.00390625"}, {"MinimumEra", "ERA_TEST"}});
    check(Test::ApplyAmount(f, late, "m_kCulture")
          && culture.GetMinEraEnhancedTourism() == 3 && culture.GetEnhancedTourismModifier() == -2
          && Test::RemoveAmount(f, late, "m_kCulture") && culture.GetMinEraEnhancedTourism() == -1
          && !culture.GetEnhancedTourismModifier(), "floor signed Q8, reset both fields");

    auto improvement = Test::CreateAmount<GameEffects::Effects::AdjustCityImprovementTourism>(f, "3.03515625");
    auto parks = Test::CreateAmount<GameEffects::Effects::AdjustCityNationalParkTourism>(f, "3.03515625");
    auto features = Test::CreateAmount<GameEffects::Effects::AdjustCityTourismPerFeature>(f, "3.03515625");
    Test::DistrictAmountFixture live(f);
    t::District district{live.site.yields};
    auto change = Test::CreateAmount<GameEffects::Effects::AdjustDistrictTourismChange>(live, "3.03515625");
    check(Test::ApplyAmount(f, improvement, "m_kCulture") && city.GetImprovementTourismModifier() == 3
          && Test::RemoveAmount(f, improvement, "m_kCulture") && !city.GetImprovementTourismModifier(), "improvement rate");
    check(Test::ApplyAmount(f, parks, "m_kCulture") && city.GetNationalParkTourismModifier() == 3
          && Test::RemoveAmount(f, parks, "m_kCulture") && !city.GetNationalParkTourismModifier(), "park rate");
    check(Test::ApplyAmount(f, features, "m_kCulture") && city.GetTourismPerFeature() == 3
          && Test::RemoveAmount(f, features, "m_kCulture") && !city.GetTourismPerFeature(), "feature bonus");
    check(change->Apply(live.subject, 1) && district.GetTourismChange() == 3
          && change->Remove(live.subject, 1) && !district.GetTourismChange(), "district bonus");
}

void curator() {
    Test::PlayerAmountFixture f;
    Test::AddTourismRow(GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(),
                        &GameCore::Definition::GreatWorkObjectType::SetGreatWorkObjectType, "GREATWORKOBJECT_WRITING", 0);
    Relics::Rules defs;
    defs.definitions = {{0}};
    defs.buildings = {{{{1, 1}}}};
    Relics::Culture game{f.gameplay, defs};
    game.works.emplace_back(0, 0, "", 1);
    f.transfers.culture = &game;
    auto& slots = f.transfers.GreatWorks(f.city);
    slots.works.emplace_back(0, std::vector<Relics::Slot>{{1, 0}});
    t::Rules rules{f.cities};
    rules.great_works = &game;
    rules.works = {{4}};
    rules.writing = 0;
    t::City view{f.city, rules, &slots};
    check(view.GetTourismFromGreatWorks(false) == 4, "base writing tourism");

    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->type = GameCore::Utilities::MakeHash("MODIFIER_SINGLE_CITY_ADJUST_TOURISM");
    def->id = "CURATOR_DOUBLE_WRITING_TOURISM";
    def->arguments = {{"GreatWorkObjectType", "GREATWORKOBJECT_WRITING"}, {"ScalingFactor", "200"}};
    Modifiers::ModifierRegistry registry;
    registry.rows.push_back({GameCore::Utilities::MakeHash("COLLECTION_OWNER"),
                             GameCore::Utilities::MakeHash("EFFECT_ADJUST_CITY_TOURISM"), def->type});
    Modifiers::RegisterEffects(registry, f.effects);
    auto& system = f.effects.GetModifierSystem();
    system.Initialize(registry);
    system.AddModifierDefinition(def);
    auto result = system.AttachModifier(f.objects.MakeObject(&f.city), def->id, true);
    check(!result.code && result.modifier && view.modifiers.size() == 1
          && view.modifiers.front().source == result.modifier->GetInstanceId()
          && view.GetTourismFromGreatWorks(false) == 8, "Curator doubles live writing output with the instance ID");
    result.modifier->Deactivate();
    check(view.modifiers.empty() && view.GetTourismFromGreatWorks(false) == 4 && !f.gameplay.GetCallCount(),
          "Curator deactivation restores output without consuming gameplay RNG");
}

void green_energy_effect() {
    Test::CityProductionFixture f;
    f.gameplay.Initialize(795);
    const auto resets = f.gameplay.GetResetCount();
    const auto& culture = f.city.GetCulture();
    using Green = GameEffects::Effects::AdjustCityGreenEnergyTourism;
    auto effect = Test::CreateAmount<Green>(f, "3");
    check(std::string_view(Green::GetTypeName()) == "EFFECT_ADJUST_CITY_GREEN_ENERGY_TOURISM" &&
          effect->SupportsRemove(), "removable green tourism effect");
    f.definition->arguments = {{"Amount", "-1.25"}, {"Amount", "50"}};
    check(effect->Initialize(f.params) && Test::ApplyAmount(f, effect, "m_kCulture") &&
          effect->Apply(f.subject, 0) && culture.GetTourismFromGreenEnergyModifier() == -4 &&
          Test::RemoveAmount(f, effect, "m_kCulture") && culture.GetTourismFromGreenEnergyModifier() == -2 &&
          effect->Remove(f.subject, 0) && !culture.GetTourismFromGreenEnergyModifier(), "first Amount floors signed Q8 and stacks");
    f.definition->arguments = {{"Modifier", "33"}, {"Amount", "invalid"}};
    check(effect->Initialize(f.params) && effect->Apply(f.subject, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "invalid numeric Amount clears the previous value");
    f.definition->arguments.clear();
    check(effect->Initialize(f.params) && effect->Remove(f.subject, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "missing Amount defaults to zero");

    f.definition->arguments = {{"Amount", "150.75"}};
    DistrictConstruction::Placed placement{f.yields, *f.p, 0};
    auto& district = placement.work;
    district.SetType(1);
    district.SetLocation(f.yields.map, f.p->location.x, f.p->location.y);
    district.state.complete = true;
    district.id = 77;
    district.city_id = f.city.GetID();
    Modifiers::Events::Objects objects{f.cities, f.yields, [&](GameCore::Player::ComponentID key) {
        return key == district.GetComponentID(f.yields) ? district.native : nullptr;
    }};
    const auto city = objects.MakeObject(&f.city);
    const auto wrong = std::make_shared<GameEffects::Objects::ModifierObject>(5);
    auto& base = static_cast<GameEffects::Effects::CityEffect&>(*effect);
    f.processor.players[0].valid = false;
    check(effect->Initialize(f.params) && !base.Apply(wrong, 0) && !base.Remove(wrong, 0) &&
          !base.Apply(city, 0) && !base.Remove(city, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "missing city interface and unavailable owner reject without changes");
    f.processor.players[0].valid = true;
    f.game.players[0].id = 0;
    const auto subject = objects.MakeObject(district.native);
    check(base.Apply(city, 0) && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          !base.CityEffect::Remove(&f.city) && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          base.Remove(city, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "dispatch forwards the city override, default removal returns false");
    check(base.Apply(subject, 0) && culture.GetTourismFromGreenEnergyModifier() == 150,
          "district exposes its owning city");
    district.id = 78;
    check(!base.Apply(subject, 0) && !base.Remove(subject, 0) && culture.GetTourismFromGreenEnergyModifier() == 150,
          "stale district cannot apply or remove");
    district.id = 77;
    check(base.Remove(subject, 0) && !culture.GetTourismFromGreenEnergyModifier(),
          "district lookup runs on each call");
    check(f.gameplay.GetSeed() == 795 && f.gameplay.GetResetCount() == resets &&
          !f.gameplay.GetCallCount() && !f.map_rng.calls, "effect calls leave RNG unchanged");
}

void green_energy_dispatch() {
    Test::CityProductionFixture f;
    f.gameplay.Initialize(917431);
    const auto resets = f.gameplay.GetResetCount();
    f.game.players[0].id = 0;
    f.processor.players[0].valid = true;
    const auto city = f.objects.MakeObject(&f.city);
    t::Rules rules{f.cities};
    t::City view{f.city, rules};
    t::Player player{0, {&view, 1}};
    auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
    def->type = 19;
    def->id = "green";
    def->owner_limit = 1;
    def->arguments = {{"Amount", "75.25", "Double", "", ""}};
    GameEffects::ArgumentFunction twice{"Double", false,
        [&](auto input, const auto&, const auto&, auto& output, const auto& owner) {
            check(owner == city && input == 75 * 256 + 64, "effect initialization sees owner and Q8 Amount");
            output = 2 * input;
            return true;
        }};
    using Green = GameEffects::Effects::AdjustCityGreenEnergyTourism;
    Modifiers::ModifierRegistry registry;
    Modifiers::RegisterEffect<Green>(registry, f.effects);
    check(registry.effects.empty(), "unlisted effect skipped");
    registry.rows.push_back({GameCore::Utilities::MakeHash("COLLECTION_OWNER"),
                             GameCore::Utilities::MakeHash(Green::GetTypeName()), def->type});
    Modifiers::RegisterEffect<Green>(registry, f.effects);
    auto& system = f.effects.GetModifierSystem();
    system.Initialize(registry);
    system.AddModifierDefinition(def);
    GameEffects::ArgumentFunction::Add(&twice);
    auto attached = system.AttachModifier(city, def->id, true);
    GameEffects::ArgumentFunction::Remove(&twice);
    const auto& power = f.city.GetPower();
    const auto& culture = f.city.GetCulture();
    check(!attached.code && attached.modifier && culture.GetTourismFromGreenEnergyModifier() == 150 &&
          !player.GetTourism() && !power.GetFreePower(), "activated modifier waits for free power");
    check(system.AttachModifier(city, def->id, true).code == 4 &&
          culture.GetTourismFromGreenEnergyModifier() == 150, "owner limit prevents duplicate application");

    auto& power_rules = f.city.turn.power_rules;
    int recalculations = 0;
    power_rules.signal = [&](bool) { ++recalculations; };
    f.definition->arguments = {{"Amount", "3"}, {"SourceType", "FREE_POWER_SOURCE_WIND"}};
    auto wind = GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityFreePower>{}.Create(f.params);
    auto boost = Test::CreateAmount<GameEffects::Effects::AdjustModifiedFreePowerInCity>(f, "50");
    auto demand = Test::CreateAmount<GameEffects::Effects::AdjustCityRequiredPower>(f, "7");
    check(wind && wind->Apply(city, 1) && demand->Apply(city, 2) && power.GetMissingPower() == 4 * 256 &&
          !view.GetReligiousTourism() && view.GetNonreligiousTourism() == 4 && player.GetTourism() == 4 * 256,
          "tourism uses free supply even below demand");
    check(boost->Apply(f.subject, 0) && power.GetFreePower() == 1152 &&
          view.GetTourism() == 6 && player.GetTourism() == 6 * 256 && recalculations == 3,
          "apply power bonus before whole power conversion and green scaling");
    attached.modifier->Deactivate();
    check(!culture.GetTourismFromGreenEnergyModifier() && !player.GetTourism() &&
          power.GetFreePower() == 1152 && recalculations == 3, "removing the rate leaves power intact");
    attached.modifier->Activate();
    check(player.GetTourism() == 6 * 256 && boost->Remove(f.subject, 0) &&
          player.GetTourism() == 4 * 256 && wind->Remove(city, 1) &&
          !player.GetTourism() && demand->Remove(city, 2) && recalculations == 6,
          "reactivation sees current power and both power effects can be removed");
    attached.modifier->Deactivate();
    check(!culture.GetTourismFromGreenEnergyModifier() && f.gameplay.GetSeed() == 917431 &&
          f.gameplay.GetResetCount() == resets && !f.gameplay.GetCallCount() && !f.map_rng.calls,
          "modifier and power transitions leave RNG unchanged");
}

void player_rules() {
    Test::PlayerAmountFixture f;
    auto& player = f.grants.State(0).culture;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustPlayerAlwaysFullReligiousTourism>(
        f, f.recipient, "Enable", false, [&] { return player.IsAlwaysFullReligiousTourism(); });
    auto religion = Test::CreateAmount<GameEffects::Effects::AdjustPlayerReligiousTourismReduction>(f, "7.00390625", "Modifier");
    check(religion->Apply(f.recipient, 0) && player.GetReligiousTourismReduction() == 7
          && religion->Remove(f.recipient, 0) && !player.GetReligiousTourismReduction(), "religious reduction");
    auto overall = Test::CreateAmount<GameEffects::Effects::AdjustPlayerOverallTourismReduction>(f, "7.00390625", "Modifier");
    check(overall->Apply(f.recipient, 0) && player.GetOverallTourismReduction() == 7
          && overall->Remove(f.recipient, 0) && !player.GetOverallTourismReduction(), "overall reduction");
    auto rate = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerTourism>(f, "50.03515625");
    check(rate->Apply(f.recipient, 0) && player.GetTourismModifier() == 50
          && rate->Remove(f.recipient, 0) && !player.GetTourismModifier(), "player modifier");
    auto route = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerTradeRouteTourismModifier>(f, "50.03515625");
    check(route->Apply(f.recipient, 0) && player.GetExtraTradeRouteTourismModifier() == 50
          && route->Remove(f.recipient, 0) && !player.GetExtraTradeRouteTourismModifier(), "trade route");
    GameCore::Game::NationalParks parks{f.builder};
    auto bonus = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerTourismFromNationalParks>(f, "50.03515625");
    check(bonus->Apply(f.recipient, 0) && parks.GetTourismNationalParksModifier(0) == 384
          && bonus->Remove(f.recipient, 0) && parks.GetTourismNationalParksModifier(0) == 256, "founder park modifier");
}

void work_rules() {
    Test::PlayerAmountFixture f;
    auto& player = f.grants.State(0).culture;
    auto& culture = f.city.turn.culture;
    Test::AddTourismRow(GameCore::Definitions::GetGreatWorkObjectTypeDefinitions(),
                        &GameCore::Definition::GreatWorkObjectType::SetGreatWorkObjectType, "GREATWORKOBJECT_WRITING", 3);
    Test::AddTourismRow(GameCore::Definitions::GetGreatWorkSlotTypeDefinitions(),
                        &GameCore::Definition::GreatWorkSlotType::SetGreatWorkSlotType, "GREATWORKSLOT_WRITING", 4);
    Test::AddTourismRow(GameCore::Definitions::GetBuildingDefinitions(),
                        &GameCore::Definition::Building::SetBuildingType, "BUILDING_TEST", 1);
    Test::YieldEffectFixture::SetYields({"YIELD_FOOD", "YIELD_PRODUCTION", "YIELD_GOLD"});
    const Modifiers::ModifierArguments args{{"Amount", "2.00390625"}, {"YieldChange", "1.00390625"},
        {"ScalingFactor", "175"}, {"GreatWorkObjectType", "GREATWORKOBJECT_WRITING"}, {"YieldType", "YIELD_GOLD"},
        {"BuildingType", "BUILDING_TEST"}, {"GreatWorkSlotType", "GREATWORKSLOT_WRITING"}, {"NoTourism", "true"}};
    auto work = Test::CreateTourismEffect<GameEffects::Effects::AdjustCityGreatWorkYield>(f, args);
    check(work->Apply(f.subject, 1) && culture.GetGreatWorkYieldChange(3, 2) == 1
          && culture.GetGreatWorkYieldModifier(3, 2) == 100 && work->Remove(f.subject, 1)
          && culture.great_work_yields.empty(), "nonzero change overrides scaling");
    f.definition->arguments = {{"YieldChange", "0.99609375"}, {"ScalingFactor", "135"},
        {"GreatWorkObjectType", "GREATWORKOBJECT_WRITING"}, {"YieldType", "YIELD_GOLD"}};
    check(work->Initialize(f.params) && work->Apply(f.subject, 1) && culture.GetGreatWorkYieldModifier(3, 2) == 135
          && work->Remove(f.subject, 1) && culture.great_work_yields.empty(), "fractional change becomes zero");

    player.great_work_tourism.emplace_back().type = 3;
    auto modify = Test::CreateTourismEffect<GameEffects::Effects::AdjustGreatWorkObjectTourismModifier>(f, args);
    check(modify->Apply(f.recipient, 1) && modify->Apply(f.recipient, 1)
          && t::GetGreatWorkObjectTourismModifier(player, 3) == 4 && modify->Remove(f.recipient, 1)
          && t::GetGreatWorkObjectTourismModifier(player, 3) == 2, "object modifiers accumulate");
    auto disable = Test::CreateTourismEffect<GameEffects::Effects::AdjustGreatWorkObjectNoTourism>(f, args);
    check(disable->Apply(f.recipient, 1) && t::GetGreatWorkObjectNoTourism(player, 3)
          && disable->Remove(f.recipient, 1) && !t::GetGreatWorkObjectNoTourism(player, 3), "object exclusion");
    auto tourism = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAllGreatWorksTourismModifier>(f, "2.00390625");
    check(tourism->Apply(f.recipient, 0) && t::GetAllGreatWorksTourismReplacement(player) == 2
          && tourism->Remove(f.recipient, 0) && t::GetAllGreatWorksTourismReplacement(player) == -2,
          "tourism removal assigns negative replacement");
    auto yields = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustAllGreatWorksYieldsModifier>(f, "2.00390625");
    check(yields->Apply(f.recipient, 0) && player.GetAllGreatWorksYieldReplacement() == 2
          && yields->Remove(f.recipient, 0) && player.GetAllGreatWorksYieldReplacement() == -2,
          "yield removal assigns negative replacement");
    auto threshold = Test::CreateTourismEffect<GameEffects::Effects::AdjustAutoThemedBuildingsWithXSlots>(f, args);
    check(threshold->Apply(f.recipient, 1) && player.GetAutoThemedBuildingsWithXSlots() == 2
          && threshold->Remove(f.recipient, 1) && player.GetAutoThemedBuildingsWithXSlots() == -2,
          "ordinary threshold removal");
    f.definition->arguments = {{"Amount", "3"}, {"IsWonder", "true"}};
    check(threshold->Initialize(f.params) && threshold->Apply(f.recipient, 1)
          && player.GetAutoThemedWondersWithXSlots() == 3 && threshold->Remove(f.recipient, 1)
          && player.GetAutoThemedWondersWithXSlots() == -3 && player.GetAutoThemedBuildingsWithXSlots() == -2,
          "separate wonder threshold");

    PlayerBuildingProduction production{{-1, 0}};
    f.cities.players[0].production = &production;
    auto theme = Test::CreateTourismEffect<GameEffects::Effects::AdjustPlayerAutoThemedBuilding>(f, args);
    check(theme->Apply(f.recipient, 1) && player.GetAutoThemedBuilding() == 0, "resolve building replacement");
    player.SetAutoThemedBuilding(5);
    check(theme->Apply(f.recipient, 1) && player.GetAutoThemedBuilding() == 5
          && theme->Remove(f.recipient, 1) && player.GetAutoThemedBuilding() == -1, "remap stored building on each apply");

    Relics::Rules defs;
    defs.buildings = {{{{1, 1}}}};
    defs.definitions = {{3}, {4}};
    Relics::Culture game{f.gameplay, defs};
    for (int type : {0, 1, 0}) game.works.emplace_back(type, 0, "", 1);
    f.transfers.culture = &game;
    f.cities.yield_rules = &f.yields;
    f.city.buildings.entries = {{5}};
    auto& slots = f.transfers.GreatWorks(f.city);
    auto extra = Test::CreateTourismEffect<GameEffects::Effects::AdjustExtraGreatWorkSlots>(f, args);
    check(extra->Apply(f.subject, 1) && slots.GetNumGreatWorkSlots(0) == 3
          && slots.GetGreatWorkSlotType(0, 2) == 4 && !extra->SupportsRemove() && !extra->Remove(f.subject, 1)
          && slots.GetNumGreatWorkSlots(0) == 3, "permanent slots on replacement");
    slots.works.front().slots = {{1, 0}, {4, 1}, {4, 2}};
    auto grant = Test::CreateTourismEffect<GameEffects::Effects::GrantYieldPerGreatWorkInCity>(f, args);
    auto& treasury = f.grants.State(0).treasury;
    const auto gold = treasury.GetGoldBalance();
    check(!grant->Apply(f.subject, 1) && treasury.GetGoldBalance() == gold + 4 * 256
          && !grant->SupportsRemove() && !grant->Remove(f.subject, 1) && treasury.GetGoldBalance() == gold + 4 * 256
          && !f.gameplay.GetCallCount(), "grant per matching work returns false and cannot be undone");
}
} // namespace

int main() try {
    thanh_tourism();
    city_rules();
    curator();
    green_energy_effect();
    green_energy_dispatch();
    player_rules();
    work_rules();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

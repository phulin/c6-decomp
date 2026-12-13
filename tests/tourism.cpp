#include "c6/tourism.hpp"

#include "c6/culture_operations.hpp"
#include "c6/relics.hpp"
#include "c6/treaty_terms.hpp"
#include "construction_fixture.hpp"

#include <array>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace c6;
namespace t = c6::tourism;
using t::Int;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Fixture : test::ConstructionFixture {
    t::Rules rules{cities};
    t::City tourism{city, rules};
    initialization::GrantPlayer& player = grants.players.at(0);
    Fixture() {
        cities.BindPlotYields(yields);
        city.view.location = city.identity.location;
        city.faith.Initialize(city.view);
    }
};

void modifiers() {
    Fixture f;
    auto& c = f.tourism;
    c.ChangeTourism(1, 2, false, true, 150, 7);
    c.ChangeTourism(1, 2, false, true, 80, 7);
    c.ChangeTourism(1, 2, false, true, 90, 8);
    c.ChangeTourism(1, 2, true, false, 120, 7);
    c.ChangeTourism(2, 3, true, true, 200, 7);
    c.ChangeTourism(2, 3, true, true, 0, 7);
    check(c.modifiers.size() == 5 && c.GetReligiousTourismModifier() == 220
          && c.GetWonderTourismModifier() == 220 && c.GetGreatWorkTourismModifier(2) == 140
          && c.GetImprovementTourismModifier(2) == 200 && c.GetGreatWorkTourismModifier(4) == 100,
          "add percentage offsets from 100 for each matching category");
    c.ChangeTourism(1, 2, false, true, -1, 7);
    check(c.modifiers.size() == 3 && c.modifiers.front().source == 8
          && c.GetImprovementTourismModifier(1) == 110 && c.GetReligiousTourismModifier() == 190,
          "remove all matching sources regardless of percentage");
    c.ChangeImprovementTourismModifier(-3);
    c.ChangeImprovementTourismModifier(5);
    c.ChangeNationalParkTourismModifier(12);
    c.ChangeNationalParkTourismModifier(-16);
    c.ChangeTourismPerFeature(INT32_MAX);
    c.ChangeTourismPerFeature(1);
    check(c.GetImprovementTourismModifier() == 2 && c.GetNationalParkTourismModifier() == -4
          && c.GetTourismPerFeature() == INT32_MIN, "signed city counters wrap");
}

void power_and_districts() {
    Fixture f;
    auto& c = f.tourism;
    f.city.turn.power.free_q8 = 3 * 256 + 255;
    c.green_percent = -10;
    check(c.GetTourismFromGreenEnergyModifier() == -10 && !c.GetTourismFromGreenEnergy(),
          "nonpositive green modifier");
    c.green_percent = 150;
    check(c.GetTourismFromGreenEnergy() == 4, "drop free power fraction before scaling");
    f.city.turn.power.free_percent = 100;
    check(c.GetTourismFromGreenEnergy() == 10, "modified free power");
    f.city.turn.power.free_q8 = 127;
    check(!c.GetTourismFromGreenEnergy(), "no whole power");

    plot_yield::DistrictState state{1, true};
    DistrictYields yields{f.yields, state, *f.p};
    yields.ChangeBaseYieldChange(3, 5);
    yields.ChangeAdjacencyYieldModifier(3, 50);
    t::District district{yields}, second{yields};
    district.ChangeTourismChange(5);
    district.ChangeTourismChange(-2);
    district.adjacency_percent[3] = 50;
    district.adjacency_percent[2] = -100;
    check(district.GetTourismChange() == 3 && !district.GetTourismAdjacencyYieldModifier(-1)
          && !district.GetTourismAdjacencyYieldModifier(6)
          && district.GetTourismAdjacencyYieldModifier(2) == -100
          && !district.CalculateTourismAdjacencyYieldModifier(2)
          && district.CalculateTourismAdjacencyYieldModifier(3) == 3, "modified adjacency, then tourism");
    second.ChangeTourismChange(-1);
    const t::District* districts[]{&district, nullptr, &second};
    c.districts = districts;
    check(c.GetTourismFromDistricts() == 5, "flat and adjacency changes skip missing districts");
    state.pillaged = true;
    check(c.GetTourismFromDistricts() == 2, "pillaging affects adjacency only");
}

void plots() {
    Int source = 0;
    for (const auto* name : {"FOOD", "PRODUCTION", "GOLD", "SCIENCE", "CULTURE", "FAITH", "APPEAL"}) {
        const auto hash = initialization::MakeHash((std::string("TOURISMSOURCE_") + name).c_str());
        check(t::NameToTourismSourceType(hash) == source++, "tourism source hash");
    }
    check(t::NameToTourismSourceType(0) == -1, "unknown source");
    Fixture f;
    auto& c = f.tourism;
    f.plot.feature = 2;
    f.plot.improvement = 0;
    f.plot.appeal = 5;
    f.defs.improvements = {{71, {{4, 5}}}, {72}};
    f.other(1) = f.other(2) = f.other(3) = f.plot;
    f.other(1).owner = 1;
    f.other(2).city_id = 43;
    f.other(3).improvement = 1;
    f.yields.plots.at(0) = f.plot;
    check(!c.GetTourismFromFeatureOnPlot(f.plot), "no feature bonus");
    c.ChangeTourismPerFeature(2);
    check(!c.GetTourismFromFeatureOnPlot({}) && c.GetTourismFromFeatureOnPlot(f.plot) == 2
          && c.GetTourismFromFeatures() == 4, "only matching owner and city within hexspace");
    c.ChangeImprovementTourismModifier(50);
    c.ChangeTourism(0, -1, false, false, 150, 1);
    f.rules.improvements[71] = {0xd73035a6, 0, 0};
    f.culture.nodes = {{0}};
    f.techs.nodes = {{0}};
    f.player.techs.acquired = {true};
    check(!c.GetTourismFromImprovements(), "civic required");
    f.player.culture.acquired = {true};
    f.player.techs.acquired[0] = false;
    check(!c.GetTourismFromImprovements(), "technology required");
    f.player.techs.acquired[0] = true;
    check(c.GetTourismFromImprovements() == 10
          && t::City::GetTourismFromImprovementOnPlot(6, f.yields, *f.p, 150, nullptr) == 7,
          "separate per-type and owning city truncation");
    f.plot.pillaged = true;
    check(c.GetTourismFromImprovements() == 10, "appeal branch independent of pillage");
    f.rules.improvements[71] = {0x7c5d7d67};
    check(!c.GetTourismFromImprovements(), "pillaged improvement yields no culture");
    f.plot.pillaged = false;
    c.ChangeImprovementTourismModifier(-60);
    check(c.GetTourismFromImprovements() == 7
          && t::City::GetTourismFromImprovementOnPlot(4, f.yields, *f.p, 100, &c) == 5,
          "yield difference and nonpositive city modifier");
}

void wonder_output() {
    Fixture f;
    auto& c = f.tourism;
    f.config.eras = {{10, 5}, {11, 2}, {12, 7}};
    f.game.players[0].era = 0;
    f.culture.definitions = {{100, 1}};
    f.techs.definitions = {{200, 2}};
    f.rules.buildings = {{true, 0, 0}, {true, -1, 0}, {true}, {}, {true}, {true}};
    f.city.buildings.entries = {{10}, {11}, {12}, {13}, {14, -1, true}, {}};
    c.ChangeTourism(-1, -1, true, false, 150, 5);
    check(c.GetTourismFromOneWonder(0) == 7 && c.GetTourismFromOneWonder(1) == 3
          && c.GetTourismFromOneWonder(2) == 9 && c.GetTourismFromWonders() == 19,
          "civic before tech, zero elapsed floor, chronology one fallback and eligibility");
    f.rules.advanced_era_wonder = false;
    check(c.GetTourismFromOneWonder(2) == 2 && c.GetTourismFromWonders() == 6,
          "advance disabled also bypasses wonder modifier");
}

void great_works() {
    Fixture f;
    auto& c = f.tourism;
    auto& player = f.player.culture;
    relics::Rules defs;
    defs.relic_object = 1;
    defs.definitions = {{0, -1, {}, "A"}, {0, -1, {}, "A"}, {0}, {1}, {2}};
    defs.buildings = {{{{0, 4, 50, 0, true}}}, {{{1, 2}}}};
    relics::Culture game{f.gameplay, defs};
    for (Int i : {0, 1, 2, 3, 4, -1}) game.works.emplace_back(i, 0, "", 1);
    relics::Buildings buildings{f.city.identity, f.city.buildings,
        {{0, {{0, 0}, {0, 1}, {0, 2}, {0, 5}}}, {1, {{1, 3}, {1, 4}, {1}}}}};
    c.buildings = &buildings;
    f.rules.great_works = &game;
    f.rules.buildings = {{false, -1, -1, 2}, {}};
    f.rules.works = {{4}, {7, true}, {8}, {5}, {3}};
    f.rules.music = 2;
    check(!f.rules.IsGreatWorkReligious(-1) && !f.rules.IsGreatWorkReligious(0)
          && f.rules.IsGreatWorkReligious(1) && f.rules.IsGreatWorkReligious(3)
          && !f.rules.IsGreatWorkReligious(8), "religious property or relic");
    check(c.GetBuildingTourismFromGreatWorks(false, 0) == 4
          && c.GetBuildingTourismFromGreatWorks(true, 0) == 2
          && !c.GetBuildingTourismFromGreatWorks(false, 3)
          && c.GetTourismFromGreatWorks(true) == 7 && c.GetTourismFromGreatWorks(false) == 7,
          "track creators before religion filter, skip anonymous art, allow music and relic");
    auto& object = player.great_work_tourism.emplace_back();
    object.type = 1;
    object.modifier = 50;
    object.no_tourism = true;
    check(t::GetGreatWorkObjectTourismModifier(player, 1) == 50
          && !t::GetGreatWorkObjectTourismModifier(player, -1)
          && !t::GetGreatWorkObjectTourismModifier(player, 99)
          && t::GetGreatWorkObjectNoTourism(player, 1) && !t::GetGreatWorkObjectNoTourism(player, 0)
          && !t::GetGreatWorkObjectNoTourism(player, -1) && c.GetTourismFromGreatWorks(true) == 2,
          "suppressed object and default modifiers");
    object.no_tourism = false;
    c.ChangeTourism(-1, 1, false, false, 120, 4);
    c.ChangeTourism(-1, -1, false, true, 150, 5);
    check(c.GetBuildingTourismFromGreatWorks(true, 1) == 11, "sum city, object and religious modifiers");
    buildings.works.front().slots.resize(2);
    defs.definitions[1].person = "B";
    check(c.GetBuildingTourismFromGreatWorks(false, 0) == 6, "themed work");
    player.all_great_works_tourism_modifier = 100;
    check(t::GetAllGreatWorksTourismReplacement(player) == 100
          && c.GetBuildingTourismFromGreatWorks(false, 0) == 8
          && c.GetBuildingTourismFromGreatWorks(true, 0) == 17, "theming replacement floor");
    check(!f.gameplay.GetCallCount(), "no Great Work draws");
}

void city_totals() {
    Fixture f;
    auto& c = f.tourism;
    std::array roster{&f.city.faith};
    f.religions.ever_alive_cities = roster;
    check(!c.GetTourism() && !c.GetReligiousTourism(), "no holy city");
    f.player.religion.holy_city = f.city.view.location;
    c.ChangeTourism(-1, -1, false, true, 140, 8);
    f.player.culture.ChangeTourismModifier(50);
    check(c.GetReligiousTourism() == 16, "holy city rounds before player percent");
    culture_operations::NationalParks parks{f.builder};
    auto& park = parks.parks.emplace_back();
    park.plots = {f.p->index};
    f.plot.appeal = 5;
    f.rules.parks = &parks;
    c.ChangeNationalParkTourismModifier(-10);
    check(c.GetNonreligiousTourism() == 7, "negative park modifier ignored");
    c.ChangeNationalParkTourismModifier(60);
    check(c.GetNonreligiousTourism() == 10 && c.GetTourism() == 26, "sum separately truncated groups");
    c.green_percent = 100;
    f.city.turn.power.free_q8 = 2 * 256;
    check(c.GetNonreligiousTourism() == 13 && c.GetTourism() == 29, "park and energy share city rate");
    auto& other = f.cities.players[1].cities.try_emplace(42, WorkerCityID{1, 42},
        f.grants.State(1).religion).first->second;
    other.view.location = {0, 0};
    other.faith.Initialize(other.view);
    roster[0] = &other.faith;
    f.player.religion.holy_city = {0, 0};
    check(c.GetReligiousTourism() == 16, "holy city test compares IDs only");
    auto& second = f.cities.players[0].cities.try_emplace(43, WorkerCityID{0, 43},
        f.player.religion).first->second;
    t::City different{second, f.rules};
    check(!different.GetReligiousTourism(), "different city ID");
    f.player.culture.ChangeTourismModifier(-160);
    check(!c.GetTourism(), "player rate lower bound");
}

void player_totals() {
    Fixture f;
    diplomacy::PlayerDiplomacy diplomacy[2];
    diplomacy::DiplomaticRelations relations{2};
    for (Int i = 0; i < 2; ++i) {
        relations.players[i] = &diplomacy[i];
        diplomacy[i].player = i;
        diplomacy[i].alive_majors = {0, 1};
    }
    const std::array hashes{0x12345678u, 0x40c39831u};
    deals::Treaties treaties{relations, {}, hashes};
    const auto make_city = [&](Int owner, t::Hash id, Int energy, bool dying) {
        auto& record = f.cities.players[owner].cities.try_emplace(id, WorkerCityID{owner, id},
            f.grants.State(owner).religion).first->second;
        record.queue.effects.delayed_death = dying;
        record.turn.power.free_q8 = 256 * energy;
        t::City city{record, f.rules};
        city.green_percent = 100;
        return city;
    };
    std::array home{make_city(0, 43, 7, false), make_city(0, 44, 1, true)};
    std::array away{make_city(1, 45, 2, false), make_city(1, 46, 3, true)};
    t::Player player{0, home, &treaties}, ally{1, away};
    Int lookups = 0;
    player.valid_player = [&](Int id) {
        ++lookups;
        check(id == 1, "cultural alliance partner");
        return &ally;
    };
    player.SetAllianceTourismMultiplier(10);
    check(player.alliance_percent == 10 && !player.GetTourismFromAlliances()
          && player.GetTourism() == 7 * 256 && !lookups, "no alliance and delayed own death");
    relations.SetIsAllied(0, 1, 0, 1);
    check(!player.GetTourismFromAlliances(), "wrong alliance");
    relations.SetIsAllied(0, 1, 1, 2);
    check(player.GetTourismFromAlliances() == 125, "factor truncates to 25 ticks, includes dying ally");
    const auto breakdown = player.CalculateTourism(true);
    check(breakdown.base.Value() == 7 * 256 && breakdown.modifier.Value() == 1785
          && breakdown.Value() == 1916 && player.GetTourism() == 1916,
          "alliance percent reapplication loses one tick");
    player.SetAllianceTourismMultiplier(-10);
    check(player.GetTourismFromAlliances() == -125 && player.GetTourism() == 1668,
          "negative multiplier and signed division");
    lookups = 0;
    home.front().green_percent = 0;
    check(!player.GetTourism() && !player.CalculateTourism(false).modifier.Value() && !lookups,
          "zero base bypasses alliance lookup");
    player.SetAllianceTourismMultiplier(0);
    check(!player.GetTourismFromAlliances() && !lookups, "zero multiplier");
    player.SetAllianceTourismMultiplier(20);
    player.valid_player = [](Int) -> const t::Player* { return nullptr; };
    check(!player.GetTourismFromAlliances() && !f.gameplay.GetCallCount(), "invalid partner, no draws");
}
} // namespace

int main() try {
    modifiers();
    power_and_districts();
    plots();
    wonder_output();
    great_works();
    city_totals();
    player_totals();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

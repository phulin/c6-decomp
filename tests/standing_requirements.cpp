#include "c6/standing_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/score.hpp"
#include "c6/stats.hpp"
#include "c6/tourism.hpp"
#include "c6/visibility.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::requirements;
using Int = std::int32_t;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Side {
    initialization::Player player;
    score::Player score;
    PlayerView view{.player = player, .stats = &score};
    congress::Player congress;
    Treasury treasury;
    stats::Stats stats{treasury, congress};
    visibility::Instance visibility;
    Int tourism = 0;

    explicit Side(Int id) : treasury(id) {
        player.id = score.id = congress.id = id;
        visibility.Initialize(nullptr, id, 12, 2, false, false);
    }
};

struct Fixture {
    Side context{0}, subject{1};
    diplomacy::DiplomaticRelations relations{2};
    Int turn = 0;
    RelationQueries world{relations, turn, {}, [](Int) { return true; }};
    PlayerSignals signals;
    Parameters parameters{std::make_shared<Definition>(), std::make_shared<ModifierObject>(0),
                          std::make_shared<ModifierObject>(1)};
    Side& side(Int id) { return id == 0 ? context : subject; }
    PlayerQueries players{signals,
        [](const Object& obj) -> std::optional<Int> {
            if (!obj) return std::nullopt;
            return obj->instance_id;
        },
        [this](Int id) { return &side(id).view; }};
    StandingQueries data{world,
        [this](Int id) -> const stats::Stats& { return side(id).stats; },
        [this](Int id) -> visibility::Instance& { return side(id).visibility; },
        [this](Int id) { return side(id).tourism; }};

    void refresh() { world.started.Emit(&context.view); }
};

void standings() {
    Fixture f;
    auto& a = f.context;
    auto& b = f.subject;
    PlayerDiploVPLead victory(f.players, f.data);
    PlayerFavorLead favor(f.players, f.data);
    PlayerPillageLead pillage(f.players, f.data);
    PlayerTourismLead tourism(f.players, f.data);
    PlayerExplorationLead exploration(f.players, f.data, {.ratio_q8 = 512});
    for (SimpleRequirement* rule : std::array<SimpleRequirement*, 5>{
             &victory, &favor, &pillage, &tourism, &exploration}) {
        check(rule->Initialize(f.parameters) && !rule->IsMet(), "zero standings");
    }
    a.congress.victory_points_q8 = 2 * 256 + 255;
    b.congress.victory_points_q8 = 3 * 256;
    a.congress.favor = 1000;
    b.congress.favor = 1297;
    a.score.tiles_pillaged = 20;
    b.score.tiles_pillaged = 26;
    a.tourism = 300 * 256 + 255;
    b.tourism = 400 * 256;
    for (unsigned i = 0; i < 10; ++i) {
        if (i < 5) a.visibility.SetGroupRevealed(visibility::combined, i, true);
        b.visibility.SetGroupRevealed(visibility::combined, i, true);
    }
    f.world.started.Emit(&b.view);
    check(!favor.IsMet() && !pillage.IsMet() && !victory.IsMet() && !tourism.IsMet() &&
          !exploration.IsMet(), "subject turn ignored");
    f.refresh();
    check(favor.IsMet() && pillage.IsMet() && victory.IsMet() && tourism.IsMet() &&
          exploration.IsMet(), "context turn refreshes signed and unsigned measurements");
    b.congress.favor = 1296;
    b.score.tiles_pillaged = 25;
    b.congress.victory_points_q8--;
    b.tourism--;
    b.visibility.SetGroupRevealed(visibility::combined, 9, false);
    f.refresh();
    check(!favor.IsMet() && !pillage.IsMet() && !victory.IsMet() && !tourism.IsMet() &&
          !exploration.IsMet(), "Q8 defaults and integer thresholds");
    PlayerPillageLead reversed(f.players, f.data, {.ratio_q8 = -512});
    a.score.tiles_pillaged = 50;
    check(reversed.Initialize(f.parameters) && reversed.IsMet(), "negative ratio swaps sides");
    a.score.tiles_pillaged = -10;
    b.score.tiles_pillaged = 0;
    check(reversed.Test() == NotMet, "neither count is positive");
    PlayerTourismLead ratio(f.players, f.data, {.ratio_q8 = 512});
    a.tourism = 150 * 256 + 1;
    b.tourism = 300 * 256;
    check(ratio.Initialize(f.parameters) && !ratio.IsMet(), "tourism ratio retains fractions");
    b.tourism += 2;
    check(ratio.Test() == Met, "tourism ratio equality");
}

void live_tourism() {
    Fixture f;
    test::ConstructionFixture cities;
    cities.cities.BindPlotYields(cities.yields);
    tourism::Rules rules{cities.cities};
    auto& record = cities.cities.players[1].cities.try_emplace(45, WorkerCityID{1, 45},
        cities.grants.State(1).religion).first->second;
    tourism::City city{record, rules};
    city.green_percent = 100;
    record.turn.power.free_q8 = 100 * 256;
    tourism::Player home{0}, away{1, {&city, 1}};
    f.data.tourism = {&home, &away};
    PlayerTourismLead lead(f.players, f.data);
    check(lead.Initialize(f.parameters) && lead.IsMet(), "live green power reaches tourism threshold");
    record.queue.effects.delayed_death = true;
    f.refresh();
    check(!lead.IsMet(), "delayed city death removes tourism before next comparison");
}

void economy() {
    Fixture f;
    auto& a = f.context;
    auto& b = f.subject;
    PlayerIncomeLead income(f.players, f.data, {.ratio_q8 = 512});
    PlayerYieldLead yield(f.players, f.data, {.ratio_q8 = 512, .type = 2});
    PlayerMilitaryStrengthLead military(f.players, f.data, {.ratio_q8 = -384, .type = 1});
    check(income.Initialize(f.parameters) && yield.Initialize(f.parameters) &&
          military.Initialize(f.parameters) && !income.IsMet() && !yield.IsMet() &&
          !military.IsMet(), "empty economy");
    a.stats.history.strength[1] = 15;
    b.stats.history.strength[1] = 10;
    a.stats.yields_q8[2] = 4 * 256;
    b.stats.yields_q8[2] = 8 * 256 + 1;
    (void)a.treasury.DoTaxForGold({.tokens_q8 = 5 * 256});
    (void)b.treasury.DoTaxForGold({.tokens_q8 = 10 * 256});
    f.world.started.Emit(nullptr);
    f.world.started.Emit(&b.view);
    check(!income.IsMet() && !military.IsMet() && !yield.IsMet(), "unrelated start");
    f.refresh();
    check(income.IsMet() && military.IsMet() && yield.IsMet(),
          "arithmetic shift of negative yield difference precedes abs");
    b.stats.yields_q8[2]--;
    a.stats.history.strength[1]--;
    (void)b.treasury.DoTaxForGold({.tokens_q8 = 10 * 256 - 1});
    f.refresh();
    check(!income.IsMet() && !military.IsMet() && !yield.IsMet(), "thresholds fail by one");
    PlayerIncomeLead zero(f.players, f.data);
    PlayerIncomeLead reversed(f.players, f.data, {.ratio_q8 = -512});
    (void)b.treasury.DoTaxForGold({.tokens_q8 = -256});
    check(zero.Initialize(f.parameters) && !zero.IsMet() &&
          reversed.Initialize(f.parameters) && reversed.IsMet(), "negative income opposite a gain");
    a.stats.history.military = 35;
    a.stats.history.gold_strength = 10;
    b.stats.history.military = 30;
    PlayerMilitaryStrengthLead total(f.players, f.data, {.ratio_q8 = 307});
    check(total.Initialize(f.parameters) && total.IsMet(), "total military excludes gold strength");
    PlayerYieldLead bad(f.players, f.data);
    check(bad.Initialize(f.parameters) && !bad.IsMet(), "missing yield row");
}

struct Town {
    Map map{8, 6, true, false};
    plot_yield::Definitions defs{{0, 1, 2, 3, 4, 5}};
    plot_yield::Rules rules{map, defs};
    City city{1, 0};
    CityCitizens citizens;
    CityBuildings buildings{{{0}}};
    CityBuildQueue queue;
    plot_yield::CityState state{{1, 9}, 0, &buildings};
    CityYields yields{city, citizens, queue, rules, state};
    score::CityView view{city, buildings};
    const CityYields* ptr = &yields;

    void bind(Side& side) {
        side.score.cities = {&view, 1};
        side.stats.cities = {&ptr, 1};
    }
};

void cities() {
    Fixture f;
    Town a, b;
    WorkerCityID own{0, 11}, other{1, 23}, foreign{2, 9};
    PlayerHappinessLead happiness(f.players, f.data, {.ratio_q8 = 384});
    PlayerPopulationLead population(f.players, f.data, {.ratio_q8 = -512});
    check(happiness.Initialize(f.parameters) && population.Initialize(f.parameters) &&
          !happiness.IsMet() && !population.IsMet(), "unsettled players");
    a.bind(f.context);
    b.bind(f.subject);
    a.city.population = 10;
    b.city.population = 5;
    f.signals.built.Emit(nullptr, true);
    check(!population.IsMet(), "null city ignored");
    f.signals.built.Emit(&foreign, false);
    check(population.IsMet(), "any new city refreshes population");
    a.city.population = 9;
    f.data.population.Emit(&other, -1);
    check(!population.IsMet(), "population changed");
    a.yields.happiness = Happiness::Content;
    b.yields.happiness = Happiness::Ecstatic;
    f.signals.building.Emit(&foreign, 0, 0, false);
    check(!happiness.IsMet(), "third party building ignored");
    f.signals.building.Emit(&own, 0, 0, false);
    check(happiness.IsMet(), "context construction");
    b.yields.happiness = Happiness::Happy;
    f.data.building_destroyed.Emit(&other, 0, 0, false);
    check(!happiness.IsMet(), "subject destruction");
    b.yields.happiness = Happiness::Ecstatic;
    f.data.building_pillaged.Emit(&other, 0, true);
    check(happiness.IsMet(), "pillage");
    f.subject.score.cities = {};
    f.data.district_constructed.Emit(&own, false);
    check(!happiness.IsMet(), "district refresh after losing final city");
    b.bind(f.subject);
    f.data.district_destroyed.Emit(&other);
    check(happiness.IsMet(), "district destruction");
    std::array views{b.view, b.view};
    f.subject.score.cities = views;
    check(happiness.Test() == NotMet, "happiness uses per-city averages");
}
}

int main() {
    try {
        standings();
        live_tourism();
        economy();
        cities();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

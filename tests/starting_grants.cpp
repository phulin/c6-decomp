#include "c6/starting_grants.hpp"
#include "c6/espionage.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <tuple>

namespace {

using namespace c6;
using namespace c6::initialization;
using enum GrantStep;
constexpr Hash settler_hash = 0xd0649d28;
constexpr Hash ancient = 0x10000, later = 0x20000, early = 0x30000;
constexpr movement::Id first = 65536, second = 131073;
constexpr PlotCoord center{18, 11}, west{17, 11};

void expect(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Effects, religion::FaithEffects, movement::Reporter {
    Configuration config;
    Processor processor;
    Random gameplay, map_random;
    Map map{44, 26, true, false};
    Initializer game{config, processor, gameplay, map_random, *this, &map};
    research::GameTechs techs;
    civics::GameCulture culture;
    policies::Rules policies;
    world::Religion faith;
    StartingGrants grants{game, techs, culture, policies, faith, *this, *this};
    std::vector<std::tuple<GrantStep, Id, Id>> events;
    std::vector<Step> steps;
    std::vector<Id> balances;
    std::vector<movement::Event> movement_events;
    std::map<Id, PlacementPlot> tiles;

    Fixture() {
        game.grants = &grants;
        config.start_era = ancient;
        config.sync_seed = 591941;
        config.map_seed = 917431;
        config.eras = {{ancient, 0}, {later, 2}, {early, 1}};
        config.start_eras = {{ancient, -4000}, {later, 400}, {early, -1000}};
        config.slots[0] = Slot{3, 0x1234, 0xabcd, major};
        game.players[0].location = center;
        game.players[0].era = 0;
        gameplay.Initialize(config.sync_seed);
        map_random.Initialize(config.map_seed);
        policies.governments.resize(1);
        techs.definitions = {{40, 0}, {40, 1}, {40, 2}, {40}};
        culture.definitions = {{40, 0}, {40, 1}, {40, 2}, {40}};
        techs.nodes = {{0}, {1}, {2}, {3}};
        culture.nodes = {{0}, {1}, {2}, {3}};
        techs.iteration = {2, 1, 3, 4, 0};
        culture.iteration = {0, 3, 1, -1, 2};
        techs.boosts = {{0, 50}};
        culture.boosts = {{0, 50}};
        grants.eras.resize(3);
        grants.types.resize(22);
        for (std::size_t i = 0; i < grants.types.size(); ++i) {
            auto& def = grants.types[i];
            def.hash = i == 0 ? settler_hash : 0x10000 + i;
            def.base_moves = 2;
            def.formation_class = i == 0 ? 1 : 2;
            def.sight = 2;
            def.combat = i == 0 ? 0 : 20;
            def.attack = i != 0;
            def.capture = i != 0;
        }
        grants.plot = [&](const StartingUnit&, const Map::Plot& p) {
            if (tiles.contains(p.index)) return tiles.at(p.index);
            PlacementPlot t;
            t.revealed = true;
            return t;
        };
        grants.dispatch = [&](GrantStep step, Id owner, StartingUnit* unit, Id value) {
            events.emplace_back(step, owner, unit ? static_cast<Id>(unit->id) : value);
        };
    }

    void Run(Step step, Id, Id) override { steps.push_back(step); }
    bool AIActive() const override { return false; }
    std::uint32_t ComponentCount() const override { return 0; }
    Id EngineLocalPlayer() const override { return 0; }
    Id HistoricalAgenda(Id) const override { return -1; }
    void SelectRandomAgendas(const RandomAgenda&, Id) override {}
    Script ResolveScriptPath() override { return Script::lua; }
    bool GenerateRandomMap() override { return true; }
    bool AssignStartingPositions() override { return false; }
    void ReportError(Error, Hash) override { throw std::runtime_error("setup failed"); }
    void Send(movement::Event event) override { movement_events.push_back(event); }
    bool CanTrain(Hash, Id) override { return false; }
    bool CanConstruct(Hash, Id) override { return false; }
    Id PurchaseCost(Hash, religion::FaithItem, Id, Id) override { return 0; }
    void NotifyPurchase(Id, religion::FaithItem, Id) override {}
    void Notify(Id, religion::FaithNotice) override {}
    void PurchaseSignal(Id, Id, Id) override {}
    void BalanceSignal(Id, Id value) override { balances.push_back(value); }
    void Report(Id, religion::FaithReport) override {}
};

void test_recorded_start() {
    Fixture f;
    f.config.slots[1] = f.config.slots[0];
    f.config.slots[0].position = center;
    f.config.slots[1].position = {28, 16};
    auto& era = f.grants.eras[0];
    era.gold = 10;
    era.major_melee = 20;
    era.major_units = {{0}, {21, 1, true}, {21, 1, true, true}};
    era.starting_civics = {-1, 0};
    era.governments = {{-1}, {0, true}, {0}};
    expect(f.game.InitializeNewGame(), "new game");
    expect(std::ranges::count(f.steps, Step::starting_state) == 0, "used bound grants");
    // early-new-game-attempt-49619.json, before PostInitialize. Positions
    // of the settlers are inputs. Map queries allow all six neighbors.
    for (Id owner : {0, 1}) {
        const auto& state = f.grants.players.at(owner);
        const auto& units = state.units;
        const PlotCoord start = owner == 0 ? center : PlotCoord{28, 16};
        const PlotCoord warrior = owner == 0 ? west : PlotCoord{27, 16};
        expect(units.size() == 2 && units.at(first).type == 0 && units.at(second).type == 21 &&
            units.at(first).operations.location == start &&
            units.at(second).operations.location == warrior && f.game.players[owner].city_order.empty(),
            "archived unit IDs, type indices and positions");
        for (auto id : {first, second}) {
            const auto& movement = state.movement;
            const auto& formation = movement.formations.at(id);
            const auto& member = movement.units.at(id);
            expect(member.type == units.at(id).type && member.owner == owner &&
                   member.original_owner == owner && member.layer == units.at(id).layer,
                   "eligibility and fuel queries see the granted unit");
            expect(movement.units.at(id).formation == id && formation.members.size() == 1 &&
                formation.members[0] == id && formation.remaining_q8 == 512 && formation.domain == 2 &&
                state.formation_locations.at(id) == units.at(id).operations.location,
                "archived formation IDs and moves");
        }
        expect(state.treasury.GetGoldBalance() == 2560 && state.max_melee == 20 &&
            state.policies.current == 0 && state.culture.queue == std::vector<Id>{0},
            "era grants reached live managers");
        expect(std::ranges::count(f.events, std::tuple{starting_unit, owner, Id(first)}) == 0 &&
               std::ranges::count(f.events, std::tuple{starting_unit, owner, Id(second)}) == 1,
               "extra starting signal only after first major");
        expect(std::ranges::equal(f.grants.occupants.GetUnits(start, 0),
            std::vector<Occupant>{{owner, first}}) &&
            f.grants.layer_zero_counts.at(f.map.GetPlotIndex(start)) == 1 &&
            f.grants.layer_zero_counts.at(f.map.GetPlotIndex(warrior)) == 1,
            "warrior removed from start");
    }
    expect(f.gameplay.calls == 0 && f.map_random.calls == 0, "ordinary placement uses no draws");
}

void test_previous() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    std::vector<std::pair<research::ResearchStep, Id>> trace;
    s.research_effects.dispatch = [&](research::ResearchStep step, Id tech) {
        expect(s.techs.acquired.at(tech), "acquisition flag before costs");
        trace.emplace_back(step, tech);
    };
    s.techs.acquired[2] = true;
    s.techs.queue = {0};
    s.culture.queue = {2};
    g.SetAllTechsByPreviousEra(0, 2);
    g.SetAllCivicsByPreviousEra(0, 2);
    expect(trace.empty() && f.events.empty(), "chronology one skips earlier rows");
    g.SetAllTechsByPreviousEra(0, 1);
    g.SetAllCivicsByPreviousEra(0, 1);
    using enum research::ResearchStep;
    expect(trace == decltype(trace){{unit_costs, 2}, {district_costs, 2}, {game_acquired, 2},
        {unit_costs, 0}, {district_costs, 0}, {game_acquired, 0}}, "tech order and repeated flag");
    expect(f.events == decltype(f.events){{game_civic, 0, 0}, {game_civic, 0, 2}, {player_civic, 0, 2}},
           "player signal only for last earlier civic");
    const std::vector<bool> earlier{true, false, true, false};
    expect(s.techs.acquired == earlier && s.culture.acquired == earlier &&
        s.techs.queue == std::vector<Id>{0} && s.culture.queue == std::vector<Id>{2} &&
        !s.culture.completed_this_turn, "raw earlier-era flags bypass completion");
    f.config.slots[63] = Slot{1, 0x1234, none, barbarian};
    f.game.players[63].era = 1;
    f.game.lists.alive = {63};
    expect(f.game.InitializePlayersFromStartPositions(false) && g.State(63).techs.acquired == earlier &&
        g.State(63).culture.acquired == earlier && g.State(63).units.empty(), "barbarian grants");
}

void test_previous_boosts() {
    Fixture f;
    auto& grants = f.grants;
    research::BoostManager boosts;
    grants.boost_manager = &boosts;
    research::BoostWorld world{f.techs, f.culture, {{10, 0, -1, -1, 1}, {39, -1, 2, 1}}};
    world.player = [&](Id id) { return grants.FindBoostPlayer(id); };
    boosts.Initialize(&world);
    boosts.Reset();
    f.techs.boosts = {{1, 50}};
    f.culture.boosts = {{1, 50}};
    f.culture.InitializeNewGame(f.gameplay);
    f.techs.InitializeNewGame(f.gameplay);
    expect(!grants.FindBoostPlayer(0), "uncreated slot has no boost recipient");
    f.config.slots[63] = Slot{1, 0x1234, none, barbarian};
    for (Id owner : {0, 63}) {
        grants.SetAllTechsByPreviousEra(owner, 1);
        grants.SetAllCivicsByPreviousEra(owner, 1);
        auto& state = grants.State(owner);
        expect(state.techs.acquired[0] && state.culture.acquired[2], "earlier era grants");
        const auto progress = owner == 0 ? 5120 : 0;
        expect(state.techs.progress_q8[1] == progress && state.culture.progress_q8[1] == progress,
               "earlier-era signals boost both managers except for barbarians");
    }
    expect(!f.gameplay.calls, "fixed graphs and triggered boosts do not draw");
}

void test_boosts_and_balances() {
    Fixture f;
    auto& g = f.grants;
    auto& state = g.State(0);
    f.game.players[0].era = 1;
    g.eras[0].boosted_civics = {-1, 0};
    g.eras[0].boosted_techs = {-1, 0};
    g.eras[1].boosted_civics = {1};
    g.eras[1].boosted_techs = {1};
    f.config.start_era = none;
    g.BoostCivics(0);
    g.BoostTechs(0);
    expect(!state.techs.boost_triggered[0] && !state.culture.boost_triggered[0], "missing era");
    f.config.start_era = ancient;
    int signals = 0;
    state.research_effects.boost = [&](research::BoostReport, Id tech, Id before, Id source) {
        expect(tech == 0 && before == 0 && source == -1 && state.culture.boost_triggered[0],
               "configured civic before technology boost, source minus one");
        ++signals;
    };
    g.BoostCivics(0);
    g.BoostTechs(0);
    expect(signals == 2 && state.techs.progress_q8[0] == 5120 && state.culture.progress_q8[0] == 5120 &&
        !state.techs.boost_triggered[1] && !state.culture.boost_triggered[1], "configured boost rows");
    auto& era = g.eras[1];
    era.gold = 7;
    era.faith = 3;
    era.major_melee = 5;
    era.major_ranged = 8;
    era.diplo_vp = 2;
    era.major_units = {{0}};
    f.game.players[0].city_order = {3};
    state.UpdateMaxMeleeStrengthTrained(9);
    state.UpdateMaxMeleeStrengthTrained(6);
    state.UpdateMaxRangedStrengthTrained(1);
    state.UpdateMaxRangedStrengthTrained(0);
    expect(state.max_melee == 9 && state.max_ranged == 1, "trained maxima");
    state.treasury.SetGoldBalance(12);
    f.faith.players[0].faith_q8 = 14;
    g.economic = Economic{150};
    expect(g.AdjustForGameSpeed(7) == 10 && g.AdjustForGameSpeed(-3) == -5, "speed truncation");
    g.InitializeStartingState(0);
    expect(state.treasury.GetGoldBalance() == 2572 && f.balances == std::vector<Id>{1038} &&
        state.units.empty() && state.other_diplo_vp_q8 == 512 && state.max_ranged == 8 &&
        state.techs.acquired[0] && state.culture.acquired[0], "existing city skips units only");
    f.game.players[0].era = -1;
    g.InitializeStartingState(0);
    expect(state.treasury.GetGoldBalance() == 2572 && f.balances.size() == 1, "no era exits");
}

void test_upgrade() {
    Fixture f;
    auto& g = f.grants;
    auto& state = g.State(0);
    g.types[0].upgrades = {-1, 1, 8};
    g.types[1].tech = 0;
    g.types[1].civic = 0;
    g.types[1].upgrades = {2};
    state.build_units[1] = -1;
    state.build_units[2] = 3;
    expect(state.GetBuildUnit(-2) == -1 && state.GetBuildUnit(2) == 3 &&
        g.GetNextUpgrade(0, g.types[0]) == 1 && g.GetNextUpgrade(0, 1) == 3 &&
        g.GetNextUpgrade(0, -1) == -1, "first reference, missing replacement fallback");
    expect(!g.HasPrerequisites(0, g.types[1]) && g.GetAvailableUpgrade(0, g.types[0]) == -1,
        "unmet technology");
    state.techs.acquired[0] = true;
    expect(!g.HasPrerequisites(0, g.types[1]), "unmet civic");
    state.culture.acquired[0] = true;
    expect(g.HasPrerequisites(0, g.types[1]) && !g.CheckForUnitUpgradeCycle(0, g.types[1]) &&
        g.GetAvailableUpgrade(0, g.types[0]) == 3, "highest available upgrade");
    g.types[3].upgrades = {1};
    expect(g.CheckForUnitUpgradeCycle(0, g.types[1]) && g.GetAvailableUpgrade(0, g.types[0]) == 1,
        "cycle accepts immediate upgrade");
    g.types[3].upgrades.clear();
    state.build_units[3] = 4;
    f.config.slots[0].status = 1;
    f.game.players[0].difficulty = 6;
    state.ChangeAddOnDistrictFounding(100, settler_hash, -1);
    expect(state.on_district[100][settler_hash] == none, "unsigned deferred count");
    g.eras[0].major_units = {{-1}, {0, 1, false, true, 100, 3, 0.5f},
        {0, 2, false, true, 101, 3, -0.5f}, {0, 1, false, false, {}, 7},
        {5}, {0, 1, true, true}, {0}};
    // First actual unit bypasses the forced alternate. Second conflicts by formation class.
    state.build_units[5] = -1;
    g.InitializeStartingState(0);
    expect(state.on_district[100][settler_hash] == 1 && state.on_district.at(101).at(settler_hash) == 0,
        "floor both difficulty deltas, including zero deferred quantity");
    expect(state.units.size() == 2 && state.units.at(first).type == 4 &&
        state.units.at(first).operations.location == center && state.units.at(second).operations.location == west,
        "build mapping, creation failure and first-success rule");
    g.InitializeStartingState(0);
    expect(state.units.size() == 2 && state.on_district[100][settler_hash] == 1,
        "existing units skip new grants");
}

void test_minor() {
    Fixture f;
    auto& g = f.grants;
    f.config.slots[0].level = 0x123456;
    f.game.players[0].difficulty = 5;
    auto& era = g.eras[0];
    era.minor_melee = 25;
    era.minor_ranged = 7;
    era.diplo_vp = 3;
    era.minor_bonus = {{1, 1, false, true}, {1, 2, false, false, 20, 4, 1}};
    g.types[1].upgrades = {4};
    g.types[0].hash = 0x123;
    g.InitializeStartingState(0);
    auto& s = g.State(0);
    expect(s.units.empty() && s.on_district.empty() && s.max_melee == 25 && s.max_ranged == 7 &&
           s.other_diplo_vp_q8 == 0, "missing settler skips all minor units");
    g.types[0].hash = settler_hash;
    s.build_units[0] = 10;
    s.build_units[1] = 2;
    g.InitializeStartingState(0);
    expect(s.units.at(first).type == 0 && s.units.at(second).type == 2 &&
        s.units.at(second).operations.location == west && s.on_district.at(20).at(g.types[1].hash) == 3,
        "minor settler by hash and bonus without upgrade");
    expect(std::ranges::count(f.events, std::tuple{starting_unit, 0, Id(first)}) == 1 &&
        std::ranges::count(f.events, std::tuple{starting_unit, 0, Id(second)}) == 1,
        "minor starting signals include settler");
}

void test_lookup() {
    Fixture f;
    auto& g = f.grants;
    expect(MakeHash("") == none && MakeHash("UNIT_SETTLER") == settler_hash &&
        MakeHash("unit_settler") != settler_hash && MakeHash("UNIT_SETTLER\0other") == settler_hash,
        "case-sensitive CRC and NUL termination");
    g.types[4].hash = 1;
    g.types[3].hash = settler_hash;
    expect(g.FindUnitDefinition(1) == &g.types[1] && g.FindUnitDefinition(settler_hash) == &g.types[3] &&
        !g.FindUnitDefinition(9999), "numeric lookup precedes hash, newest collision wins");
    expect(!g.InitUnitByName(0, "missing", center), "unknown name");
    auto* unit = g.InitUnitByName(0, "UNIT_SETTLER", center);
    auto& s = g.State(0);
    expect(unit && unit->GetType() == 3 && s.MatchesType(*unit, 3) && !s.MatchesType(*unit, 0) &&
        s.Find(3) == unit && !s.Find(static_cast<Id>(settler_hash)), "raw unit type comparison");
    expect(unit->IsHuman(f.game), "current owner is human");
    f.config.slots[0].status = 1;
    expect(!unit->IsHuman(f.game), "owner control changes apply to existing units");
    f.config.slots[1].status = 3;
    expect(g.Create(1, 1)->IsHuman(f.game), "each owner has independent control");
    const auto& espionage = unit->GetEspionage();
    expect(&espionage == &unit->operations && teleport_operations::GetOperation(espionage) == -1,
           "unit has espionage state even when not a spy");
    unit->operations.espionage_operation = 7;
    expect(teleport_operations::GetOperation(espionage) == 7, "borrowed espionage reflects mission changes");
    unit->type = -1;
    expect(unit->GetType() == -1 && s.Find(-1) == unit, "missing type sentinel passes through");
}

void test_formation_strength() {
    Fixture f;
    auto& player = f.grants.State(0);
    expect(!player.GetModifiedArmyCorpsStrength(false, false), "no formation bonus by default");
    player.SetModifiedArmyCorpsStrength(false, false, -8);
    player.SetModifiedArmyCorpsStrength(false, true, 10);
    player.SetModifiedArmyCorpsStrength(false, true, 5);
    player.SetModifiedArmyCorpsStrength(true, false, INT32_MAX);
    expect(player.GetModifiedArmyCorpsStrength(false, false) == -8 &&
           player.GetModifiedArmyCorpsStrength(false, true) == 15 &&
           player.GetModifiedArmyCorpsStrength(true, false) == INT32_MAX &&
           player.GetModifiedArmyCorpsStrength(true, true) == 0, "rank and domain select four signed words");
    player.SetModifiedArmyCorpsStrength(true, false, 1);
    expect(player.GetModifiedArmyCorpsStrength(true, false) == INT32_MIN &&
           !f.grants.State(1).GetModifiedArmyCorpsStrength(true, false), "addition wraps per owner");
}

void test_base_promotions() {
    Fixture f;
    auto& g = f.grants;
    auto& state = g.State(0);
    const PromotionUnitType types[]{{10, 1, "a"}, {10, 2, "a"}, {8, 0, "b"}, {9, -2, "c"}};
    const PromotionType defs[]{{10, {}, "a"}, {8, {}, "b"}, {10, {0}, "a"},
                                {10, {}, "collision"}, {9, {}, "c"}};
    PlayerPromotions player{f.gameplay, 5, types, defs, {0, 1}, {{4, 1}}, {{4, 6}}};
    state.base_promotions = {{1, 2, 4}};
    player.ResetPromotionChoices(state);
    expect(player.unlimited.empty() && player.proposed.empty() && state.base_promotions.empty() &&
           player.selections == std::vector<RandomPromotionSelection>{{0, 0}, {2, 0}, {0, 0}, {2, 0}},
           "reset repeats rows per random unit type, comparing class names");
    player.SetPromotionSelected(5, 2, false);
    expect(player.selections[1].count == 1 && player.selections[3].count == 0, "first selection only");
    expect(!state.ChangeBasePromotionCount(-1, 1, 3) && !state.ChangeBasePromotionCount(0, -1, 3) &&
           !state.ChangeBasePromotionCount(1, 2, 0) && !state.ChangeBasePromotionCount(1, 2, -1),
           "invalid and nonpositive inserts");
    expect(state.ChangeBasePromotionCount(1, 2, 2) && state.ChangeBasePromotionCount(1, 2, 1) &&
           state.ChangeBasePromotionCount(1, 2, -1) && state.base_promotions.size() == 1 &&
           state.base_promotions[0].count == 2 && state.HasBasePromotion(1, 2) &&
           !state.HasBasePromotion(0, 2), "matched count is changed on a temporary copy");
    state.base_promotions.push_back({1, 0, 0});
    state.base_promotions.push_back({0, 2, 3});
    expect(state.HasBasePromotion(1, 0) && g.GetUnitBasePromotions(0, 1) == std::vector{2, 0} &&
           g.GetUnitBasePromotions(0, -1).empty() && g.GetUnitBasePromotions(0, 22).empty(),
           "membership and ordered query include zero counts");
    expect(state.ChangeBasePromotionCount(1, 2, -2) && !state.HasBasePromotion(0, 2) &&
           state.HasBasePromotion(1, 2), "stack-copy erase decrements end on Linux");

    player.ResetPromotionChoices(state);
    std::map<Hash, std::pair<bool, bool>> readiness;
    std::map<Hash, UnitExperience> views;
    std::vector<std::pair<Hash, Id>> promoted;
    g.experience = [&](StartingUnit& unit) -> UnitExperience& {
        auto& flags = readiness[unit.id];
        auto [it, created] = views.try_emplace(unit.id, unit, unit.health, player, flags.first, flags.second);
        if (created) it->second.promoted = [&, id = unit.id](int index) {
            expect(views.at(id).HasPromotion(index), "grant committed before subscriber");
            promoted.emplace_back(id, index);
        };
        return it->second;
    };
    auto& a = *g.Create(0, 1);
    auto& b = *g.Create(0, 2);
    auto& c = *g.Create(0, 1);
    c.promotions.insert(3);
    state.base_promotions = {{2, 1, 1}, {1, 0, 0}};
    g.AssignBasePromotionsToUnits(0);
    expect(promoted == decltype(promoted){{b.id, 1}}, "skip nonpositive grant and match unit type");
    expect(!player.AddRandomBasePromotion(g, 0, -1) && !player.AddRandomBasePromotion(g, 0, 2) &&
           !f.gameplay.calls, "empty or sentinel skips draw and assignment");
    expect(player.AddRandomBasePromotion(g, 0, 1) && f.gameplay.calls == 1 &&
           f.gameplay.seed == 0xaebbbb9a && state.HasBasePromotion(1, 3) &&
           promoted == decltype(promoted){{b.id, 1}, {a.id, 3}},
           "draw by class hash, excluding zero counts and skipping owned promotion");
    PlayerUnitsGrantRandomBasePromotion effect;
    expect(effect.Initialize({}) && effect.type == -1 && effect.Apply(player, g, 0) && !effect.Remove() &&
           f.gameplay.calls == 1, "one-way effect succeeds on missing definition");
    expect(effect.Initialize(1) && effect.Apply(player, g, 0) && f.gameplay.calls == 2 &&
           f.gameplay.seed == 0xcc33fccb && g.GetUnitBasePromotions(0, 1) == std::vector{0, 3, 2} &&
           promoted == decltype(promoted){{b.id, 1}, {a.id, 3}, {a.id, 2}, {c.id, 2}},
           "singleton draws once and assigns in slot order without prerequisites");
    expect(!player.AddRandomBasePromotion(g, 0, 1) && effect.Apply(player, g, 0) &&
           f.gameplay.calls == 2 && promoted.size() == 4, "no grant when all candidates exhausted");
    g.types[1].initial_level = 4;
    auto& d = *g.Create(0, 1);
    auto& xp = views.at(d.id);
    expect(xp.GetPromotions() == std::vector{2, 3} && xp.level == 1 && xp.points == 15 &&
           xp.can_promote && xp.notify_needed && xp.at_threshold && player.proposed.size() == 2 &&
           f.gameplay.calls == 6 && !f.map_random.calls,
           "future units receive base grants then one threshold and a full shuffle");
    expect(promoted.size() == 6 && promoted[4] == std::pair{d.id, 3} && promoted[5] == std::pair{d.id, 2},
           "base promotions applied in insertion order");

    Fixture hostile;
    hostile.processor.players[0].valid = true;
    hostile.config.slots[0].level = barbarian;
    hostile.grants.types[1].initial_level = 2;
    PlayerPromotions barred{hostile.gameplay, 5, types, defs};
    barred.ResetPromotionChoices(hostile.grants.State(0));
    std::optional<UnitExperience> rejected;
    bool ready = false, notify = false;
    hostile.grants.experience = [&](StartingUnit& unit) -> UnitExperience& {
        return rejected.emplace(unit, unit.health, barred, ready, notify);
    };
    auto* unit = hostile.grants.Create(0, 1);
    expect(unit && unit->health.barbarian && !ready && !notify && !rejected->points &&
           !hostile.gameplay.calls && barred.proposed.empty(), "barbarian rejects starting experience");
}

void test_unit_creation() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    auto& def = g.types[1];
    def.range = 1;
    def.park_charges = 1;
    def.build_charges = 3;
    def.disaster_charges = 2;
    def.zoc = true;
    def.initial_level = 3;
    s.base_promotions = {{0, 2, 1}, {1, 3, 0}, {1, 4, 1}, {1, 4, 2}};
    expect(!g.Create(0, none) && !g.InitUnit(0, -1, center) && !g.InitUnit(0, center, none) &&
           f.events.empty(), "missing type has no signals or ID");
    auto* unit = g.Create(0, def.hash);
    expect(unit && unit->id == first && !unit->operations.location.IsValid() &&
        unit->build_charges == 3 && unit->park_charges == 1 && unit->disaster_charges == 2 &&
        unit->military_formation == 0 && unit->sight == 2 && unit->range == 1 && unit->zoc &&
        unit->promotions == std::set<Id>{4} && s.peak_units == 1, "initial unit fields");
    expect(f.events == decltype(f.events){{initial_abilities, 0, first}, {promotion, 0, first},
        {initial_experience, 0, first}, {game_unit, 0, first}, {player_unit, 0, first}},
        "unit initialization sequence");
    g.AssignBasePromotions(nullptr);
    s.base_promotions.push_back({1, 8, 1});
    g.AssignBasePromotions(unit);
    expect(unit->promotions == std::set<Id>{4, 8} && f.events.size() == 6, "promotion gating");
    StartingUnit direct{0, 0, second};
    s.movement.units.try_emplace(second);
    expect(g.InitializeUnit(direct) && direct.military_formation == -1 &&
        s.movement.units.at(second).remaining_q8 == 512, "direct initialization");
    g.CreateFormation(direct);
    expect(s.movement.formations.at(second).members == std::vector<movement::Id>{second} &&
        s.movement.units.at(second).formation == second && !f.movement_events.empty(), "new formation");

    Fixture h;
    auto& grants = h.grants;
    h.tiles[h.map.GetPlotIndex(center)].impassable = true;
    auto* rejected = grants.InitUnit(0, 1, center);
    expect(rejected && rejected->id == first && rejected->operations.location == invalid &&
           grants.occupants.layers.empty(), "failed placement preserves created unit");
    auto* unplaced = grants.InitUnit(0, invalid, settler_hash);
    expect(unplaced && unplaced->operations.location == invalid && unplaced->id == second,
           "invalid location skips Set");
    grants.Set(*unplaced, west, true);
    grants.Set(*rejected, center, false);
    h.game.players[0].location = invalid;
    h.game.lists.alive = {0};
    expect(h.game.InitializePlayersFromStartPositions(false) && h.game.players[0].location == center,
        "raw hash misses numeric settler index and falls back to first live unit");
}

void test_layers() {
    Fixture f;
    auto& container = f.grants.occupants;
    auto& layer = container.AddLayer(8, f.map);
    const Occupant a{0, first}, b{1, first};
    const auto index = static_cast<Hash>(f.map.GetPlotIndex(center));
    expect(&layer == &container.AddLayer(8, f.map) && container.layers.size() == 1,
        "reuse existing layer");
    expect(!layer.Get(none) && !layer.Get(center) && !layer.Add(a, none) && layer.plots.empty(),
        "absent grid cells");
    expect(layer.Add(a, index) && layer.Add(a, center) && layer.Add(b, center) &&
        layer.Get(center) == layer.Get(index) && *layer.Get(index) == std::vector<Occupant>{a, b},
        "ordered unique components");
    expect(layer.Remove(a, center) && !layer.Remove(a, center) && layer.Get(center)->front() == b &&
        layer.Remove(b, center) && !layer.Get(center), "last removal frees cell");
    container.AddUnit(a, center, 8, f.map);
    container.AddUnit(a, center, 3, f.map);
    expect(container.GetUnits(center, -1).empty() && container.GetUnits(center, 3).front() == a &&
        container.RemoveUnit(a, center, 9) == -1 && container.RemoveUnit(a, center, -1) == 3 &&
        container.GetUnits(center, 8).empty() && container.GetUnits(center, 3).empty(),
        "wildcard removes across layers and returns the last match in insertion order");
    container.AddUnit(b, center, 8, f.map);
    expect(container.RemoveUnit(b, center, 8) == 8, "targeted removal");
}

void test_layer_queries() {
    Fixture f;
    auto& grid = f.grants.occupants;
    const auto& read = grid;
    const Occupant a{0, first}, b{1, first};
    std::vector<Occupant> ids{b, a, b};
    const auto& view = ids;
    expect(FindOccupant(ids, b) == ids.data() && FindOccupant(view, a) == ids.data() + 1 &&
           RemoveOccupant(ids, b) && ids == std::vector<Occupant>{a, b} &&
           !RemoveOccupant(ids, {1, second}), "component lookup and first match erase");
    const Hash width = f.map.GetGridWidth(), height = f.map.GetGridHeight();
    grid.Initialize(width, height);
    expect(grid.GetUnitCount(center) == 0 && !grid.FindLayer(0), "empty container");
    auto& layer = grid.AddLayer(8, f.map);
    grid.AddUnit(a, center, 0, f.map);
    grid.Initialize(width, height);
    const auto [x, y] = center;
    expect(layer.GetID() == 8 && layer.GetWidth() == width && layer.GetHeight() == height &&
           !layer.GetAllocationCount() && grid.GetLayerCount() == 2 && grid.FindLayer(8) == &layer &&
           read.FindLayer(8) == &layer && !read.FindLayer(7), "reuse based on first layer only");
    expect(grid.GetLayerIDIndex(0) == 1 && grid.GetLayerIDIndex(7) == -1 &&
           grid.GetLayerIndexID(0) == 8 && grid.GetLayerIndexID(-1) == -1 && grid.GetLayerIndexID(2) == -1,
           "layer IDs and insertion indices");
    expect(grid.GetUnits(center).size() == 1 && grid.GetUnitCount(center) == 0 &&
           grid.GetUnits(x, y, 0).size() == 1 && grid.GetUnits(center, 0).front() == a,
           "implicit units select layer zero, implicit count selects the first grid");
    grid.AddUnit(b, center, 8, f.map);
    grid.AddUnit(a, center, 8, f.map);
    expect(layer.Contains(a, x, y) && !layer.Contains(a, -1, 0) && layer.GetAllocationCount() == 1 &&
           grid.IsUnitAt(b, x, y, -1) && !grid.IsUnitAt(b, x, y, 0) && !grid.IsUnitAt(b, x, y, 3) &&
           grid.GetUnitLayerID(a, x, y) == 8 && grid.GetUnitLayerID(a, 0, 0) == -1,
           "one allocation per plot, first containing layer wins");
    expect(grid.GetUnits(x, y, &layer).size() == 2 && grid.GetUnits(center, &layer).front() == b &&
           grid.GetUnits(x, y, nullptr).empty() && grid.GetUnitCount(x, y) == 2 &&
           grid.GetUnitCount(x, y, 0) == 1 && grid.GetUnitCount(center, 8) == 2 &&
           !grid.GetUnitCount(center, -1) && grid.GetUnitCountByIndex(center, 1) == 1 &&
           grid.GetUnitCountByIndex(x, y, 0) == 2 && !grid.GetUnitCountByIndex(x, y, 2),
           "counts, resolved grids and missing layers");
    layer.Clear(x, y);
    expect(!layer.Get(center) && layer.GetAllocationCount() == 1, "single-cell clear retains counter");
    layer.Clear();
    expect(layer.GetAllocationCount() == 0, "whole grid clear resets counter");
    grid.Clear();
    expect(grid.GetLayerCount() == 2 && grid.GetUnits(center).empty(), "clear retains layers");
    grid.AddUnit(b, center, 8, f.map);
    grid.Initialize(width, height);
    expect(!grid.GetLayerCount(), "live first grid forces recreation");
    grid.AddLayer(0, f.map);
    grid.Initialize(width + 1, height);
    expect(!grid.GetLayerCount() && grid.width == width + 1u, "dimension change");
    grid.AddLayer(0, f.map);
    grid.DestroyLayers();
    expect(grid.layers.empty(), "destroy layers");
    grid.AddLayer(0, f.map);
    grid.Uninitialize();
    expect(grid.layers.empty(), "uninitialize layers");
}

void test_placement() {
    Fixture f;
    auto& g = f.grants;
    auto* unit = g.InitUnit(0, 1, center);
    auto* other = g.InitUnit(0, 2, west);
    auto& moving = g.State(0).movement.units.at(first);
    expect(g.AreSameFormationClass(&g.types[1], &g.types[2]) &&
        !g.AreSameFormationClass(nullptr, &g.types[0]) && g.AreUnitsOfSameType(*unit, *other, true),
        "formation class match");
    g.types[2].domain = 0;
    expect(!g.AreTheSameType(1, 2), "distinct domains");
    g.types[2].domain = 4;
    expect(g.AreTheSameType(1, 2) && g.AreTheSameType(2, 1), "hover wildcard");
    g.types[1].domain = 1;
    expect(!g.AreTheSameType(1, 2), "air excluded");
    g.types[1].domain = 2;
    g.types[2].domain = 2;
    g.types[2].trader = true;
    expect(!g.AreTheSameType(1, 2) && !g.AreTheSameType(-1, 2) && !g.AreTheSameType(0, 1),
           "trade route, invalid and differing class");
    g.types[2].trader = false;
    g.SetInvalidTerrain(moving, 3);
    expect(g.GetInvalidTerrain(moving, 16) && g.GetInvalidTerrain(moving, 3) &&
        !g.GetInvalidTerrain(moving, -1) && !g.GetInvalidTerrain(moving, 17), "terrain table");
    PlotCoord result = invalid;
    expect(g.IsValidLocation(*unit, center, 0, &result, 0) == 1 && result == center &&
        g.FindAlternateLocation(*unit, center, 0, false)->location == center, "valid center");
    expect(g.FindAlternateLocation(*unit, center, 1, true)->location != west, "occupied alternate");
    for (Id i = 0; i < static_cast<Id>(f.map.GetPlotCount()); ++i) f.tiles[i] = {};
    auto& tile = f.tiles[f.map.GetPlotIndex(west)];
    tile.revealed = true;
    result = invalid;
    expect(!g.IsValidLocation(*unit, center, 0x20, &result, 1) && result == invalid,
           "occupied or unrevealed alternates");
    tile.terrain = 3;
    expect(!g.IsValidLocation(*unit, west, 0, &result, 1) && g.Set(*unit, west, true) == 0 &&
        unit->operations.location == center, "invalid terrain rejects without movement");
    tile.terrain = 0;
    tile.area = 1;
    tile.fortification = 3;
    expect(g.Set(*other, {19, 11}, false) == 1, "second unit relocated");
    const PlotCoord far{16, 11};
    f.tiles[f.map.GetPlotIndex(far)].revealed = true;
    expect(g.IsValidLocation(*unit, center, 0x20, &result, 1) == 2 && result == west &&
        g.IsValidLocation(*unit, center, 0x20, &result, 2) == 2 && result == far,
        "minor radius one, major radius two and triple cost across areas");
    tile.owner = 1;
    tile.borders_closed = true;
    expect(!g.IsValidLocation(*unit, west, 0, nullptr, 0), "foreign borders");
    tile.war = true;
    tile.defensible = true;
    expect(!g.IsValidLocation(*unit, west, 0x40, nullptr, 0), "defensible enemy district");
    tile.owner = -1;
    tile.water = true;
    expect(!g.IsValidLocation(*unit, west, 0, nullptr, 0), "cannot embark");
    moving.can_embark = true;
    expect(g.Set(*unit, west, true) == 1 && unit->operations.fortify_turns == 3 &&
        moving.embarked && g.State(0).formation_locations[first] == west, "placement effects");
    expect(f.gameplay.calls == 0 && f.map_random.calls == 0, "search and ties use no RNG");
}

void test_scalar_placement() {
    Fixture f;
    auto& grants = f.grants;
    auto& unit = *grants.InitUnit(0, 1, center);
    auto& state = grants.State(0);
    const auto east = PlotCoord{19, 11};
    for (Id i = 0; i < static_cast<Id>(f.map.GetPlotCount()); ++i) f.tiles[i] = {};
    f.tiles[f.map.GetPlotIndex(west)].revealed = true;
    f.tiles[f.map.GetPlotIndex(east)].impassable = true;
    f.events.clear();
    expect(!grants.Set(unit, east.x, east.y, 1, 0) && unit.operations.location == center &&
           state.formation_locations.at(first) == center && f.events.empty(), "rejection leaves placement intact");
    expect(grants.Set(unit, east.x, east.y, 1, 0x10) == 2 && unit.operations.location == west &&
           state.formation_locations.at(first) == west && grants.occupants.GetUnitCount(center) == 0 &&
           grants.occupants.GetUnitCount(west) == 1, "validation selects and returns an alternate");
    expect(grants.Set(unit, east.x, east.y, 0x80000000u, 0x20) == 1 &&
           unit.operations.location == east, "without option one, validation flags are ignored");
    expect(grants.Set(unit, center.x, center.y, 1, 0x20) == 2 && unit.operations.location == west &&
           f.gameplay.calls == 0 && f.map_random.calls == 0, "forced alternate and no random draws");
}

void test_placement_effects() {
    Fixture f;
    auto& g = f.grants;
    auto& unit = *g.InitUnit(0, 1, center);
    auto& player = g.State(0);
    auto& moving = player.movement.units.at(unit.id);
    auto& orders = unit.operations;
    auto& tile = f.tiles[f.map.GetPlotIndex(west)];
    tile.building_fortification = {6, 0, 2, -1};
    f.events.clear();
    g.check_siege = [&](PlotCoord location, Id owner) {
        expect(location == unit.operations.location && owner == unit.owner &&
               std::get<0>(f.events.back()) == entry_effects, "siege follows placement signal");
    };
    expect(g.Set(unit, west, 3) == 1 && orders.GetNeedsMovementCompletion() &&
           orders.fortify_turns == 2, "adjacent step defers completion, last positive building wins");
    auto& port = f.tiles[f.map.GetPlotIndex(center)];
    port.water = true;
    port.improvement = port.improvement_pillaged = true;
    port.fortification = 4;
    port.building_fortification = {7};
    moving.can_embark = true;
    std::vector<bool> transitions;
    g.embark_changed = [&](StartingUnit& current, bool value, bool placed) {
        expect(&current == &unit && current.health.embarked == value && moving.embarked == value &&
               placed && !orders.GetNeedsMovementCompletion() &&
               g.occupants.GetUnitCount(current.operations.location) == 1,
               "placement and completion precede embark rule");
        transitions.push_back(value);
    };
    f.events.clear();
    expect(g.Set(unit, center, 3) == 1 && moving.embarked && !orders.GetNeedsMovementCompletion() &&
           !orders.fortify_turns && transitions == std::vector<bool>{true},
           "embark completes immediately and pillaged improvement excludes buildings");
    expect(f.events == decltype(f.events){{movement_completed, 0, first}, {movement_completed, 0, first},
           {sight, 0, first}, {improvement_moved, 0, first}, {entry_effects, 0, first}},
           "old then current movement completed before sight");
    moving.can_embark = false;
    expect(g.Set(unit, center, 0) == 1 && moving.embarked && transitions.size() == 1,
           "already embarked stays embarked on water when capability expires");
    port.city_domain_valid = true;
    expect(g.Set(unit, center, 1) == 1 && !moving.embarked &&
           transitions == std::vector<bool>{true, false}, "valid water city disembarks");
    const PlotCoord far{22, 11};
    expect(g.Set(unit, far, 2) == 1 && !orders.GetNeedsMovementCompletion() &&
           g.Set(unit, west, 4) == 1 && orders.GetNeedsMovementCompletion(),
           "nonadjacent land step requires bit two for deferred completion");
    moving.domain = 1;
    expect(g.Set(unit, far, 10) == 1 && orders.GetNeedsMovementCompletion(),
           "air movement can defer across nonadjacent plots");
    g.locally_visible = [&](const StartingUnit& current, PlotCoord position, bool arriving) {
        expect(current.operations.location == position && g.occupants.GetUnitCount(position) == 1,
               "visibility reads occupied plots");
        return !arriving;
    };
    expect(g.Set(unit, center, 2) == 1 && !orders.GetNeedsMovementCompletion(),
           "loss of visibility completes a deferred move");
    g.locally_visible = {};
    f.events.clear();
    g.dispatch = [&](GrantStep step, Id, StartingUnit* active, Id previous) {
        expect(step == remove_sight && active == &unit && previous == f.map.GetPlotIndex(center) &&
               orders.location == center && !g.occupants.GetUnitCount(center),
               "sight removal occurs after unlinking but before coordinate write");
        f.events.emplace_back(step, 0, first);
    };
    expect(g.Set(unit, invalid, 0) == 1 && orders.location == invalid &&
           player.formation_locations.at(first) == invalid && f.events.size() == 1 &&
           g.layer_zero_counts.at(f.map.GetPlotIndex(center)) == 0, "off-map set skips all arrival effects");
    f.game.map = nullptr;
    g.dispatch = [&](GrantStep step, Id, StartingUnit*, Id previous) {
        expect(step == entry_effects && previous == -1 && orders.location == center,
               "mapless placement dispatches only the location signal");
        f.events.emplace_back(step, 0, first);
    };
    expect(g.Set(unit, center, 0) == 1 && f.events.size() == 2 && !g.occupants.GetUnitCount(center) &&
           player.formation_locations.at(first) == invalid && !f.gameplay.calls && !f.map_random.calls,
           "mapless placement updates only the unit");
}

void test_water_search() {
    Fixture f;
    auto& g = f.grants;
    g.types[1].domain = 0;
    auto* ship = g.InitUnit(0, 1, center);
    expect(ship && ship->operations.location == invalid, "ship rejected on land");
    f.tiles[f.map.GetPlotIndex(west)] = {.area = 2, .revealed = true, .water = true};
    const PlotCoord east{19, 11};
    f.tiles[f.map.GetPlotIndex(east)] = {.area = 3, .revealed = true, .water = true};
    g.closest_water = [&](PlotCoord origin, Id radius, Id area) {
        expect(origin == center && radius == 31 && area == -1, "closest water query");
        return east;
    };
    expect(g.FindAlternateLocation(*ship, center, 1, true)->location == east,
        "closest water area for sea origin on land");
    g.occupants.AddUnit({1, first}, east, 0, f.map);
    PlotCoord result = invalid;
    expect(g.IsValidLocation(*ship, center, 0x10, &result, 1) == 2 && result == west &&
        !g.IsValidLocation(*ship, center, 0x10, nullptr, 1), "foreign unit and absent result");
}

void test_names() {
    Fixture f;
    auto& g = f.grants;
    auto& s = g.State(0);
    expect(g.GetNextCitizenNameIndex(0, 0) == -1 && f.gameplay.calls == 0, "empty collection");
    const std::array<WeightedChoice, 3> choices{{{3, 2}, {6, 1}, {9, 1}}};
    expect(g.GetTotalWeight(choices) == 4 && g.ChooseByWeight(choices) == 6 &&
        f.gameplay.seed == 2931538842u && f.gameplay.calls == 1, "weighted gameplay draw");
    s.names = {{false, false}, {true, false}, {false, true}, {true, true}};
    s.name_counts = {0, 2, 0, 1};
    expect(g.GetNextCitizenNameIndex(0, 0) == 2 && g.GetNextCitizenNameIndex(0, 3) == 1 &&
        s.name_counts == std::vector<std::int16_t>{0, 3, 1, 1} && f.gameplay.calls == 3,
        "least-used pool, single candidate still draws");
    g.types[1].archaeologist = true;
    Id observed = -1;
    g.dispatch = [&](GrantStep step, Id, StartingUnit* unit, Id) {
        if (step == game_unit) observed = unit->citizen_name;
    };
    expect(g.Create(0, g.types[1].hash)->citizen_name == 0 && observed == 0 &&
        f.gameplay.calls == 4 && f.gameplay.seed == 2847335361u && f.map_random.calls == 0,
        "citizen draw before creation signals");
    for (Id source = 1; source <= 6; ++source) {
        const auto name = s.names.at(g.GetNextCitizenNameIndex(0, source));
        expect(name.female == (source % 2 == 1) && (source <= 2 || name.modern == (source >= 5)),
            "source-specific name eligibility");
    }
}

} // namespace

int main() {
    try {
        test_recorded_start();
        test_previous();
        test_previous_boosts();
        test_boosts_and_balances();
        test_upgrade();
        test_minor();
        test_lookup();
        test_formation_strength();
        test_base_promotions();
        test_unit_creation();
        test_layers();
        test_layer_queries();
        test_placement();
        test_scalar_placement();
        test_placement_effects();
        test_water_search();
        test_names();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

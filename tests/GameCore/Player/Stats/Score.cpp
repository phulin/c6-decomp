#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "Simulation/PlotYield/GreatPeople.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "ResearchFixture.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>

namespace {
using namespace Simulation::Score;
using PlayerScores = GameCore::Game::Eras::PlayerScores;

void Check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void TestLineItems() {
    for (unsigned i = 0; i < 32; ++i) {
        const auto mask = 1u << i;
        const LineItem item{mask, -0.375f};
        Check(item.GetMultiplier() == -0.375f, "signed line multiplier");
        Check(item.IsBuildings() == (mask == buildings), "IsBuildings");
        Check(item.IsCities() == (mask == cities), "IsCities");
        Check(item.IsCivics() == (mask == civics), "IsCivics");
        Check(item.IsConverted() == (mask == converted), "IsConverted");
        Check(item.IsDistricts() == (mask == districts), "IsDistricts");
        Check(item.IsEraScore() == (mask == era_score), "IsEraScore");
        Check(item.IsGoldPerTurn() == (mask == gold_per_turn), "IsGoldPerTurn");
        Check(item.IsGreatPeople() == (mask == great_people), "IsGreatPeople");
        Check(item.IsPillage() == (mask == pillage), "IsPillage");
        Check(item.IsPopulation() == (mask == population), "IsPopulation");
        Check(item.IsReligion() == (mask == religion), "IsReligion");
        Check(item.IsScoringScenario1() == (mask == scenario1), "IsScoringScenario1");
        Check(item.IsScoringScenario2() == (mask == scenario2), "IsScoringScenario2");
        Check(item.IsScoringScenario3() == (mask == scenario3), "IsScoringScenario3");
        Check(item.IsTechs() == (mask == techs), "IsTechs");
        Check(item.IsTrade() == (mask == trade), "IsTrade");
        Check(item.IsWonders() == (mask == wonders), "IsWonders");
    }
}

void TestScoreCopies() {
    PlayerScores original;
    original.vEraScores = {-1, 0, 6};
    original.iEraScorePerTechBoost = 19;
    original.iEraScorePerUnitPromotionEarned = -42;
    PlayerScores copy(original), assigned;
    assigned = original;
    const auto* storage = copy.vEraScores.data();
    PlayerScores moved(std::move(copy)), received;
    const auto* assigned_storage = assigned.vEraScores.data();
    received = std::move(assigned);
    Check(moved.vEraScores.data() == storage && moved.vEraScores.data() != original.vEraScores.data() &&
        moved.vEraScores == original.vEraScores && moved.iEraScorePerTechBoost == 19 &&
        moved.iEraScorePerUnitPromotionEarned == -42, "score copy and move");
    Check(received.vEraScores == original.vEraScores && received.vEraScores.data() != original.vEraScores.data() &&
        received.vEraScores.data() == assigned_storage && received.iEraScorePerTechBoost == 19 &&
        received.iEraScorePerUnitPromotionEarned == -42, "score assignment");
}

struct Fixture {
    GameCore::Game::Culture rules;
    GameCore::Player::Culture culture{rules};
    GameCore::Game::Techs science;
    GameCore::Player::Techs research{science};
    Eras eras;
    Player player{.id = 2, .eras = &eras, .game_culture = &rules,
                  .culture = &culture, .techs = &research};
    GameCore::Player::Scoring scoring{player};

    Fixture() {
        eras.current.resize(3);
    }
};

void TestOpening() {
    // Archived opening, player 2. The four era points are supplied.
    Fixture f;
    {
        GameCore::Player::Scoring temporary{f.player};
        temporary.cached_score = 99;
    }
    Check(f.player.GetScoringScenario1() == 0 && f.scoring.cached_score == 0,
          "teardown leaves the borrowed player and independent caches intact");
    auto& s = f.scoring;
    Check(&s.player == &f.player && s.cached_turn == -1 && s.cached_score == 0,
          "constructor and uninitialized turn");
    f.eras.ChangeEraScore(2, 4, 0);
    Check(s.GetScore(1) == 4 && s.cached_turn == -1, "preview without cache write");
    Check(s.CalculateScore(1, false) == 4 && s.cached_turn == 1, "turn 1 total");

    Simulation::City city{1, 0};
    GameCore::City::Buildings local{{{7}}};
    CityView owned[]{{city, local}};
    BuildingDefinition types[]{{false}};
    f.player.cities = owned;
    f.player.building_definitions = types;
    Check(s.GetScore(1) == 4 && s.CalculateScore(1, false) == 4, "activation cache reused");
    Check(s.GetScore(2) == 11 && s.cached_turn == 1 && s.cached_score == 4,
          "uncached query leaves old turn intact");
    Check(f.player.categories.size() == 13, "stock category count");
    for (std::size_t i = 0; i < 13; ++i) {
        const Int expected = i == 1 ? 7 : i == 12 ? 4 : 0;
        Check(s.GetCategoryScore(i) == expected, "turn 2 category");
    }
    Check(s.CalculateScore(2, false) == 11 && s.cached_score == 11 && s.cached_turn == 2,
          "turn 2 total");
    city.population = 3;
    Check(s.CalculateScore(2, true) == 13 && s.GetScore(2) == 13, "force current turn");
    f.player.categories = {};
    Check(s.CalculateScore(3, false) == 0 && s.cached_turn == 3, "empty resets prior score");
}

void TestWeights() {
    Player p;
    GameCore::Player::Scoring score{p};
    p.scenario1 = 3;
    p.scenario2 = -3;
    Category categories[] = {
        {1.75f, {{scenario1, .5f}, {scenario1, .5f}, {techs, -1}, {civics, 0}}},
        {.5f, {{scenario2, 1.25f}}},
        {0, {{techs}}}, {-2, {{civics}}}, {1, {{scenario1}}},
        {1, {{scenario1, 2}}}
    };
    p.categories = categories;
    Check(score.GetCategoryScore(0) == 3, "truncate line products before category multiplier");
    Check(score.GetCategoryScore(1) == -1, "negative truncation towards zero");
    Check(score.GetCategoryScore(2) == 0 && score.GetCategoryScore(3) == 0,
          "nonpositive weights skip missing managers");
    p.scenario1 = 16777217;
    Check(score.GetCategoryScore(4) == 16777216, "single precision before multiplication");
    p.scenario1 = 1 << 30;
    Check(score.GetCategoryScore(5) == std::numeric_limits<Int>::min(), "out of range cvttss2si");
    Category overflow[]{{1, {{scenario1}}}, {1, {{scenario1}}}};
    p.categories = overflow;
    Check(score.GetScore(7) == std::numeric_limits<Int>::min() &&
          score.CalculateScore(7, false) == std::numeric_limits<Int>::min(), "category sum wraps");

    // Stop at an unavailable manager to inspect the order of writes.
    Category interrupted[]{{1, {{scenario2}}}, {1, {{techs}}}, {1, {{scenario2}}}};
    p.categories = interrupted;
    try {
        score.CalculateScore(8, false);
        throw std::runtime_error("missing tech manager accepted");
    } catch (const std::invalid_argument&) {
        Check(score.cached_turn == 8 && score.cached_score == -3, "turn stamp and first subtotal");
    }
}

void TestEmpire() {
    Player p;
    GameCore::Player::Scoring score{p};
    Check(p.GetNumCities() == 0 && p.GetPopulation() == 0 && p.GetNumWonders() == 0,
          "empty empire");
    Simulation::City a{3, 0}, b{5, 0};
    GameCore::City::Buildings first{{{0}, {1, 0, true}}}, second{{{2}, {}, {4}}};
    CityView owned[]{{a, first}, {b, second}};
    BuildingDefinition types[]{{false}, {true}, {false}};
    p.cities = owned;
    p.building_definitions = types;
    Check(p.GetNumCities() == 2 && p.GetPopulation() == 8, "live cities");
    Check(p.GetNumBuildings(0) == 2 && p.GetNumBuildings(1) == 1 &&
          p.GetNumBuildingsCompleted() == 4 && p.GetNumWonders() == 1, "pillaged wonder counts twice");
    Check(score.GetRawScore({cities | population}) == 2 && score.GetRawScore({population}) == 8 &&
          score.GetRawScore({wonders}) == 1 && score.GetRawScore({buildings}) == 4,
          "raw city and building lines");

    DistrictDefinition definitions[]{{false}, {true}, {true}};
    Int build[]{0, 2, 2};
    District live[]{{0, true, false}, {1, true, false}, {2, true, true}, {2, false, false}};
    p.district_definitions = definitions;
    p.build_districts = build;
    p.districts = live;
    Check(!p.IsSpecialtyDistrict(-1) && !p.IsSpecialtyDistrict(0) && p.IsSpecialtyDistrict(1),
          "requires population");
    Check(p.GetBuildDistrict(-1) == -1 && p.GetBuildDistrict(1) == 2, "build mapping");
    Check(p.GetNumDistrictsOfType(1, false, true, false) == 1 &&
          p.GetNumDistrictsOfType(1, true, true, false) == 2 &&
          p.GetNumDistrictsOfType(1, true, true, true) == 3, "district inclusion flags");
    Check(p.GetNumDistrictsCompleted(false, false) == 3 &&
          p.GetNumDistrictsCompleted(true, false) == 2 &&
          p.GetNumDistrictsCompleted(true, true) == 3, "replacement and own type both count");
    Check(score.GetRawScore({districts}) == 3 && score.GetCategoryScore(1) == 28 &&
          score.GetCategoryScore(5) == 15, "stock empire and wonder weights");
}

void TestDistrictAvailability() {
    GameCore::Player::Districts player{};
    Simulation::Test::ConstructionFixture owner_fixture;
    owner_fixture.game.grants = &owner_fixture.grants;
    auto& grant = owner_fixture.grants.State(0);
    auto& owner = owner_fixture.game.players[0];
    owner.id = 0;
    owner.game = &owner_fixture.game;
    player.owner = &owner;
    Player stats{.zoning = &player};
    Check(!stats.GetNumUniqueDistrictsAvailable(false) && !stats.GetAverageNumConstructableDistricts(),
          "empty collection");
    Simulation::ZoningDefinition definitions[6]{};
    player.definitions = definitions;
    const Int replacements[]{0, 2, 2, 3, 4, 5};
    player.build_districts = replacements;
    for (auto& definition : definitions) definition.requires_population = true;
    definitions[0].requires_population = false;
    definitions[1].technology = 8;
    definitions[4].technology = 7;
    definitions[4].civic = 9;
    definitions[5].present = false;
    owner_fixture.techs.nodes.resize(9);
    for (Int i = 0; i < 9; ++i) owner_fixture.techs.nodes[i].m_eType = GameCore::TechTypes{i};
    owner_fixture.culture.nodes.resize(10);
    for (Int i = 0; i < 10; ++i) owner_fixture.culture.nodes[i].m_eType = GameCore::CivicTypes{i};
    grant.techs.acquired.resize(9);
    grant.culture.acquired.resize(10);
    grant.culture.acquired[9] = true;
    Check(stats.GetNumUniqueDistrictsAvailable(true) == 2 &&
          stats.GetNumUniqueDistrictsAvailable(false) == 3, "prerequisites before replacement and both unlocks");
    Simulation::PlotYield::DistrictState a{2, true, true}, b{2, true}, c{3, false}, d{1, true};
    Simulation::DistrictWork first{a, 0}, second{b, 1}, third{c, 2}, fourth{d, 3};
    Check(player.Add(first) && player.Add(second) && player.Add(third) && player.Add(fourth), "bind districts");
    Check(stats.GetNumDistrictsOfType(1, false, true, false) == 2 &&
          stats.GetNumDistrictsCompleted(true, false) == 3 &&
          stats.GetAverageNumConstructableDistricts() == 256, "completed and pillaged, exact types for average");
    grant.techs.acquired[7] = true;
    grant.techs.acquired[8] = true;
    Check(stats.GetNumUniqueDistrictsAvailable(true) == 3 &&
          stats.GetAverageNumConstructableDistricts() == 170, "two thirds truncated in Q8");
    c.complete = true;
    Check(stats.GetAverageNumConstructableDistricts() == 256 && player.Remove(first.GetID()) &&
          stats.GetAverageNumConstructableDistricts() == 170, "completion and removal read occupied slots");
    for (auto& definition : definitions) definition.requires_population = false;
    Check(!stats.GetAverageNumConstructableDistricts() && !stats.GetNumUniqueDistrictsAvailable(true),
          "no available specialty types");
}

void TestKnowledge() {
    Fixture f;
    f.rules.definitions = {{10}, {20}};
    Simulation::Test::SetResearchNodes(f.rules, {{0}, {1, false}});
    f.culture.acquired = {true, true};
    f.culture.repeated = 2;
    f.research.acquired = {true, false, true};
    f.research.repeated = 3;
    Simulation::PlotYield::GreatPeople history{{{3, 1}, {1, 2}, {3, 2}, {1, 2}}};
    f.player.great_people = &history;
    Check(GetNumPeopleReceived(history, 1) == 1 &&
          f.player.GetNumGreatPeopleEarned() == 3, "filter timeline by class and recipient");
    Check(f.scoring.GetRawScore({civics}) == 3 && f.scoring.GetRawScore({techs}) == 5 &&
          f.scoring.GetRawScore({great_people}) == 3, "active civic and repeat counts");
    Check(f.scoring.GetCategoryScore(0) == 9 && f.scoring.GetCategoryScore(2) == 15 &&
          f.scoring.GetCategoryScore(4) == 10 && f.scoring.GetScore(0) == 34, "knowledge weights");
}

struct NoReligionChanges : Simulation::Religion::Effects {
    using City = GameCore::City::Religion;
    void GiveFreeTokenToPlayer(Int, Int) override {}
    void CityChangedReligion(City&, Int, Int) override {}
    void ReportReligion(const City&, Int) override {}
    void PlayerSignal(Int, Int, Int) override {}
    void SetHasCityConvertedBy(Int, Int, const City&) override {}
    void ReportFollowers(const City&) override {}
    bool ReligiousAlliance(Int, Int) const override { return false; }
    Int TradePressure(const City&, const City&, Int, bool) const override { return 0; }
};

void TestReligion() {
    Player p{.id = 2};
    GameCore::Player::Scoring score{p};
    Simulation::City city{2, 0};
    GameCore::Player::Religion a{2}, b{3};
    Simulation::Religion::CityView owner{city, a, {0, 0}}, other{city, b, {1, 1}};
    GameCore::City::Religion own{&owner}, foreign{&other}, another{&other};
    own.majority = foreign.majority = another.majority = 1;
    GameCore::City::Religion* world[]{&own, &foreign, &another};
    Simulation::Map::LiveCityMap map{4, 4, false, false};
    NoReligionChanges effects;
    GameCore::Game::Religion game{map, effects};
    game.ever_alive_cities = world;
    Simulation::Religion::ReligionStats stats{a, game};
    p.faith = &stats;
    Check(!a.GetReligionCreated(game) && stats.GetNumBeliefsInReligion() == 0 &&
          score.GetRawScore({converted}) == 0, "own majority alone gives no score");
    GameCore::Game::ReligionData founded[]{{3, 3, {1, 1}}, {1, 2, {0, 0}}};
    game.religions = founded;
    founded[1].beliefs = {GameCore::BeliefTypes{2}, GameCore::BeliefTypes{4}, GameCore::BeliefTypes{6}};
    Check(a.GetReligionCreated(game) == &founded[1] && stats.GetNumBeliefsInReligion() == 3,
          "beliefs of the founded religion");
    Check(score.GetRawScore({religion}) == 3 && score.GetRawScore({converted}) == 2 &&
          score.GetCategoryScore(3) == 19, "religion score excludes own city from conversions");
    founded[1].beliefs.push_back(GameCore::BeliefTypes{8});
    Check(score.GetRawScore({religion}) == 4, "score observes a new belief");
}

void TestScenario() {
    Player p{.id = 6};
    GameCore::Player::Scoring score{p};
    p.ChangeScoringScenario1(6);
    p.ChangeScoringScenario1(-4);
    p.ChangeScoringScenario2(-9);
    p.ChangeScoringScenario3(std::numeric_limits<Int>::max());
    p.ChangeScoringScenario3(1);
    Check(p.GetScoringScenario1() == 2 && p.GetScoringScenario2() == -9 &&
          p.GetScoringScenario3() == std::numeric_limits<Int>::min(), "independent wrapped changes");
    Check(score.GetRawScore({scenario1 | scenario2}) == 2 && score.GetRawScore({scenario2}) == -9 &&
          score.GetRawScore({scenario3}) == p.scenario3 && score.GetRawScore({0}) == 0,
          "scenario dispatch");
    p.tiles_pillaged = 8;
    int reports = 0;
    Simulation::Map::LiveCityMap map{8, 1, false, false};
    GameCore::Trade::Manager routes{map};
    auto& trader = routes.players[p.id];
    trader.Initialize(p.id, true, {});
    trader.manager = &routes;
    p.routes = &trader;
    routes.effects.report_capacity = [&](Int id) {
        Check(id == 6 && trader.GetOutgoingRouteCapacity() == -2, "capacity before report");
        ++reports;
    };
    trader.ChangeOutgoingRouteCapacity(0);
    trader.ChangeOutgoingRouteCapacity(-2);
    Check(reports == 1 && p.GetNumtTilesPillaged() == 8 && score.GetRawScore({pillage}) == 8 &&
          score.GetRawScore({trade | pillage}) == -2, "capacity and pillage priority");

    GameCore::Player::Treasury treasury{6};
    Simulation::TreasuryInputs gold;
    Simulation::WmdUpkeep upkeep[]{{3, 1}};
    gold.wmds = upkeep;
    gold.beliefs_q8 = 2 * 256 + 1;
    treasury.ChangeMaintDiscountPerWMDModifier(50);
    p.treasury = &treasury;
    p.gold = &gold;
    Check(score.GetRawScore({gold_per_turn}) == 1, "floor 2.004 and 1.5 independently");
    gold.beliefs_q8 = -1;
    Check(score.GetRawScore({gold_per_turn}) == -2, "arithmetic shift on negative yield");
}

void TestEraState() {
    PlayerScores row;
    Check(row.vEraScores.size() == 22 && row.GetTotalScore() == 0 && row.iEraScorePerUnitPromotionEarned == 0,
          "initial era arrays");
    row.vEraScores = {std::numeric_limits<Int>::max(), 2};
    row.iEraScorePerTechBoost = 5;
    Check(row.GetTotalScore() == std::numeric_limits<Int>::min() + 1, "sum actual points only");
    row.Reset();
    Check(row.vEraScores == eastl::vector<int>(22, 0) && row.iEraScorePerTechBoost == 0,
          "reset points and modifiers");
    Fixture f;
    auto& e = f.eras;
    e.previous.resize(3);
    e.previous[2].vEraScores[3] = 88;
    e.extra_per_pride_moment.resize(3);
    e.minimum_for_extra.resize(3);
    e.ChangeExtraScorePerPrideMoment(2, 5);
    e.ChangeExtraScorePerPrideMoment(2, -1);
    e.SetMinScoreForExtraEraScore(2, 8);
    e.SetMinScoreForExtraEraScore(2, 7);
    e.ChangeExtraScorePerPrideMoment(-1, 42);
    e.SetMinScoreForExtraEraScore(3, 10);
    Check(e.GetExtraScorePerPrideMoment(2) == 4 && e.GetMinScoreForExtraEraScore(2) == 7 &&
          e.GetExtraScorePerPrideMoment(-1) == 0 && e.GetMinScoreForExtraEraScore(3) == 0,
          "extra changes add, minimum overwrites");
    Int accumulated = 0, reports = 0, human_queries = 0;
    std::vector<Int> quests;
    e.report = [&](Int id, Int delta) {
        accumulated += delta;
        ++reports;
        Check(id == 2 && e.GetPlayerCurrentScore(id) == accumulated, "points before report");
    };
    e.is_human = [&](Int id) {
        ++human_queries;
        Check(id == 2 && reports == human_queries + 2, "human gate follows the report");
        return human_queries <= 22;
    };
    e.quest_recorded = [&](Int id, Int type) {
        Check(id == 2 && type == human_queries - 1, "quest follows human test");
        quests.push_back(type);
    };
    e.ChangeEraScore(-1, 1, 1);
    e.ChangeEraScore(3, 1, 1);
    e.ChangeEraScore(2, 1, 22);
    Check(reports == 0 && e.GetPlayerCurrentScore(-1) == 0 && e.GetPlayerPreviousScore(3) == 0,
          "invalid player or type");
    e.ChangeEraScore(2, 0, 1);
    e.ChangeEraScore(2, -3, 0);
    for (Int type = 0; type < 22; ++type) e.ChangeEraScore(2, 1, type);
    e.ChangeEraScore(2, 2, 1);
    Check(quests == std::vector<Int>({1,2,3,4,5,6,8,9,10,11,12,13,14,15,16,17,20}) &&
          reports == 25 && human_queries == 23, "notification cases, no quest for AI");
    Check(e.GetPlayerCurrentScore(2) == 21 && e.GetPlayerPreviousScore(2) == 88 &&
          e.current[2].vEraScores[0] == -2 && e.current[2].vEraScores[1] == 3, "era isolation");
    Check(f.scoring.GetRawScore({era_score | buildings}) == 21, "major uses current points");
    f.player.major = false;
    Simulation::City city{1, 0};
    GameCore::City::Buildings local{{{7}}};
    CityView owned[]{{city, local}};
    BuildingDefinition types[]{{false}};
    f.player.cities = owned;
    f.player.building_definitions = types;
    Check(f.scoring.GetRawScore({era_score}) == 0 &&
          f.scoring.GetRawScore({era_score | buildings}) == 1, "non-major falls through to buildings");
}

} // namespace

int main() {
    try {
        TestLineItems();
        TestScoreCopies();
        TestOpening();
        TestWeights();
        TestEmpire();
        TestDistrictAvailability();
        TestKnowledge();
        TestReligion();
        TestScenario();
        TestEraState();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

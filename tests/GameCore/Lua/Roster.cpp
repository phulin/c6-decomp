#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/Score/Player.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Lua/IPlayerManager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/Production.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Fixture.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
namespace lua = GameCore::Lua;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}

void players() {
    Fixture f;
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    luaL_openlibs(L);
    host.Bind(L);
    lua::IPlayerManager::Register(L);
    check(lua::IPlayerManager::GetInstance(L, 9) == &f.game, "manager owner");
    run(L, R"(
        m = PlayerManager
        assert(not m.IsValidID(0) and not m.IsValid(0) and not m.IsAlive(0) and not m.WasEverAlive(0))
        assert(select('#', m.GetPlayer(0)) == 0 and #m.GetAlive() == 0 and #m.GetAliveIDs() == 0)
    )");
    f.game.InitializePlayerManager();
    f.game.grants = &f.grants;
    for (int id : {4, 2, 3, 0, 5}) {
        f.game.AllocateInstance(id)->ever_alive = true;
        f.game.turn_state(id).alive = id != 3;
        f.config.slots[id].level = id == 5 ? init::barbarian : id == 2 ? 0 : init::major;
    }
    f.config.slots[4].status = 3;
    auto& p = *f.game.GetPlayer(4);
    p.initialized = true;
    p.era = 6;
    f.game.turn_state(4).active = true;
    f.game.turn_state(4).needs_activation_event = true;
    f.game.InitializeLists();
    lua::IPlayer::Register(L);
    const auto draws = f.gameplay.calls;
    run(L, R"(
        for _,query in ipairs{m.IsValidID, m.IsValid, m.IsAlive, m.WasEverAlive} do
            assert(query() == false and query(-1) == false and query(65) == false)
            assert(query('4', 7) == true and query(nil) == true)
        end
        assert(m.IsValidID(64) and not m.IsValid(64) and m.IsValidID(1) and not m.IsValid(1))
        assert(select('#', m.GetPlayer()) == 0 and select('#', m.GetPlayer(1)) == 0)
        p = m.GetPlayer('4')
        assert(p == Players[4] and m.GetPlayer({}) == Players[0])
        assert(not m.IsAlive(3) and m.WasEverAlive(3) and m.GetPlayer(3) == Players[3])
        function roster(players, ids, expected, count)
            assert(#players == #expected and #ids == #expected and (not count or count == #expected))
            for i,id in ipairs(expected) do assert(players[i] == Players[id] and ids[i] == id) end
            assert(players[0] == nil and ids[0] == nil)
        end
        roster(m.GetAlive(), m.GetAliveIDs(), {4,2,0,5})
        roster(m.GetWasEverAlive(), m.GetWasEverAliveIDs(), {4,2,3,0,5}, m.GetWasEverAliveCount())
        roster(m.GetAliveMajors(), m.GetAliveMajorIDs(), {4,0}, m.GetAliveMajorsCount())
        roster(m.GetWasEverAliveMajors(), m.GetWasEverAliveMajorIDs(), {4,3,0}, m.GetWasEverAliveMajorsCount())
        roster(m.GetAliveMinors(), m.GetAliveMinorIDs(), {2}, m.GetAliveMinorsCount())
        roster(m.GetAliveBarbarians(), m.GetAliveBarbarianIDs(), {5}, m.GetAliveBarbariansCount())
        assert(p:IsInitialized() and p:IsMajor() and p:IsHuman() and not p:IsBarbarian())
        assert(p:IsAlive() and p:WasEverAlive() and p:IsTurnActive() and not p:IsTurnActiveComplete())
        assert(Players[5]:IsBarbarian() and not Players[5]:IsMajor() and not Players[3]:IsAlive())
        local key = p:GetComponentID()
        assert(key.player == 4 and key.id == 0 and key.type == 18)
        missing = Players[1]
        for _,name in ipairs{'IsInitialized','IsMajor','IsHuman','IsBarbarian','IsAlive','WasEverAlive',
                             'IsTurnActive','IsTurnActiveComplete'} do
            assert(missing[name](missing) == false)
        end
        assert(missing:GetEra() == -1 and missing:GetScore() == 0 and not pcall(p.GetComponentID, missing))
        assert(p:GetEra() == 6 and not pcall(p.GetScore, p))
        components = {'Districts','Trade','Resources','GreatPeoplePoints','Influence','Eras'}
        for _,name in ipairs(components) do
            local get = p['Get'..name]
            assert(select('#',get(missing)) == 0 and select('#',get(p)) == 1 and get(p) == nil)
        end
    )");
    CityTransfer::World transfers{f.cities};
    CityTransfer::Player owner{transfers, 4};
    CityTransfer::Roster roster{owner};
    auto& state = f.grants.State(4);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep active{f.techs, state.techs, state.treasury, f.culture, state.culture, influence, resources};
    roster.manager.upkeep = &active;
    GameCore::Player::Districts districts{};
    p.districts = &districts;
    GameCore::Trade::Manager trade{f.map};
    trade.players.try_emplace(4);
    active.trade.emplace(trade, 4);
    GameCore::Game::GreatPeople people;
    GameCore::Player::GreatPeoplePoints points{people, nullptr};
    active.great_people.emplace(points, py::YieldTypes{0,1,2,3,4,5});
    Score::Eras scores;
    GameCore::Game::Eras ages{f.game, people, f.techs, f.culture, scores};
    GameCore::Player::Eras era{ages, 4};
    roster.manager.player_eras = &era;
    Score::Player score{.id = 4, .categories = {}};
    GameCore::Player::Scoring scoring{score};
    active.scoring = &scoring;
    scoring.cached_turn = f.processor.turn;
    scoring.cached_score = 77;
    f.game.turn_state(4).needs_activation_event = false;
    p.era = 7;
    run(L, R"(
        assert(p:GetScore() == 77 and p:IsTurnActiveComplete() and p:GetEra() == 7)
        for _,name in ipairs(components) do
            local get = p['Get'..name]
            local component = get(p)
            local prefix = name == 'Districts' and 'CachePlayer' or 'Player'
            assert(component and component == get(p) and component.TypeName == prefix..name)
        end
    )");
    ++f.processor.turn;
    f.game.AllocateInstance(64);
    f.game.ClearLists();
    run(L, R"(
        assert(p:GetScore() == 0 and m.IsValid(64) and m.GetPlayer(64):GetID() == 64)
        assert(#m.GetAlive() == 0 and m.GetAliveMajorsCount() == 0 and m.IsAlive(4))
    )");
    check(influence.parent == &p && f.gameplay.calls == draws, "live player owner and RNG");
}

void exercise() {
    Fixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    f.game.AllocateInstance(0);
    f.game.lists.ever_alive = {0};
    f.game.grants = &f.grants;
    f.gameplay.Initialize(3017048674u);
    f.grants.types = {{.hash = GameCore::Utilities::MakeHash("UNIT_TEST"), .base_moves = 2, .combat = 10}};
    f.grants.plot = [](const auto&, const auto&) { return init::PlacementPlot{.revealed = true}; };
    auto& player = f.grants.State(0);
    GameCore::Unit::Manager manager{f.cities};
    GameCore::Player::Congress congress;
    Score::Player score{.id = 0};
    auto stats = GameCore::Player::Stats::Construct(player, congress);
    stats.score = &score;
    player.statistics = &stats;
    CityTraining live{f.grants, stats, 0, 0, {1, 1}};
    PlayerUnitProduction costs;
    costs.entries.resize(1);
    costs.build_disabled.resize(1);
    std::array<TrainingDefinition, 1> definitions{{{.cost = 46}}};
    UnitTraining training{definitions, costs, nullptr};
    training.creation = &live;
    PlayerPromotions promotions{f.gameplay, 5, {}, {}};
    init::UnitManager units{player, training, promotions};
    player.unit_manager = &units;
    f.cities.center_district = 0;
    f.cities.workers = [](GameCore::City::Instance& c) {
        return WorkerInputs{.city = c.key, .yields = c.citizens.focus, .food_surplus_q8 = [] { return 0; }};
    };
    f.defs.districts = {{py::city_center}};
    CityTransfer::World transfers{f.cities};
    f.cities.transfers = &transfers;
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    host.units = &manager;
    std::unique_ptr<lua_State, decltype(&lua_close)> vm(luaL_newstate(), lua_close);
    auto* L = vm.get();
    luaL_openlibs(L);
    host.Bind(L);
    lua::IPlayer::Register(L);
    const auto draws = f.gameplay.calls;
    run(L, R"(
        p, missing = Players[0], Players[1]
        assert(select('#', missing:GetUnits()) == 0 and select('#', missing:GetCities()) == 0)
        assert(select('#', missing:GetStats()) == 0 and missing:AttachModifierByID() == -1)
        assert(p:AttachModifierByID('anything') == -1)
        u = p:GetUnits()
        assert(u == p:GetUnits() and u:GetCount() == 0)
        assert(select('#', u:Create(-1)) == 1 and u:Create(-2) == nil and u:Create(1) == nil)
        assert(not pcall(u.Create, u, 0, {}))
        first = u:Create('0', 1, 1)
        second = u:Create(0, 2)
        assert(first:GetX() == 1 and second:GetX() < 0 and u:GetCount() == 2)
        assert(u:FindID(first:GetID()) == first and u:FindID(-1) == nil)
        local iter, state, cursor = u:Members()
        assert(state == u and cursor == 0)
        assert(select('#', u:Destroy(first)) == 0)
        u:Destroy(first)
        local i, member = iter(state, cursor)
        assert(member == second and i == second:GetID() % 65536 + 1)
        assert(select('#', iter(state, i)) == 0)
        u:Destroy(second)
        assert(u:GetCount() == 0 and not pcall(u.Destroy, u, {}))
        assert(not u:IsBuildDisabled(0) and not u:IsBuildDisabled(-1))
        assert(select('#', u:SetBuildDisabled('0', 0)) == 0 and u:IsBuildDisabled(0))
        assert(not pcall(u.SetBuildDisabled, u, -1, false))
        assert(u:RecomputeCost('0') == 46 and not pcall(u.RecomputeCost, u, 1))
    )");
    check(costs.build_disabled[0] && player.units.empty() && player.movement.units.empty(), "unit roster");
    costs.entries[0].cost = 0;
    run(L, R"(
        u:SetBuildDisabled(0)
        assert(select('#', u:RecomputeAllCosts()) == 0)
        s = p:GetStats()
        assert(s == p:GetStats() and select('#', s:UpdateMaxMeleeStrengthTrained('57')) == 0)
        assert(s:GetNumMyCitiesFollowingSpecificReligion(0) == 0 and s:GetNumBeliefsInReligion() == 0)
        s:UpdateMaxMeleeStrengthTrained(20)
        s:UpdateMaxRangedStrengthTrained(23)
        s:UpdateMaxBombardStrengthTrained(19)
        for i=1,3 do
            local get = p['GetScoringScenario'..i]
            local set = p['SetScoringScenario'..i]
            local change = p['ChangeScoringScenario'..i]
            assert(get(missing) == 0 and set(missing, 'tail') == 'tail')
            assert(set(p, 2147483647) == 2147483647 and change(p, 1, 'tail') == 'tail')
            assert(get(p) == -2147483648 and change(p) == p)
            assert(set(p, tostring(i)) == tostring(i) and get(p) == i)
        end
    )");
    check(!costs.build_disabled[0] && costs.entries[0].cost == 46, "cost refresh");
    check(player.max_melee == 57 && player.max_ranged == 23 && stats.history.max_bombard == 19,
          "trained maxima");
    check(score.scenario1 == 1 && score.scenario2 == 2 && score.scenario3 == 3, "scenario scores");
    run(L, R"(
        cities = p:GetCities()
        assert(cities == p:GetCities() and cities:GetCount() == 0 and cities:GetCapitalCity() == nil)
        assert(cities:Create() == nil and not cities:IsValidFoundLocation(1))
        assert(not pcall(cities.Create, cities, {}, 0))
        assert(select('#', cities:FindClosest(99, 99)) == 0 and cities:FindClosest(1, 1) == nil)
        assert(cities:IsValidFoundLocation(0, 0))
        c = cities:Create('0', 0)
        assert(c and c == cities:GetCapitalCity() and c == cities:GetOriginalCapitalCity())
        assert(not cities:IsValidFoundLocation(1, 0) and cities:Create(1, 0) == nil)
        other = cities:Create(4, 3)
        assert(other and cities:GetCount() == 2 and cities:GetCapitalCity() == c)
        assert(cities:FindClosest(4, 3, 0) == other and cities:FindID(-1) == nil)
    )");
    auto& owner = f.cities.players.at(0);
    auto& capital = owner.Begin()->second;
    auto& other = std::next(owner.Begin())->second;
    capital.faith.SetMajorityReligion(0);
    other.faith.SetMajorityReligion(-1);
    using R = GameCore::ReligionTypes;
    check(stats.GetNumMyCitiesFollowingSpecificReligion(R(0)) == 1 &&
          stats.GetNumMyCitiesFollowingSpecificReligion(R(-1)) == 0, "only -1 is excluded");
    capital.faith.SetMajorityReligion(3);
    other.faith.SetMajorityReligion(3);
    capital.faith.entries = {{GameCore::ReligionTypes(3), 4, {}, false}};
    other.faith.entries = {{GameCore::ReligionTypes(3), 1, {}, false}};
    constexpr Id districts[]{0,2};
    capital.view.district_counts = districts;
    capital.view.has_wonder = true;
    auto& foreign = f.cities.players[1].cities.try_emplace(42, WorkerCityID{1,42},
        f.grants.State(1).religion).first->second;
    foreign.faith.entries = {{GameCore::ReligionTypes(3), 2, {}, false}};
    foreign.faith.SetMajorityReligion(1);
    GameCore::City::Religion* cities[]{&capital.faith, &other.faith, &foreign.faith};
    f.religions.ever_alive_cities = cities;
    f.religions.religions.Edit().push_back({.type=3, .founder=0, .beliefs={GameCore::BeliefTypes{4}, GameCore::BeliefTypes{7}}});
    run(L, R"(
        assert(s:GetNumMyCitiesFollowingSpecificReligion('3') == 2 and s:GetNumBeliefsInReligion() == 2)
        assert(s:GetNumCitiesFollowingReligion() == 2 and s:GetNumFollowers() == 5)
        assert(s:GetNumForeignCitiesFollowingReligion() == 0 and s:GetNumForeignFollowers() == 2)
        assert(s:GetNumDistrictsFollowingReligion('1') == 2 and s:GetNumCitiesFollowingReligionWithWonder() == 1)
    )");
    foreign.faith.SetMajorityReligion(3);
    f.religions.religions.Edit()[0].beliefs.push_back(GameCore::BeliefTypes{9});
    run(L, R"(
        assert(s:GetNumMyCitiesFollowingSpecificReligion(3) == 2 and s:GetNumBeliefsInReligion() == 3)
        assert(s:GetNumCitiesFollowingReligion() == 3 and s:GetNumForeignCitiesFollowingReligion() == 1)
    )");
    f.religions.ever_alive_cities = {};
    run(L, R"(
        assert(select('#', cities:Destroy(other)) == 0 and not pcall(cities.Destroy, cities, {}))
        cities:Destroy(other)
        assert(s:GetNumMyCitiesFollowingSpecificReligion(3) == 1)
        local count = 0
        for i, v in cities:Members() do
            assert(i == v:GetID() % 65536 + 1 and v == c and cities:FindID(i - 1) == v)
            count = count + 1
        end
        assert(count == 1 and cities:GetCount() == 1)
    )");
    check(f.cities.players.at(0).Size() == 1 && f.game.players[0].city_order.size() == 1, "city roster");
    CityTransfer::Player owner_player{transfers, 0};
    CityTransfer::Roster roster{owner_player};
    Test::DefinitionContext definitions_context{f.game};
    namespace def = GameCore::Definition;
    auto& repository = *(definitions_context.context.m_pkDefinitions = std::make_unique<def::Repository>());
    auto unit = std::make_unique<def::Unit>();
    unit->SetUnitType("UNIT_TEST");
    unit->SetCollectionIndex(0);
    const_cast<def::UnitCollection&>(repository.GetUnitDefinitions()).push_back(std::move(unit));

    namespace mod = Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    mod::Events::Objects objects{f.cities, f.yields, {}};
    mod::EffectBindings bindings;
    bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"),
        MakeHash(GameEffects::Effects::PlayerUnitBuildDisabled::GetTypeName()), 20});
    GameEffects::Instance effects{objects.pool, std::move(bindings)};
    auto& modifiers = effects.GetModifierSystem();
    f.game.game_effects = &modifiers;
    host.objects = &objects;
    modifiers.SetNextModifierId(53);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "unit_disabled";
    definition->type = 20;
    definition->owner_limit = 1;
    definition->arguments = {{"UnitType", "UNIT_TEST"}};
    modifiers.AddModifierDefinition(definition);
    run(L, R"(
        assert(p:AttachModifierByID('missing') == -1)
        assert(p:AttachModifierByID('unit_disabled') == 53 and u:IsBuildDisabled(0))
        assert(p:AttachModifierByID('unit_disabled') == -1)
    )");
    {
        const auto modifier = modifiers.GetModifier(53);
        check(modifier && modifier->GetOwner() && modifier->GetOwner() == f.game.players[0].GetModifierObject(),
              "live player modifier owner");
    }
    check(modifiers.ClearModifier(53), "detach unit build restriction");
    run(L, "assert(not u:IsBuildDisabled(0))");
    check(f.gameplay.calls == draws, "gameplay RNG unchanged");
}
} // namespace

int main() {
    try { players(); exercise(); }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}

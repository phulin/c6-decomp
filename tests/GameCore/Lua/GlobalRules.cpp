#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/IMapTerrainBuilder.hpp"
#include "GameCore/Lua/IMapAreaBuilder.hpp"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Map/Fixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "GameCore/Lua/XP1/IGame.hpp"
#include "GameCore/Lua/IMap.hpp"
#include "GameCore/Lua/ScriptMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Lua/XP2/IGameFalloutManager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Map/River/Manager.hpp"

extern "C" {
lua_State* luaL_newstate();
void lua_close(lua_State*);
void luaL_openlibs(lua_State*);
int luaL_loadstring(lua_State*, const char*);
int lua_pcall(lua_State*, int, int, int);
}

namespace {
namespace lua = GameCore::Lua;
namespace def = GameCore::Definition;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

void run(lua_State* L, const char* source) {
    if (luaL_loadstring(L, source) || lua_pcall(L, 0, 0, 0))
        throw std::runtime_error(lua_tolstring(L, -1, nullptr));
    check(lua_gettop(L) == 0, "stack balance");
}

struct RulesFixture : MapFixture<Simulation::Religion::FoundingEffects> {
    std::string trace;
    void BeliefAdded(Id, Id, Id) override { trace += 'B'; }
    void ReportBelief(Id, Id) override { trace += 'R'; }
    void FoundedReligionAIEvent(Id) override { trace += 'A'; }
    void CityPantheonChanged(GameCore::City::Religion&, Id, Id) override {}
    void ReportPantheon(Id, Id) override {}
    void PantheonFounded(Id, Id) override {}
    void ReportHolyCity(const GameCore::City::Religion&) override {}
    void ReportFounding(Id, Id) override {}
    void ReligionFounded(Id, Id) override {}
    void BeliefEarned(Id) override {}
    void ReportBeliefsEarned(Id) override {}
    void FounderActivated(GameCore::Unit::Instance&, Id) override {}
    void FounderChosen(Id) override {}
    void ReportOperation(Id, Hash) override {}
    void UpdateEndTurnBlockingState(Id) override {}
};

// Populate the fixture's mutable repository before passing it to the live lookups.
template<class Row>
void add(const def::DefinitionCollectionWithTypeIndex<Row>& rows, std::uint32_t Row::*field, Hash hash) {
    auto row = std::make_unique<Row>();
    row->SetCollectionIndex(rows.size());
    row.get()->*field = hash;
    const_cast<def::DefinitionCollectionWithTypeIndex<Row>&>(rows).push_back(std::move(row));
}

void mapDefinitions() {
    Fixture f(9, 5);
    f.land.lake_max_size = 1;
    f.world.Initialize();
    Test::DefinitionContext context{f.game};
    auto& repo = *(context.context.m_pkDefinitions = std::make_unique<def::Repository>());
    auto size = std::make_unique<def::Map>();
    size->SetCollectionIndex(0);
    size->SetContinents(1);
    const_cast<def::MapCollection&>(repo.GetMapDefinitions()).push_back(std::move(size));
    for (Hash hash : {101u, 102u, 103u}) add(repo.GetContinentDefinitions(), &def::Continent::m_ContinentTypeHash, hash);
    f.map_rng.Initialize(0);
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "map definitions Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IMap::Register(L);
    lua::IMapTerrainBuilder::Register(L);
    lua::IMapAreaBuilder::Register(L);
    f.world.RestoreMapSize(1);
    run(L, R"(
        T = TerrainBuilder
        assert(not pcall(T.StampContinents) and #Map.GetContinentsInUse() == 0)
        assert(next(T.GetFractalFlags()) == nil)
        for i=0,44 do T.SetTerrainType(i,i < 9 and 3 or 0) end
        AreaBuilder.Recalculate()
        assert(select('#',T.AnalyzeChokepoints()) == 0)
    )");
    const auto& regions = f.world.GetRegionBuilder();
    check(regions.container.GetCount() == 1 && regions.container.Get(0)->plots == 36 &&
          !regions.owners[0] && regions.owners[9] && !f.map_rng.calls, "chokepoints use live areas");
    f.world.RestoreMapSize(0);
    run(L, R"(
        assert(select('#',T.StampContinents()) == 0)
        local used = Map.GetContinentsInUse()
        assert(#used == 1 and used[1] == 0)
        local plots = Map.GetContinentPlots(used[1])
        assert(#plots == 36 and plots[1] == 9 and plots[36] == 44)
        assert(#Map.GetContinentPlots(99) == 0)
        assert(table.concat(Map.GetContinentPlots(-1),',') == '0,1,2,3,4,5,6,7,8')
        T.SetContinentType(Map.GetPlotByIndex(10),2)
        T.SetContinentType(Map.GetPlotByIndex(9),1)
        T.SetContinentType(Map.GetPlotByIndex(11),9)
        assert(table.concat(Map.GetContinentsInUse(),',') == '0,1,2')
        assert(Map.GetContinentPlots(nil)[1] == 12 and Map.GetContinentPlots('2')[1] == 10)
    )");
    check(f.yields.plots[44].continent == 0 && f.cities.plots[44].continent == 0 &&
          f.cities.plots[0].continent == -1 && f.map_rng.calls == 3 && !f.gameplay.calls,
          "repository-order shuffle updates both live views and only the map RNG");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

void game_state() {
    RulesFixture f;
    f.world.Initialize();
    f.game.InitializePlayerManager();
    for (int id : {2, 0, 1}) {
        f.game.AllocateInstance(id);
        auto& slot = f.config.slots[id];
        slot.status = id == 0 ? 3 : 1;
        slot.level = id == 1 ? Simulation::Religion::minor_level : init::major;
        slot.team = id;
        f.processor.players[id].alive = id != 2;
    }
    f.game.lists.ever_alive = {2, 0, 1};
    f.processor.local_player = 2;
    f.game.local_observer = 1;
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IPlayer::Register(L);
    lua::XP1::IGame::Register(L);

    lua::IMap::Register(L);
    GameCore::Unit::Manager units{f.cities};
    host.units = &units;
    auto& unit = f.grants.State(0).units.try_emplace(7, 0, 1, 7).first->second;
    lua::IUnit::Push(L, &unit);
    lua_setfield(L, lua::detail::globals, "unit");
    f.gameplay.Initialize(123);
    const auto map_seed = f.map_rng.seed;
    const auto map_draws = f.map_rng.calls;
    run(L, R"(
        local lookup = Game.GetObjectFromComponentID
        assert(select('#', lookup(1)) == 0 and select('#', lookup(Game.GetComponentID())) == 0)
        assert(lookup({player=0,type=18,id=0}) == Players[0])
        local plot = Map.GetPlotByIndex(6)
        assert(lookup(plot:GetComponentID()) == plot and select('#',lookup({type=78,id=-1})) == 0)
        assert(lookup(unit:GetComponentID()) == unit and select('#',lookup({type=1,id=42,player=0})) == 0)
        local key = Game.GetComponentID()
        assert(key.player == -1 and key.id == 0 and key.type == 4 and key ~= Game.GetComponentID())
        assert(select('#', Game.SetCurrentGameTurn('37', 0)) == 0 and Game.GetCurrentGameTurn() == 37)
        assert(Game.GetLocalPlayer() == 2 and Game.GetLocalObserver() == 1)
        assert(Game.ObserverCanSeePlayer(1) and not Game.ObserverCanSeePlayer(2))
        assert(Game.GetRandomSeed() == 123 and select('#', Game.SetRandomSeed(-1)) == 0)
        assert(Game.GetRandNum(0) == 0 and Game.GetRandNum(65536) == 0 and Game.GetRandomSeed() == -1)
        assert(Game.GetRandNum(65543, 'bounded') == 5 and Game.GetRandNum(-1, 42) == 4408)
        assert(Game.GetRandomSeed() == 288979989 and Game.GetRandNum(1) == 0)
        assert(Game.GetCurrentTurnPhase() == -1 and Game.GetCurrentTurnSegment() == -1)
        assert(select('#', Game.GetPhaseName()) == 0)
        assert(select('#', Game.GetCurrentTurnPhaseName()) == 1 and Game.GetCurrentTurnPhaseName() == nil)
        assert(select('#', Game.GetCurrentTurnSegmentName()) == 1 and Game.GetCurrentTurnSegmentName() == nil)
        assert(Game.IsAllowStrategicCommands(0) and Game.IsAllowTacticalCommands(0))
        local all = Game.GetPlayers()
        assert(#all == 3 and all[1] == Players[2] and all[2] == Players[0] and all[3] == Players[1])
        assert(#Game.GetPlayers(false) == 3 and #Game.GetPlayers{Human = 1} == 3)
        assert(#Game.GetPlayers{Major = false} == 0 and #Game.GetPlayers{Human = true, Nonhuman = true} == 3)
        assert(Game.GetPlayers{Major = true, Alive = true}[1] == Players[0])
        assert(Game.GetPlayers{Minor = true, Nonhuman = true}[1] == Players[1])
        assert(Game.GetPlayers{Dead = true}[1] == Players[2] and #Game.GetPlayers{Alive = true} == 2)
        assert(#Game.GetPlayers{Human = true, Dead = true} == 0)
        assert(select('#', Game.GetTradeManager()) == 1 and Game.GetTradeManager() == nil)
        assert(Game.GetQuestsManager() == nil and Game.GetBarbarianManager() == nil and Game.GetHeroesManager() == nil)
        assert(not pcall(Game.GetWinningTeam))
    )");
    check(f.processor.turn == 37 && f.gameplay.seed == 646343466 && f.gameplay.calls == 3 &&
          f.gameplay.resets == 1 && f.map_rng.seed == map_seed && f.map_rng.calls == map_draws,
          "turn write, bounded gameplay draws, map RNG unchanged");
    f.processor.phase = 0;
    f.processor.phases[0].segment.reset();
    f.game.local_observer = 1000;
    run(L, R"(
        assert(Game.ObserverCanSeePlayer(42) and Game.GetCurrentTurnPhase() == 0)
        assert(Game.GetCurrentTurnSegment() == -1 and Game.GetCurrentTurnSegmentName() == nil)
    )");
    auto& segment = f.processor.phases[0].segment.emplace();
    run(L, "assert(select('#',Game.GetPhaseName()) == 0 and Game.GetCurrentTurnSegmentName() == nil)");
    segment.name = "TestSegment";
    segment.hash = 0x80000001u;
    segment.tactical = false;
    run(L, R"(
        assert(Game.GetCurrentTurnSegment() == -2147483647 and Game.GetCurrentTurnPhaseName() == 'TestSegment')
        assert(Game.GetPhaseName() == 'TestSegment' and Game.GetCurrentTurnSegmentName() == 'TestSegment')
        assert(Game.IsAllowStrategicCommands(1) and not Game.IsAllowTacticalCommands(1))
    )");
    segment.strategic = false;
    segment.tactical = true;
    run(L, "assert(not Game.IsAllowStrategicCommands(2) and Game.IsAllowTacticalCommands(2))");

    GameCore::Game::DiplomaticRelations relations{3};
    Influence::EnvoyOrders envoys{relations};
    Identity::Context identity;
    Components::Context parent;
    Components::Game registry{parent, {}};
    f.game.components = &registry;
    registry.trade_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Trade::Manager::CreateComponent(f.map), "TradeManager");
    registry.quests_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Quests::Manager::CreateComponent(f.gameplay, envoys), "GameQuests");
    registry.heroes_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Game::HeroesManager::CreateComponent(identity), "HeroesManager");
    registry.barbarian_index = registry.GetComponentCount();
    registry.AddComponent(std::make_unique<GameCore::Barbarian::Manager>(), "BarbarianManager");
    run(L, R"(
        local function same(get, name)
            local object = get()
            assert(object.TypeName == name and object == get())
        end
        same(Game.GetTradeManager, 'TradeManager')
        same(Game.GetQuestsManager, 'QuestsManager')
        same(Game.GetHeroesManager, 'GameHeroesManager')
        same(Game.GetBarbarianManager, 'IBarbarianTribes')
    )");
    f.game.components = nullptr;

    Test::DefinitionContext context;
    CityTransfer::World transfers{f.cities};
    Elimination::World effects{transfers, context};
    effects.victories = {{GameCore::Utilities::MakeHash("VICTORY_DIPLOMATIC"), true, false}};
    effects.defeats = {{GameCore::Utilities::MakeHash("DEFEAT_TEST"), true, false}};
    GameCore::Player::Congress member;
    GameCore::Player::Stats stats{f.grants.State(0).treasury, member};
    CityTransfer::Player player{transfers, 0};
    CityTransfer::Roster roster{player};
    roster.grants.statistics = &stats;
    stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(7 * 256));
    f.game.EditTeamPlayers(GameCore::TeamTypes(0)) = {&f.game.players[0]};
    GameCore::Game::VictoryManager victory{effects};
    f.game.victory = &victory;
    victory.Initialize();
    check(victory.InitializePlayer({0, 0}), "victory roster");
    auto set = std::dynamic_pointer_cast<GameEffects::RequirementSets::SimpleRequirementSet>(victory.GetVictoryRequirements(0, 0));
    check(bool(set), "live victory requirements");
    set->SetInstanceId(71);
    run(L, R"(
        assert(Game.IsVictoryEnabled('VICTORY_DIPLOMATIC') and Game.IsVictoryEnabled(0))
        assert(not Game.IsVictoryEnabled('0') and not Game.IsVictoryEnabled(99))
        assert(Game.IsDefeatEnabled('DEFEAT_TEST') and not Game.IsDefeatEnabled(-1))
        assert(not pcall(Game.IsDefeatEnabled, {}) and not pcall(Game.IsVictoryEnabled, false))
        assert(Game.GetVictoryRequirements(0,'VICTORY_DIPLOMATIC') == 71)
        assert(Game.GetVictoryRequirements(1,0) == -1 and Game.GetDefeatRequirements(2,0) == -1)
        assert(not pcall(Game.GetDefeatRequirements,0,{}) and not pcall(Game.GetVictoryRequirements,nil,0))
        assert(select('#', Game.GetVictoryProgressForTeam(0,2)) == 0)
        assert(not pcall(Game.GetVictoryProgressForTeam,0,nil))
        assert(Game.GetVictoryProgressForTeam('0',0) == 0.3499999940395355)
        assert(Game.GetVictoryProgressForTeam('VICTORY_DIPLOMATIC',0) == 0.3499999940395355)
        assert(select('#', Game.RetirePlayer(-1)) == 0 and select('#', Game.SetWinningTeam(-1,0)) == 0)
        assert(select('#', Game.GetWinningTeam()) == 0 and select('#', Game.SetWinningTeam(2,0)) == 0)
        Game.SetWinningTeam(1,0)
        local team, type = Game.GetWinningTeam()
        assert(team == 2 and type == 0 and select('#', Game.GetWinningTeam()) == 2)
        assert(select('#', Game.RetirePlayer(1)) == 0)
    )");
    check(!f.processor.players[1].alive && victory.GetWinningTeam() == 2, "live defeat and winner");
    f.game.victory = nullptr;
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
}

void exercise() {
    RulesFixture f;
    f.world.Initialize();
    GameCore::Map::River::Manager rivers{f.yields};
    lua::ScriptMapBindings host{{f.world}, rivers};
    Components::Context parent;
    Components::Game registry{parent, {}};
    f.game.components = &registry;
    std::unique_ptr<lua_State, decltype(&lua_close)> state(luaL_newstate(), lua_close);
    auto* L = state.get();
    check(L, "Lua state");
    luaL_openlibs(L);
    host.Bind(L);
    lua::IMap::Register(L);
    lua::XP1::IGame::Register(L);
    lua::IGameEras::Register(L);
    lua::XP2::IGameFalloutManager::Register(L);
    run(L, R"(
        assert(select('#', Game.GetEras()) == 1 and Game.GetEras() == nil)
        assert(select('#', Game.GetGreatPeople()) == 1 and Game.GetGreatPeople() == nil)
        assert(Game.GetReligion() == nil and Game.GetFalloutManager() == nil)
    )");

    registry.fallout_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Game::Fallout::Manager::CreateComponent(f.map, f.game), "GameFalloutManager");
    auto& fallout = *GameCore::Game::Fallout::Manager::Edit(registry);
    fallout.OnMapInitialized();
    fallout.AddNuclearReactor(6, 4);
    fallout.reactors[0].age = 17;
    fallout.reactors[0].last_accident = 9;
    f.yields.plots.at(6).city_id = 65540;
    std::vector<std::pair<int, bool>> changes;
    fallout.signal = [&](PlotCoord p, int turns, bool work) {
        check(p == PlotCoord{1, 1}, "fallout coordinate");
        changes.emplace_back(turns, work);
    };
    run(L, R"(
        local m = Game.GetFalloutManager()
        assert(m == Game.GetFalloutManager() and not pcall(m.AddFallout,6,5))
        assert(m:GetReactorCount() == 1 and select('#', m:GetReactorByIndex(1)) == 0)
        local reactor = m:GetReactorByIndex(0)
        assert(reactor.PlotIndex == 6 and reactor.Owner == 4 and reactor.CityID == 65540)
        assert(reactor.Age == 17 and reactor.LastAccidentTurn == 9)
        p = Map.GetPlotByIndex(6)
        assert(m:GetFalloutTurnsRemaining() == -1 and not m:HasFallout(-1))
        assert(not m:GetFalloutPreventsWork(1,2,3))
        m:AddFallout(-1,5)
        m:AddFallout(6)
        assert(not pcall(m.AddFallout,m,{TypeName='Plot'},9))
        assert(select('#',m:AddFallout(p,'5')) == 0)
        m:AddFallout(6,2)
        assert(m:GetFalloutTurnsRemaining(1,1) == 5 and m:HasFallout(p))
        m:SetFalloutPreventsWork(p,false)
        assert(not m:GetFalloutPreventsWork(6))
        m:SetFalloutPreventsWork(6,0)
        assert(m:GetFalloutPreventsWork(1,1))
        m:SetFalloutTurnsRemaining(1,1,99)
        assert(m:GetFalloutTurnsRemaining(p) == 1)
        m:RemoveFallout(1,1)
        assert(not m:HasFallout(6))
        assert(m:GetFalloutDamageOverride() == -1)
        m:SetFalloutDamageOverride('14')
        assert(m:GetFalloutDamageOverride() == 14)
    )");
    check(changes == std::vector<std::pair<int, bool>>{{5,true},{5,true},{5,false},{5,true},{1,true},{0,true}}
          && fallout.damage_override == 14, "duration, work and ordered fallout signals");
    int plot = -2, next = -2;
    lua_getfield(L, lua::detail::globals, "p");
    check(lua::Utility::GetPlotIndex(L, &plot, 1, 0, &next) && plot == 6 && next == 1, "plot argument");
    lua_settop(L, 0);
    check(!lua::Utility::GetPlotIndex(L, &plot, 1, 0, &next) && plot == 6 && next == 1, "absent argument");
    lua_pushinteger(L, 2);
    check(lua::Utility::GetPlotIndex(L, &plot, 1, 0, &next) && plot == 2 && next == 2, "linear index");
    lua_pushinteger(L, 1);
    check(lua::Utility::GetPlotIndex(L, &plot, 1, 0, &next) && plot == 7 && next == 3, "coordinates");
    lua_settop(L, 0);

    Test::DefinitionContext context;
    auto& repo = *(context.context.m_pkDefinitions = std::make_unique<def::Repository>());
    constexpr Hash hashes[]{0x4321, 0xffff1234};
    auto group = std::make_unique<def::BeliefClass>();
    group->SetCollectionIndex(0);
    group->SetBeliefClassType("CLASS_TEST");
    group->SetMaxInReligion(2);
    auto* limit = group.get();
    const_cast<def::BeliefClassCollection&>(repo.GetBeliefClassDefinitions()).push_back(std::move(group));
    for (auto hash : hashes) {
        auto belief = std::make_unique<def::Belief>();
        belief->SetCollectionIndex(repo.GetBeliefDefinitions().size());
        belief->m_BeliefTypeHash = hash;
        belief->SetBeliefClassType("CLASS_TEST");
        belief->SetBeliefClassTypeReference(limit);
        const_cast<def::BeliefCollection&>(repo.GetBeliefDefinitions()).push_back(std::move(belief));
    }
    constexpr Id players[]{2,3,4};
    f.grants.State(2);
    f.grants.State(3);
    f.grants.State(4);
    auto instance = GameCore::Game::Religion::CreateComponent(f.map, f, f.faith);
    auto& religions = *instance;
    religions.ever_alive_players = players;
    f.faith.players[2].pantheon = 1;
    registry.religion_index = registry.GetComponentCount();
    registry.AddComponent(std::move(instance), "GameReligion");
    religions.beliefs.hashes = hashes;
    religions.religions.Edit().push_back({.type=3, .founder=2});
    auto unsubscribe = religions.belief_added.Subscribe([&](int player, int type, int belief) {
        check(player == 2 && type == 3 && religions.GetReligions()[0].beliefs.back() == GameCore::BeliefTypes{belief},
              "belief inserted before signal");
        f.trace += 'S';
    });
    run(L, R"(
        local r = Game.GetReligion()
        assert(r == Game.GetReligion() and not pcall(r.AddBelief,2,0))
        assert(r:HasBeenFounded('3') == true and r:HasBeenFounded(0) == false)
        assert(r:HasBeliefEachType(3,2) and r:IsNewTypeForReligion(1,3))
        assert(r:IsInSomePantheon(1) and not r:IsInSomePantheon(-1))
        assert(not r:IsInSomeReligion(0) and not r:IsTooManyForReligion(1,3))
        r:AddBeliefHash(2,123456)
        r:AddBelief(1,0)
        assert(select('#',r:AddBelief('2',0)) == 0)
        assert(r:IsInSomeReligion(0) and not r:IsTooManyForReligion(1,3))
        r:AddBeliefHash(2,0x4321)
        assert(select('#',r:AddBeliefHash(2,-60876)) == 0)
        assert(r:IsTooManyForReligion('1',3) and not r:IsTooManyForReligion(-1,3))
        assert(not r:IsTooManyForReligion(0,2) and not r:IsNewTypeForReligion(1,3))
        local rows = r:GetReligions()
        assert(#rows == 1 and rows[1].Founder == 2 and rows[1].Religion == 3)
        assert(rows[1].Beliefs[1] == 0 and rows[1].Beliefs[2] == 1)
        rows[1].Beliefs[1] = 999
        assert(select('#',r:AddBuilding(3,7)) == 0)
    )");
    unsubscribe();
    check(f.trace == "SBRASBRA" && religions.GetReligions()[0].beliefs == GameCore::Game::BeliefList{GameCore::BeliefTypes{0}, GameCore::BeliefTypes{1}},
          "invalid, duplicate and signed-hash belief order");

    constexpr Hash types[]{0x4001, 0x4002};
    religions.religion_hashes = types;
    run(L, R"(
        local r = Game.GetReligion()
        r:FoundPantheonHash(3,0x4321)
        assert(r:IsInSomePantheon(0))
        r:FoundPantheon(4,0)
        r:FoundReligion(3,1,'Test')
        r:FoundReligion(3,0,'Duplicate')
        local rows = r:GetReligions()
        assert(#rows == 2 and rows[2].CustomName == 'Test' and rows[2].Founder == 3)
        assert(rows[2].Religion == 1 and #rows[2].Beliefs == 0)
    )");
    check(f.faith.players[3].GetPantheon() == 0 && f.faith.players[4].GetPantheon() == -1 &&
          religions.IsEnabledByThisReligion(3, 7) &&
          religions.GetReligions()[1].founded_turn == f.game.GetCurrentGameTurn(),
          "pantheon collision, enabled building and founding turn");
    using R = GameCore::ReligionTypes;
    using B = GameCore::BeliefTypes;
    auto& game = religions;
    game.religions.Edit().push_back({.type=0, .founder=4, .beliefs={GameCore::BeliefTypes{0}}});
    game.religions.Edit().push_back({.type=3, .founder=5, .beliefs={GameCore::BeliefTypes{-1}, GameCore::BeliefTypes{1}, GameCore::BeliefTypes{1}, GameCore::BeliefTypes{42}}});
    check(game.HasBeenFounded(R(0)) && !game.HasBeenFounded(R(-1)), "exact founded type");
    check(game.GetNumBeliefsOfClass(limit->GetTypeHash(), R(3)) == 4 &&
          game.GetNumBeliefsOfClass(limit->GetTypeHash() + 1, R(3)) == 0,
          "all matching rows, duplicates, invalid entries and class mismatch");
    limit->SetMaxInReligion(-1);
    check(game.IsTooManyForReligion(B(0), R(12)) && !game.IsTooManyForReligion(B(4), R(12)),
          "signed limit on absent religion and invalid belief");

    add(repo.GetGreatPersonIndividualDefinitions(), &def::GreatPersonIndividual::m_GreatPersonIndividualTypeHash,
        GameCore::Utilities::MakeHash("PERSON"));
    add(repo.GetGreatPersonClassDefinitions(), &def::GreatPersonClass::m_GreatPersonClassTypeHash,
        GameCore::Utilities::MakeHash("CLASS"));
    add(repo.GetEraDefinitions(), &def::Era::m_EraTypeHash, 0x1234);
    registry.great_people_index = registry.GetComponentCount();
    registry.AddComponent(GameCore::Game::GreatPeople::CreateComponent(), "GreatPeople");
    auto& people = *GameCore::Game::GreatPeople::Edit(registry);
    people.classes = {{.unit=0, .district=0}};
    people.individuals = {{0,0,3},{0,0,2}};
    people.eras = {{0,50}};
    Score::Eras scores;
    registry.eras_index = registry.GetComponentCount();
    registry.AddComponent(std::make_unique<GameCore::Game::Eras>(f.game, people, f.techs, f.culture, scores), "GameEras");
    auto& eras = *GameCore::Game::Eras::Edit(registry);
    GreatPeople::GreatGrants grants{f.grants, eras, f.defs};
    people.grants = &grants;
    people.turn = 17;
    people.current_era = -1;
    run(L, R"(
        eras = Game.GetEras()
        assert(eras.TypeName == 'GameEras' and eras == Game.GetEras())
        assert(select('#', eras:GetCurrentEra()) == 1 and eras:GetCurrentEra() == -1)
        assert(not pcall(eras.GetCurrentEra, Game.GetGreatPeople()))
    )");
    people.start_era = people.current_era = 0;
    people.gameplay = &f.gameplay;
    people.present = {{0,-1,0,0,42}};
    f.gameplay.Initialize(3);
    f.defs.districts = {{0x3001}};
    f.grants.types = {{.hash=0x4000, .base_moves=3}};
    f.grants.plot = [](const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&) { return init::PlacementPlot{}; };
    f.config.slots[0].level = init::major;
    auto& owner = f.grants.State(0);
    f.game.players[0].location = {1,1};
    auto signal = f.game.GetSignals().great_person_created.Subscribe([&](auto* unit, int id, int yield, int percent) {
        check(unit->IsGreatPerson() && id == 0 && yield == -1 && percent == 0 && people.past.timeline.size() == 1,
              "default grant parameters and signal after timeline");
        f.trace += 'G';
    });
    run(L, R"(
        local g = Game.GetGreatPeople()
        assert(eras:GetCurrentEra() == 0)
        assert(select('#', g:IsClassAvailable(0)) == 1 and g:IsClassAvailable('0') == true)
        assert(g:IsClassAvailable(-1) == false and g:IsClassAvailable(1) == false)
        assert(not pcall(g.IsClassAvailable, eras, 0))
        assert(g == Game.GetGreatPeople() and not pcall(g.GrantPerson,0,0,0,0,0))
        assert(not pcall(g.GrantPerson,g,0,0,0,0,-1))
        g:GrantPerson('MISSING',0,0,0,0)
    )");
    check(f.gameplay.calls == 0 && owner.units.empty(), "unknown person has no effects");
    run(L, "assert(select('#', Game.GetGreatPeople():GrantPerson('PERSON','CLASS',0x1234,-9,0,true)) == 0)");
    signal();
    check(owner.units.size() == 1 && f.trace.ends_with('G') && people.past.timeline[0].cost == -9 &&
          people.past.timeline[0].turn == 17 && people.present[0].individual == 1 && f.gameplay.calls == 1,
          "grant, replacement and one RNG draw despite trailing true");
    GameCore::Context::Globals::ms_pkCurrentContext = nullptr;
    f.game.components = nullptr;
}
} // namespace

int main() {
    try {
        mapDefinitions();
        game_state();
        exercise();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

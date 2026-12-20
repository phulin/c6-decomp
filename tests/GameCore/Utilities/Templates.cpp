#include "Database/Sqlite.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/AI/Lists/Functions.hpp"
#include "GameCore/AI/MoveList.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/Definition/AllowedMove.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/CachedValue.hpp"
#include "GameCore/InitializeOnUse.hpp"
#include "GameCore/Pathfinder/NodeVector.hpp"
#include "GameCore/BoundedKnapsack.hpp"
#include "GameCore/AI/GreatWorkComboInfo.hpp"
#include "GameCore/AI/DealItemEval.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/WorldBuilder/Command/Manager.hpp"

#include <algorithm>
#include <bit>
#include <stdexcept>
#include <type_traits>

void test_handler_add_list_directly_triggered_trees();

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace {
void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

using Q8 = FixedPointT<8>;

void caches() {
    GameCore::CachedValue<Q8> cache;
    const auto& read = cache;
    check(!read.IsCached(), "initial cache");
    const auto& value = read.Set(Q8::FromRaw(-513));
    check(&value == &read.Get() && value.raw == -513 && read.IsCached(), "const write-through");
    auto copy = cache;
    auto moved = std::move(copy);
    check(copy.IsCached() && moved.IsCached() && moved.Get() == value && copy.Get() == value, "Q8 move");
    cache.Reset();
    check(!cache.IsCached() && value.raw == -513, "reset retains storage");
    moved = cache;
    cache.Set(Q8::FromRaw(42));
    check(!moved.IsCached() && moved.Get().raw == -513 && value.raw == 42, "independent invalid copy");

    using Lazy = GameCore::InitializeOnUse<int>;
    int calls = 0;
    const int* inner = nullptr;
    std::weak_ptr<int> owner;
    {
        auto capture = std::make_shared<int>(-72);
        owner = capture;
        const Lazy lazy([&, capture] {
            ++calls;
            inner = &lazy.Get();
            return *capture;
        });
        capture.reset();
        check(!calls && !owner.expired(), "defer initializer");
        check(lazy.Get() == -72 && inner == &lazy.Get() && calls == 1, "guard before reentry");
    }
    check(owner.expired(), "release initializer");
    const Lazy empty({});
    check(&empty.Get() == &empty.Get(), "empty initializer returns storage");
}

void nodes() {
    using namespace GameCore::Pathfinder;
    struct Nodes : NodeVector<PackedCoord, 6> {
        using NodeVector::Destroy;
        using NodeVector::RequestLinearBlock;
    };
    static_assert(sizeof(Nodes) == 24 && sizeof(PackedCoord) == 2);
    Nodes nodes;
    auto push = [&](std::uint16_t raw) {
        const auto count = nodes.size();
        check(nodes.push_back(std::bit_cast<PackedCoord>(raw)) == count + 1, "post-increment length");
    };
    check(!nodes.size(), "initial length");
    for (unsigned i = 1; i <= 6; ++i) push(i);
    auto* local = &nodes[0];
    nodes.Destroy(local, 6);
    nodes.RequestLinearBlock(6, true);
    check(&nodes[0] == local && nodes[5].value == 6, "six inline coordinates");
    push(7);
    check(&nodes[0] != local, "seventh spills");
    push(8);
    auto* external = &nodes[0];
    for (unsigned i = 9; i <= 14; ++i) push(i);
    check(external == &nodes[0], "second allocation doubles to fourteen");
    for (unsigned i = 0; i < 14; ++i) check(nodes[i].value == i + 1, "packed order");
    nodes.clear();
    push(0xabcd);
    nodes.RequestLinearBlock(8, false);
    check(nodes.size() == 1 && &nodes[0] == external, "clear and nonexact shrink retain capacity");
    nodes.RequestLinearBlock(9, true);
    check(nodes[0].value == 0xabcd && nodes.size() == 1, "exact external shrink");
    nodes.RequestLinearBlock(6, false);
    check(!nodes.size(), "release clears size before moving inline");
    push(11);
    check(&nodes[0] == local && nodes[0].value == 11, "inline storage reused");
    for (unsigned i = 0; i < 9; ++i) push(i);
}

struct Query final : Database::IDatabaseQuery1 {
    std::vector<int>& order;
    int id;
    Query(std::vector<int>& order, int id) : order(order), id(id) {}
    void Destroy() override {
        order.push_back(id);
        this->~Query();
        ::operator delete(this);
    }
    int GetInt(int column) override { return -17 - column; }
    bool Step() override { throw 1; }
    bool Reset() override { throw 1; }
    bool Bind(int, const char*, bool) override { std::terminate(); }
    bool Bind(int, int) override { throw 1; }
    int ColumnType(int) override { throw 1; }
    const char* GetText(int) override { throw 1; }
    bool GetBool(int) override { throw 1; }
    float GetFloat(int) override { throw 1; }
};
} // namespace

namespace GameCore::Definition {
struct RepositoryTest {
    static void populate(Repository& repo) {
        for (int i = 0; i < 2; ++i) repo.m_ResourceDefinitions.push_back(std::make_unique<Resource>());
        for (int i = 0; i < 4; ++i) repo.m_FeatureDefinitions.push_back(std::make_unique<Feature>());
        for (int i = 0; i < 6; ++i) repo.m_YieldDefinitions.push_back(std::make_unique<Yield>());
    }
};
} // namespace GameCore::Definition

namespace GameCore::AI::Lists {
struct HandlerTest {
    template<class T>
    static void lifecycle() {
        std::vector<int> order;
        for (bool reset : {false, true}) {
            order.clear();
            {
                Handler<T> handler;
                check(!handler.m_leaderQuery && !handler.m_civilizationQuery && !handler.m_agendaQuery
                      && !handler.m_listQuery && !handler.m_countFcn && !handler.m_indexFcn
                      && !handler.m_listInitializationFcn && !handler.m_primaryValueFcn
                      && !handler.m_modValueFcn && !handler.m_listRetrievalFcn, "empty handler");
                handler.m_leaderQuery.reset(new Query(order, 1));
                handler.m_civilizationQuery.reset(new Query(order, 2));
                handler.m_agendaQuery.reset(new Query(order, 3));
                auto* list = new Query(order, 4);
                handler.m_listQuery.reset(list);
                handler.m_countFcn = [] { return 71; };
                if (reset) {
                    handler.Uninitialize();
                    handler.Uninitialize();
                    check(order == std::vector{1, 2, 3} && handler.m_listQuery.get() == list
                          && handler.m_countFcn() == 71, "partial query release");
                }
            }
            check(order == (reset ? std::vector{1, 2, 3, 4} : std::vector{4, 3, 2, 1}), "query teardown");
        }
    }

    static void globalHandlers(GlobalAi& ai) {
        check(&ai.GetAgendaHandler() == &ai.m_favoredAgendaQuery, "GetAgendaHandler");
        check(&ai.GetCivicsHandler() == &ai.m_favoredCivicQuery, "GetCivicsHandler");
        check(&ai.GetPoliciesHandler() == &ai.m_favoredPolicyQuery, "GetPoliciesHandler");
        check(&ai.GetProjectsHandler() == &ai.m_favoredProjectQuery, "GetProjectsHandler");
        check(&ai.GetResolutionHandler() == &ai.m_favoredResolutionQuery, "GetResolutionHandler");
        check(&ai.GetDiscussionHandler() == &ai.m_favoredDiscussionQuery, "GetDiscussionHandler");
        check(&ai.GetTechsHandler() == &ai.m_favoredTechQuery, "GetTechsHandler");
        check(&ai.GetTriggeredTreesHandler() == &ai.m_triggeredBehaviorTreesQuery, "GetTriggeredTreesHandler");
        check(&ai.GetWondersHandler() == &ai.m_favoredWonderQuery, "GetWondersHandler");
        check(&ai.GetDistrictsHandler() == &ai.m_favoredDistrictQuery, "GetDistrictsHandler");
        check(&ai.GetCommemorationsHandler() == &ai.m_favoredCommemorationsQuery, "GetCommemorationsHandler");
        check(&ai.GetTechBoostHandler() == &ai.m_techBoostSupportQuery, "GetTechBoostHandler");
        check(&ai.GetAllianceHandler() == &ai.m_favoredAllianceQuery, "GetAllianceHandler");
        check(&ai.GetDiploActionHandler() == &ai.m_favoredDiploActionQuery, "GetDiploActionHandler");
        check(&ai.GetCitySiteHandler() == &ai.m_citySiteQuery, "GetCitySiteHandler");
        check(&ai.GetPseudoYieldBonusHandler() == &ai.m_playerPseudoYieldBonusQuery, "GetPseudoYieldBonusHandler");
        check(&ai.GetScoutUseHandler() == &ai.m_scoutUseQuery, "GetScoutUseHandler");
        check(&ai.GetYieldBonusHandler() == &ai.m_playerYieldBonusQuery, "GetYieldBonusHandler");
        check(&ai.GetYieldSensitivityHandler() == &ai.m_playerYieldSensitivityQuery, "GetYieldSensitivityHandler");
        check(&ai.GetUnitPreferenceHandler() == &ai.m_unitPreferenceQuery, "GetUnitPreferenceHandler");
        check(&ai.GetCitySettlementHandler() == &ai.m_citySettlementQuery, "GetCitySettlementHandler");
        check(&ai.GetCitySpecializationHandler() == &ai.m_citySpecializationQuery, "GetCitySpecializationHandler");
        check(&ai.GetHomelandMoveHandler() == &ai.m_homelandMoveQuery, "GetHomelandMoveHandler");
        check(&ai.GetSavingsHandler() == &ai.m_savingsQuery, "GetSavingsHandler");
        check(&ai.GetTacticsMoveHandler() == &ai.m_tacticalMoveQuery, "GetTacticsMoveHandler");
        check(&ai.GetOperationsHandler() == &ai.m_operationsQuery, "GetOperationsHandler");
        check(&ai.GetPerWarOperationsHandler() == &ai.m_perWarOperationsQuery, "GetPerWarOperationsHandler");
        check(&ai.GetUnitPriorityHandler() == &ai.m_unitPriorityQuery, "GetUnitPriorityHandler");
        check(&ai.GetVictoryStrategyHandler() == &ai.m_victoryStrategyQuery, "GetVictoryStrategyHandler");
        check(&ai.GetCityEventHandler() == &ai.m_cityTriggersQuery, "GetCityEventHandler");

        const auto& city = ai.GetCitySiteHandler().m_defaultValue;
        check(city.ResourceValues.size() == 2 && city.FeatureValues.size() == 4 &&
              city.YieldValues.size() == 6, "city site defaults after late definition binding");
        check(ai.GetTriggeredTreesHandler().m_defaultValue.Priority == 3 &&
              ai.GetTechBoostHandler().m_defaultValue.OperationNameHash == UINT32_MAX &&
              ai.GetCityEventHandler().m_defaultValue.GetLength() == 0, "global handler defaults");

        std::vector<int> order;
        {
            GlobalAi other;
            check(other.GetCitySiteHandler().m_defaultValue.YieldValues.size() == 6,
                  "city site defaults with live definitions");
            other.GetTacticsMoveHandler().m_leaderQuery.reset(new Query(order, 3));
            other.GetCivicsHandler().m_agendaQuery.reset(new Query(order, 1));
            other.GetHomelandMoveHandler().m_civilizationQuery.reset(new Query(order, 2));
            other.GetCityEventHandler().m_leaderQuery.reset(new Query(order, 4));
            other.GetYieldBonusHandler().m_agendaQuery.reset(new Query(order, 5));
            other.GetOperationsHandler().m_leaderQuery.reset(new Query(order, 7));
            other.GetTacticsMoveHandler().m_listQuery.reset(new Query(order, 8));
            other.GetCityEventHandler().m_listQuery.reset(new Query(order, 6));
            other.GetCityEventHandler().m_defaultValue = "CITY_EVENT";
            check(!ai.GetTacticsMoveHandler().m_leaderQuery &&
                  ai.GetCityEventHandler().m_defaultValue.GetLength() == 0, "owner isolation");
            other.Uninitialize();
            check(order == std::vector{1, 2, 3, 4, 5} && other.GetOperationsHandler().m_leaderQuery &&
                  other.GetTacticsMoveHandler().m_listQuery &&
                  other.GetCityEventHandler().m_defaultValue == "CITY_EVENT", "selective query cleanup");
        }
        check(order == std::vector{1, 2, 3, 4, 5, 6, 7, 8}, "reverse destruction of remaining queries");
    }

    // Supply callbacks to isolate the shared traversal from the other (pending) list initializers.
    template<class T>
    static void traversal() {
        Handler<T> handler{};
        typename Handler<T>::LIST values;
        if constexpr (std::is_same_v<T, CitySiteEvaluation>) {
            handler.m_defaultValue.Condition = CitySiteConditions{1};
            handler.m_defaultValue.ResourceClassValues[0] = 42;
            handler.m_defaultValue.TooltipString = "site";
        }
        handler.m_leaderQuery = Factory::MakeLeaderQuery("AllowedMoves", "AllowedMoveType", "Homeland");
        handler.m_civilizationQuery = Factory::MakeCivilizationQuery("AllowedMoves", "AllowedMoveType", "Homeland");
        handler.m_countFcn = [] { return 5; };
        handler.m_indexFcn = [](int row) { return Definitions::GetAllowedMoveDefinitions().AtRow(row)->GetCollectionIndex(); };
        std::vector<int> seen;
        handler.m_listInitializationFcn = [&](auto& list) {
            check(list.size() == 5 && &list == &values && seen.empty(), "initialize sized list before stepping");
            if constexpr (std::is_same_v<T, CitySiteEvaluation>) {
                check(list[0].Condition == CitySiteConditions{1} && list[0].TooltipString == "site" &&
                      list[0].ResourceClassValues[0] == 42, "copy city site defaults");
                list[0].ResourceClassValues[0] = 2;
                check(list[1].ResourceClassValues[0] == 42, "independent city site arrays");
            }
        };
        handler.m_modValueFcn = [&](Database::IDatabaseQuery1* query, T& value, bool remove) {
            check(!remove && &values[handler.m_indexFcn(query->GetInt(0))] == &value, "addressable entry");
            seen.push_back(query->GetInt(5));
        };
        handler.ExecuteLeaderQuery(values, "LEADER_BARBARIAN", CivilizationTypes{0}, HandicapTypes{1});
        check(seen == std::vector{42, 43, 44, 41, 70}, "leader order by indexer row, civilization last");
    }

    static void indices(Game::Instance& first) {
        const auto& original = first.GetGlobalAi().indices;
        check(original.tactics.MOVE_TO_SAFETY == MoveType{0} && original.tactics.MOVE_EXPLORE == MoveType{1} &&
              original.tactics.MOVE_END_TURN == MoveType{2} && original.tactics.MOVE_PROMOTE_UNIT == MoveType{3} &&
              original.tactics.MOVE_PLUNDER_TRADER == MoveType{4} && original.tactics.MOVE_HEAL == MoveType{-1},
              "global startup uses collection indexes despite sparse row IDs and move values");

        auto* previous = Context::Globals::GetContext();
        auto second = std::make_unique<Simulation::Test::DefinitionContext>();
        second->context.m_pkDefinitions = std::make_unique<Definition::Repository>();
        Game::Instance game;
        game.global_ai = &second->global_ai;
        Context::Globals::ms_pkCurrentGame = &game;
        const auto seed = game.gameplay.GetSeed();
        const auto draws = game.gameplay.GetCallCount();
        auto& moves = const_cast<Definition::AllowedMoveCollection&>(Definitions::GetAllowedMoveDefinitions());
        for (const char* name : {"Promotion", "Zombie Horde Attack", "Heal", "Move to Safety"}) {
            auto row = std::make_unique<Definition::AllowedMove>();
            row->SetCollectionIndex(moves.GetCount());
            row->SetAllowedMoveType(name);
            moves.push_back(std::move(row));
        }
        auto& events = const_cast<Definition::AiEventCollection&>(Definitions::GetAiEventDefinitions());
        for (const char* name : {"AI_EVENT_GAIN_CIVIC", "AI_EVENT_GREAT_PERSON_GAINED", "AI_EVENT_GAIN_civic"}) {
            auto row = std::make_unique<Definition::AiEvent>();
            row->SetCollectionIndex(events.GetCount());
            row->SetEventType(name);
            events.push_back(std::move(row));
        }
        auto& units = const_cast<Definition::UnitCollection&>(Definitions::GetUnitDefinitions());
        auto builder = std::make_unique<Definition::Unit>();
        builder->SetUnitType("UNIT_BUILDER");
        builder->SetCollectionIndex(0);
        units.push_back(std::move(builder));
        InitializeIndices();
        const auto& ids = GlobalAi::Get().indices;
        check(ids.tactics.MOVE_PROMOTE_UNIT == MoveType{0} && ids.tactics.MOVE_ZOMBIE_HORDE == MoveType{1} &&
              ids.tactics.MOVE_HEAL == MoveType{2} && ids.tactics.MOVE_TO_SAFETY == MoveType{3} &&
              ids.tactics.MOVE_EXPLORE == MoveType{-1} && original.tactics.MOVE_PROMOTE_UNIT == MoveType{3},
              "reordered independent catalog keeps the first session intact");
        check(ids.UNIT_BUILDER == UnitTypes{0} && ids.events.AI_EVENT_GAIN_CIVIC == AiEvent{2} &&
              ids.events.AI_EVENT_MANAGE_GREAT_PERSON == AiEvent{1}, "literal spelling and case from the pinned image");
        moves.clear();
        units.clear();
        events.clear();
        InitializeIndices();
        check(ids.tactics.MOVE_PROMOTE_UNIT == MoveType{-1} && ids.tactics.MOVE_ZOMBIE_HORDE == MoveType{-1} &&
              ids.UNIT_BUILDER == UnitTypes{-1} && ids.events.AI_EVENT_GAIN_CIVIC == AiEvent{-1} &&
              game.gameplay.GetSeed() == seed && game.gameplay.GetCallCount() == draws,
              "empty definitions replace prior indices without gameplay draws");
        Context::Globals::ms_pkCurrentGame = &first;
        Context::Globals::ms_pkCurrentContext = previous;
    }

    static void moveQueries() {
        sqlite3* raw{};
        check(sqlite3_open(":memory:", &raw) == 0, "open move catalog");
        std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
        // Gameplay schema subset. Sparse row IDs distinguish collection indexes, AllowedMoves.Value,
        // and AiFavoredItems.rowid. The difficulty and civilization overlays are synthetic.
        check(sqlite3_exec(raw, R"(
            CREATE TABLE TypeProperties(Type TEXT, Name TEXT, Value TEXT);
            CREATE TABLE SavingTypes(SavingType TEXT PRIMARY KEY);
            INSERT INTO SavingTypes(rowid,SavingType) VALUES (9,'SAVING_UNITS');
            CREATE TABLE Alliances(AllianceType TEXT PRIMARY KEY, Description TEXT, Name TEXT);
            INSERT INTO Alliances VALUES ('ALLIANCE_RESEARCH','Research','Research'),
                                         ('ALLIANCE_MILITARY','Military','Military');
            CREATE TABLE AllowedMoves(AllowedMoveType TEXT PRIMARY KEY, Value INTEGER NOT NULL,
                IsHomeland BOOLEAN NOT NULL DEFAULT 0, IsTactical BOOLEAN NOT NULL DEFAULT 0);
            CREATE TABLE Leaders(LeaderType TEXT PRIMARY KEY, Name TEXT NOT NULL, InheritFrom TEXT,
                OperationList TEXT, IsBarbarianLeader BOOLEAN DEFAULT 0, SceneLayers INTEGER DEFAULT 0,
                Sex TEXT DEFAULT 'Male', SameSexPercentage INTEGER DEFAULT 0);
            CREATE TABLE LeaderTraits(LeaderType TEXT, TraitType TEXT, PRIMARY KEY(LeaderType,TraitType));
            CREATE TABLE Civilizations(CivilizationType TEXT PRIMARY KEY, Name TEXT, Description TEXT, Adjective TEXT,
                RandomCityNameDepth INTEGER DEFAULT 1, StartingCivilizationLevelType TEXT, Ethnicity TEXT);
            CREATE TABLE CivilizationTraits(CivilizationType TEXT, TraitType TEXT, PRIMARY KEY(CivilizationType,TraitType));
            CREATE TABLE AgendaTraits(AgendaType TEXT, TraitType TEXT, PRIMARY KEY(AgendaType,TraitType));
            CREATE TABLE Difficulties(DifficultyType TEXT PRIMARY KEY, Name TEXT NOT NULL);
            CREATE TABLE AiLists(ListType TEXT NOT NULL, LeaderType TEXT, AgendaType TEXT, System TEXT NOT NULL,
                MinDifficulty TEXT, MaxDifficulty TEXT, PRIMARY KEY(ListType,LeaderType,AgendaType));
            CREATE TABLE AiFavoredItems(ListType TEXT, Item TEXT NOT NULL, Favored BOOLEAN NOT NULL DEFAULT 1,
                Value INTEGER NOT NULL DEFAULT 0, StringVal TEXT, MinDifficulty TEXT, MaxDifficulty TEXT,
                TooltipString TEXT, PRIMARY KEY(ListType,Item,Favored,Value,StringVal));
            INSERT INTO AllowedMoves(rowid,AllowedMoveType,Value,IsHomeland,IsTactical) VALUES
                (2,'Move to Safety',1,1,1),(3,'Explore Land',2,1,0),(4,'End Turn',3,1,0),
                (18,'Promotion',17,1,1),(24,'Plunder Trader',23,1,1);
            INSERT INTO Leaders(LeaderType,Name,InheritFrom) VALUES
                ('LEADER_BARBARIAN','Barbarian',NULL),('LEADER_MINOR_CIV_DEFAULT','Default',NULL),
                ('LEADER_MINOR_CIV_SCIENTIFIC','Scientific','LEADER_MINOR_CIV_DEFAULT'),
                ('LEADER_MINOR_CIV_GENEVA','Geneva','LEADER_MINOR_CIV_SCIENTIFIC');
            INSERT INTO LeaderTraits VALUES ('LEADER_BARBARIAN','TRAIT_LEADER_BARBARIAN'),
                ('LEADER_MINOR_CIV_DEFAULT','MINOR_CIV_DEFAULT_TRAIT'),
                ('LEADER_MINOR_CIV_SCIENTIFIC','MINOR_CIV_SCIENTIFIC_TRAIT');
            INSERT INTO Civilizations(CivilizationType,Name,Adjective,StartingCivilizationLevelType)
                VALUES ('CIVILIZATION_BARBARIAN','Barbarians','Barbarian','CIVILIZATION_LEVEL_TRIBE');
            INSERT INTO CivilizationTraits VALUES ('CIVILIZATION_BARBARIAN','OVERLAY');
            INSERT INTO AgendaTraits VALUES ('AGENDA','TRAIT');
            INSERT INTO Difficulties VALUES ('DIFFICULTY_SETTLER','Settler'), ('DIFFICULTY_CHIEFTAIN','Chieftain'),
                ('DIFFICULTY_WARLORD','Warlord');
            INSERT INTO AiLists VALUES
                ('Default Barbarian HL','TRAIT_LEADER_BARBARIAN',NULL,'Homeland',NULL,NULL),
                ('Default Barbarian','TRAIT_LEADER_BARBARIAN',NULL,'Tactics',NULL,NULL),
                ('Minor Civ Homeland','MINOR_CIV_DEFAULT_TRAIT',NULL,'Homeland',NULL,NULL),
                ('Range','TRAIT_LEADER_BARBARIAN',NULL,'Homeland','DIFFICULTY_WARLORD',NULL),
                ('Civ','OVERLAY',NULL,'Homeland','DIFFICULTY_CHIEFTAIN','DIFFICULTY_CHIEFTAIN'),
                ('Test Agenda',NULL,'TRAIT','Homeland',NULL,NULL);
            INSERT INTO AiFavoredItems(rowid,ListType,Item,Value) VALUES
                (41,'Default Barbarian HL','Plunder Trader',0), (42,'Default Barbarian HL','Move to Safety',0),
                (43,'Default Barbarian HL','Explore Land',0), (44,'Default Barbarian HL','End Turn',0),
                (49,'Default Barbarian','Move to Safety',-9), (55,'Minor Civ Homeland','Move to Safety',0),
                (56,'Minor Civ Homeland','Promotion',0), (58,'Minor Civ Homeland','End Turn',0),
                (60,'Range','Promotion',4), (70,'Civ','Explore Land',7), (80,'Test Agenda','End Turn',5);
            INSERT INTO AiLists VALUES ('Minor alliances','MINOR_CIV_DEFAULT_TRAIT',NULL,'Alliances',NULL,NULL),
                                       ('Civ alliances','OVERLAY',NULL,'Alliances',NULL,NULL);
            INSERT INTO AiFavoredItems(ListType,Item,Favored) VALUES
                ('Minor alliances','ALLIANCE_MILITARY',1),('Civ alliances','ALLIANCE_MILITARY',0);
        )", nullptr, nullptr, nullptr) == 0, "seed move catalog");

        Simulation::Test::DefinitionContext fixture;
        auto& context = fixture.context;
        context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
        context.m_pkDefinitions = std::make_unique<Definition::Repository>();
        context.m_pkDefinitions->Initialize(context.GetGameplayDatabase());
        Game::Instance game;
        game.global_ai = &fixture.global_ai;
        auto* previous = std::exchange(Context::Globals::ms_pkCurrentGame, &game);
        auto& ai = game.GetGlobalAi();
        check(!sqlite3_exec(raw, "ALTER TABLE AgendaTraits RENAME TO TempAgendaTraits", nullptr, nullptr, nullptr),
              "remove agenda table during initialization");
        bool failed = false;
        try {
            ai.Initialize();
        } catch (const std::runtime_error&) {
            failed = true;
        }
        const auto& partial = ai.GetHomelandMoveHandler();
        auto& savings = ai.GetSavingsHandler();
        check(!savings.m_leaderQuery && !savings.m_civilizationQuery && !savings.m_agendaQuery &&
              !savings.m_listQuery && !savings.m_countFcn, "failed startup releases the savings handler");
        check(failed && !ai.IsInitialized() && ai.indices.tactics.MOVE_EXPLORE == MoveType{-1} &&
              !partial.m_leaderQuery && !partial.m_civilizationQuery &&
              !partial.m_agendaQuery && !partial.m_listQuery, "release partially prepared move queries");
        check(!sqlite3_exec(raw, "ALTER TABLE TempAgendaTraits RENAME TO AgendaTraits", nullptr, nullptr, nullptr),
              "restore agenda table for retry");
        ai.Initialize();
        indices(game);
        const auto* civ = Definitions::GetCivilizationDefinitions().Find("CIVILIZATION_BARBARIAN");
        check(civ && Definitions::GetAllowedMoveDefinitions().GetCount() == 5, "loaded definition indexes");
        const auto barbarian = static_cast<CivilizationTypes>(civ->GetTypeHash());
        auto& homeland = ai.GetHomelandMoveHandler();
        check(homeland.m_defaultValue == -1 && !homeland.m_primaryValueFcn && !homeland.m_listRetrievalFcn &&
              homeland.m_agendaQuery && homeland.m_listQuery, "move callback overload and four queries");
        check(homeland.m_agendaQuery->Bind(1, "AGENDA", false) && homeland.m_agendaQuery->Step() &&
              GetQueryVal<int>(homeland.m_agendaQuery.get()) == 5 && homeland.m_agendaQuery->Reset(),
              "agenda trait binding");
        check(homeland.m_listQuery->Bind(1, "Civ", false) && homeland.m_listQuery->Step() &&
              GetQueryVal<int>(homeland.m_listQuery.get()) == 7, "direct list binding");
        // Share the current projection (integer Value = 7) across the savings and military callbacks.
        auto* current = homeland.m_listQuery.get();
        int weight = 4;
        savings.m_modValueFcn(current, weight, true);
        check(savings.m_leaderQuery && savings.m_civilizationQuery && savings.m_agendaQuery &&
              savings.m_listQuery && !savings.m_listRetrievalFcn && savings.m_defaultValue == 0 &&
              savings.m_countFcn() == 1 && savings.m_indexFcn(9) == 0 &&
              savings.m_primaryValueFcn(current) == 7 && weight == -3,
              "saving type callbacks bind sparse rows and subtract signed item values on retry");
        Military military;
        auto& owner = fixture.game.players[0];
        Diplomatic diplomacy;
        owner.m_pkDiplomaticAi = &diplomacy;
        auto& alliances = ai.GetAllianceHandler();
        auto& preferences = alliances.m_listRetrievalFcn(owner);
        check(&preferences == &diplomacy.EditAlliancePreferences().edit(), "retrieve owner alliance list");
        alliances.ExecuteLeaderQuery(preferences, "LEADER_MINOR_CIV_GENEVA", CivilizationTypes{-1}, HandicapTypes{0});
        check(preferences.size() == 2 && preferences[0] == DiplomaticPreference::NEUTRAL &&
              preferences[1] == DiplomaticPreference::FAVORED, "inherited leader alliance preference");
        alliances.ExecuteLeaderQuery(preferences, "LEADER_MINOR_CIV_GENEVA", barbarian, HandicapTypes{0});
        check(preferences[1] == DiplomaticPreference::DISFAVORED, "civilization replaces leader preference");
        alliances.m_modValueFcn(current, preferences[0], true);
        check(preferences[0] == DiplomaticPreference::DISFAVORED, "removing favored reverses preference");
        owner.m_pkDiplomaticAi = nullptr;
        owner.military_ai = &military;
        auto& operations = ai.GetOperationsHandler();
        auto& perWar = ai.GetPerWarOperationsHandler();
        auto& scouts = ai.GetScoutUseHandler();
        auto& units = ai.GetUnitPreferenceHandler();
        check(&operations.m_listRetrievalFcn(owner) == &military.GetAllowedOperationTypes() &&
              &scouts.m_listRetrievalFcn(owner) == &military.GetScoutUses() &&
              !units.m_listRetrievalFcn && !perWar.m_listRetrievalFcn && !perWar.m_primaryValueFcn,
              "retrieve player military limits and scout uses");
        check(operations.m_primaryValueFcn(current) == 7 && units.m_primaryValueFcn(current) == Q8{7} &&
              scouts.m_primaryValueFcn(current) == Q8{7}, "unscaled primary military values");
        int limit = INT32_MIN;
        operations.m_modValueFcn(current, limit, true);
        check(limit == INT32_MAX - 6, "operation limit subtraction wraps");
        perWar.m_modValueFcn(current, limit, false);
        check(limit == INT32_MIN, "per-war addition wraps");
        Q8 preference{1};
        units.m_modValueFcn(current, preference, true);
        check(preference.raw == 239, "subtract Q8 percentage");
        scouts.m_modValueFcn(current, preference, false);
        check(preference == Q8{1}, "add Q8 percentage");
        owner.military_ai = nullptr;
        int wrapped = INT32_MAX;
        homeland.m_modValueFcn(homeland.m_listQuery.get(), wrapped, true);
        check(wrapped == INT32_MIN + 6 && homeland.m_listQuery->Reset(), "move add wraps and ignores remove");
        check(sqlite3_exec(raw, R"(
            INSERT INTO AllowedMoves(rowid,AllowedMoveType,Value) VALUES (0,'Zero row',42);
            INSERT INTO AiFavoredItems(ListType,Item) VALUES ('Default Barbarian HL','Zero row');
        )", nullptr, nullptr, nullptr) == 0, "row zero is skipped before looking up an index");

        Handler<int>::LIST priorities;
        const auto expect = [&](std::initializer_list<int> expected) {
            check(std::equal(priorities.begin(), priorities.end(), expected.begin(), expected.end()), "move priorities");
        };
        for (int level : {0, 1, 2, 1}) {
            homeland.ExecuteLeaderQuery(priorities, "LEADER_BARBARIAN", barbarian, HandicapTypes{level});
            expect({41, level == 1 ? 49 : 42, 43, level == 2 ? 3 : -1, 40});
            if (level != 1)
                check(homeland.m_civilizationQuery->GetInt(0) == 3,
                      "rejected civilization row remains current until next execution");
        }
        homeland.ExecuteLeaderQuery(priorities, "LEADER_MINOR_CIV_GENEVA", CivilizationTypes{-1}, HandicapTypes{0});
        expect({54, -1, 57, 55, -1});
        ai.GetTacticsMoveHandler().ExecuteLeaderQuery(priorities, "LEADER_BARBARIAN", barbarian, HandicapTypes{0});
        expect({48, -1, -1, -1, -1});
        MoveList moves;
        moves.Initialize("LEADER_BARBARIAN", barbarian, MoveListType::HOMELAND_MOVE_LIST, HandicapTypes{1});
        moves.Update();
        check(moves.end() - moves.begin() == 5 && moves.begin()[0].GetType() == MoveType{4} &&
              moves.begin()[1].GetType() == MoveType{0} && moves.begin()[2].GetType() == MoveType{2} &&
              moves.begin()[3].GetType() == MoveType{1} && moves.begin()[4].GetType() == MoveType{-1},
              "sorted homeland priorities and disabled slot");
        moves.Initialize("LEADER_BARBARIAN", barbarian, MoveListType::TACTICAL_MOVE_LIST, HandicapTypes{0});
        moves.Initialize("LEADER_MINOR_CIV_GENEVA", barbarian, MoveListType{-1}, HandicapTypes{0});
        moves.Update();
        check(moves.begin()[0].GetType() == MoveType{0} && moves.begin()[1].GetType() == MoveType{-1},
              "tactics dispatch and unknown list type");
        traversal<Q8>();
        traversal<BoostSupport>();
        traversal<CitySiteEvaluation>();
        traversal<DiplomaticPreference>();
        traversal<TriggeredTreeInfo>();
        traversal<String::Basic>();
        traversal<bool>();
        ai.Uninitialize();
        check(ai.indices.tactics.MOVE_EXPLORE == MoveType{-1}, "teardown clears game-scoped indices");
        homeland.ExecuteLeaderQuery(priorities, "LEADER_BARBARIAN", barbarian, HandicapTypes{0});
        expect({48, -1, -1, -1, -1});
        Context::Globals::ms_pkCurrentGame = previous;
    }

    static void run() {
        Simulation::Test::DefinitionContext fixture;
        fixture.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
        Definition::RepositoryTest::populate(*fixture.context.m_pkDefinitions);
        GameCore::Game::Instance game;
        game.global_ai = &fixture.global_ai;
        auto* saved = Context::Globals::GetGame();
        Context::Globals::ms_pkCurrentGame = &game;
        game.GetGlobalAi().Initialize();
        globalHandlers(game.GetGlobalAi());
        game.GetGlobalAi().Uninitialize();
        Context::Globals::ms_pkCurrentGame = saved;

        Handler<CitySiteEvaluation> handler;
        const auto& site = handler.m_defaultValue;
        check(site.ThresholdValue == 0 && site.Value == 0
              && site.ResourceValues == std::vector<int>(2) && site.FeatureValues == std::vector<int>(4)
              && site.YieldValues == std::vector<int>(6) && site.ResourceClassValues == std::vector<int>(3)
              && site.TooltipString.empty(), "city site initialization from active definitions");
        lifecycle<CitySiteEvaluation>();
        lifecycle<bool>();
        lifecycle<int>();
        lifecycle<Q8>();
        lifecycle<BoostSupport>();
        lifecycle<TriggeredTreeInfo>();
        lifecycle<String::Basic>();
        lifecycle<DiplomaticPreference>();
        std::vector<int> order;
        Query query(order, 1);
        check(Handler<int>::GetRow(&query) == -22 && Handler<BoostSupport>::GetIndexRow(&query) == -17
              && Handler<TriggeredTreeInfo>::GetIndexRow(&query) == -17, "database row columns");

        BoostSupport boost;
        check(boost.BehaviorTreeName.empty() && boost.OperationNameHash == UINT32_MAX
              && !boost.TestFunctionHash && !boost.UniquenessHash && !boost.BoostTestFunction, "boost defaults");
        boost.BehaviorTreeName = "Boost tree";
        boost.TestFunctionHash = 91;
        boost.BoostTestFunction = [](const Definition::Boost&, const Player::Instance&) { return true; };
        auto copy = boost;
        auto moved = std::move(copy);
        BoostSupport assigned;
        assigned = moved;
        check(assigned.BehaviorTreeName == "Boost tree" && assigned.TestFunctionHash == 91
              && assigned.BoostTestFunction, "boost value transfer");
        TriggeredTreeInfo tree;
        check(tree.TreeName.empty() && tree.OpName.empty() && tree.Priority == 3, "tree defaults");
        tree.TreeName = "Tree";
        tree.OpName = "Operation";
        tree.Priority = 5;
        auto other = tree;
        auto target = std::move(other);
        TriggeredTreeInfo result;
        result = target;
        check(result.TreeName == "Tree" && result.OpName == "Operation" && result.Priority == 5, "tree transfer");
    }
};
} // namespace GameCore::AI::Lists

void test_knapsack_tracker() {
    using GameCore::BOUNDEDKNAPSACK_ALGORITHM::KnapsackTracker;
    using GameCore::AI::GreatWorkComboInfo;
    using GameCore::AI::DealItemEval;
    using Work = KnapsackTracker<GreatWorkComboInfo*>;
    GreatWorkComboInfo item;
    Work base;
    check(base.value.Index == -1 && base.value.Creators.empty(), "tracker initializes work score");
    Work source{{}, &item, &base};
    source.value.Creators.push_back(GameCore::GreatPersonIndividualTypes{8});
    Work copy(source);
    source.value.Creators.clear();
    Work moved(std::move(copy));
    Work assigned;
    assigned = moved;
    moved.value.Creators.clear();
    Work result;
    result = std::move(assigned);
    check(result.item == &item && result.prev == &base && result.value.Creators.size() == 1 &&
          result.value.Creators[0] == GameCore::GreatPersonIndividualTypes{8},
          "work tracker independently owns score storage and preserves links");

    using Deal = KnapsackTracker<DealItemEval*>;
    Deal root;
    DealItemEval offer(7, Q8::FromRaw(123));
    Deal first{offer, &offer, &root};
    Deal second(first);
    Deal third(std::move(second));
    first = third;
    second = std::move(first);
    check(root.value.NumItems == 0 && second.value.DealItemValue.raw == 123 &&
          second.value.DealItemIndex == 7 && second.item == &offer && second.prev == &root,
          "deal tracker copies and moves value and traceback links");
    KnapsackTracker<Simulation::SimpleScoring*> worker;
    check(worker.value.plot == -1 && worker.value.food == 0, "worker tracker default score");
}

void test_bounded_knapsack() {
    using GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack;
    struct Item {
        int id = 0;
        unsigned weight = 0;
        int profit = 0;
        Item operator+(const Item& rhs) const {
            return {rhs.id, weight + rhs.weight, profit + rhs.profit};
        }
    };
    auto better = [](const Item& candidate, const Item& incumbent) {
        return candidate.profit > incumbent.profit;
    };
    auto weight_of = [](const Item& item) { return item.weight; };

    // Capacity 0 and empty ranges leave the range untouched and return first.
    std::vector<Item> zero{{1, 2, 10}, {2, 3, 20}};
    check(bounded_knapsack(zero.begin(), zero.end(), 0, better, weight_of) == zero.begin()
          && zero[0].id == 1 && zero[1].id == 2, "knapsack capacity zero");
    std::vector<Item> empty;
    check(bounded_knapsack(empty.begin(), empty.end(), 5, better, weight_of) == empty.begin(),
          "knapsack empty range");

    // Weighted DP skips overweight items, maximizes profit, and writes selections in reverse order.
    std::vector<Item> items{{1, 6, 100}, {2, 2, 30}, {3, 3, 50}, {4, 2, 25}};
    auto end = bounded_knapsack(items.begin(), items.end(), 5, better, weight_of);
    check(end - items.begin() == 2 && items[0].id == 3 && items[1].id == 2,
          "weighted knapsack selects optimal pair in reverse order");

    // A free item can still be taken in column zero of a positive-capacity table.
    Item free[]{{1, 0, 12}, {2, 1, 5}, {3, 1, -3}};
    check(bounded_knapsack(free, free + 3, 1, better, weight_of) == free + 2 &&
          free[0].id == 2 && free[1].id == 1 && free[2].id == 3,
          "knapsack follows zero-weight links once and leaves suffix untouched");

    // Strict comparison retains the incumbent on equal-profit ties.
    std::vector<Item> tied{{10, 2, 40}, {20, 2, 40}};
    auto tied_end = bounded_knapsack(tied.begin(), tied.end(), 2, better, weight_of);
    check(tied_end - tied.begin() == 1 && tied[0].id == 10, "knapsack keeps incumbent on tie");

    // Unit-weight overload limits selection count by capacity.
    std::vector<Item> unit{{1, 99, 10}, {2, 99, 40}, {3, 99, 25}, {4, 99, 35}};
    auto unit_end = bounded_knapsack(unit.begin(), unit.end(), 2, better);
    check(unit_end - unit.begin() == 2 && unit[0].id == 4 && unit[1].id == 2,
          "unit-weight knapsack selects top two items");
}

void test_target_list_filter() {
    GameCore::AI::TargetList list;
    for (int p : {10, 25, 15, 30, 5}) {
        GameCore::AI::AiTarget t;
        t.TargetPriority = p;
        t.TargetRange = p * 2;
        list.push_back(t);
    }
    const auto high = list.Filter([](const GameCore::AI::AiTarget& t) { return t.TargetPriority >= 15; });
    check(high.size() == 3 && high[0].TargetPriority == 25 && high[1].TargetPriority == 15
          && high[2].TargetPriority == 30, "TargetList::Filter preserves matching order");
    const auto none = list.Filter([](const GameCore::AI::AiTarget&) { return false; });
    check(none.size() == 0, "TargetList::Filter empty predicate");
}

void test_worldbuilder_command_do() {
    struct TestCommand : GameCore::WorldBuilder::Command::Instance {
        bool valid;
        int& lval;
        int rval;
        int* destroyed;
        TestCommand(bool valid, int& lval, int&& rval, int* destroyed)
            : valid(valid), lval(lval), rval(rval), destroyed(destroyed) {
            ++lval;
        }
        ~TestCommand() override { ++(*destroyed); }
        unsigned int GetType() const override { return 1; }
        bool IsValid() const override { return valid; }
    };
    struct DefaultValidCommand : GameCore::WorldBuilder::Command::Instance {
        unsigned int GetType() const override { return 2; }
    };

    using Command = GameCore::WorldBuilder::Command::Instance;
    static_assert(std::is_abstract_v<Command> && std::has_virtual_destructor_v<Command>);
    int lval = 10;
    int destroyed = 0;
    GameCore::WorldBuilder::Command::Manager mgr;
    check(!mgr.Do<TestCommand>(false, lval, 7, &destroyed) && lval == 11 && destroyed == 1
          && !mgr.CanUndo(), "invalid WorldBuilder command is not added");
    check(mgr.Do<TestCommand>(true, lval, 9, &destroyed) && lval == 12 && destroyed == 1
          && mgr.CanUndo() && !mgr.CanRedo(), "valid WorldBuilder command added to undo list");
    check(mgr.Do<DefaultValidCommand>() && mgr.CanUndo(), "default Instance::IsValid returns true");
    mgr.Uninitialize();
    check(!mgr.CanUndo() && destroyed == 2, "Uninitialize releases owned commands");
    std::unique_ptr<Command> base = std::make_unique<TestCommand>(true, lval, 11, &destroyed);
    base.reset();
    check(destroyed == 3, "concrete command deleted through abstract base");
}

int main() {
    caches();
    nodes();
    GameCore::AI::Lists::HandlerTest::run();
    GameCore::AI::Lists::HandlerTest::moveQueries();
    test_handler_add_list_directly_triggered_trees();
    test_knapsack_tracker();
    test_bounded_knapsack();
    test_target_list_filter();
    test_worldbuilder_command_do();
}

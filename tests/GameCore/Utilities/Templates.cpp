#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/Lists/Handler.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "GameCore/CachedValue.hpp"
#include "GameCore/InitializeOnUse.hpp"
#include "GameCore/Pathfinder/NodeVector.hpp"

#include <bit>
#include <stdexcept>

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

int main() {
    caches();
    nodes();
    GameCore::AI::Lists::HandlerTest::run();
}

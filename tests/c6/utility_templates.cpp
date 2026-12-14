#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "GameCore/Definition/yield.hpp"
#include "c6/plot_yield/plot_yield.hpp"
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

using Q8 = c6::FixedPointT<8>;

void caches() {
    GameCore::CachedValue<Q8> cache;
    const auto& read = cache;
    check(!read.IsCached(), "initial cache");
    const auto& value = read.Set({-513});
    check(&value == &read.Get() && value.raw == -513 && read.IsCached(), "const write-through");
    auto copy = cache;
    auto moved = std::move(copy);
    check(copy.IsCached() && moved.IsCached() && moved.Get() == value && copy.Get() == value, "Q8 move");
    cache.Reset();
    check(!cache.IsCached() && value.raw == -513, "reset retains storage");
    moved = cache;
    cache.Set({42});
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

namespace GameCore::Definitions {
std::vector<int> lookups;
const Definition::ResourceCollection& GetResourceDefinitions() {
    static Definition::ResourceCollection rows;
    rows.m_Definitions.resize(2);
    lookups.push_back(1);
    return rows;
}
const Definition::FeatureCollection& GetFeatureDefinitions() {
    static Definition::FeatureCollection rows;
    rows.m_Definitions.resize(4);
    lookups.push_back(2);
    return rows;
}
const Definition::YieldCollection& GetYieldDefinitions() {
    static Definition::YieldCollection rows;
    rows.m_Definitions.resize(6);
    lookups.push_back(3);
    return rows;
}
} // namespace GameCore::Definitions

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

    static void run() {
        Handler<CitySiteEvaluation> handler;
        const auto& site = handler.m_defaultValue;
        check(Definitions::lookups == std::vector{1, 2, 3} && site.ThresholdValue == 0 && site.Value == 0
              && site.ResourceValues == std::vector<int>(2) && site.FeatureValues == std::vector<int>(4)
              && site.YieldValues == std::vector<int>(6) && site.ResourceClassValues == std::vector<int>(3)
              && site.TooltipString.empty(), "city site initialization and definition order");
        lifecycle<CitySiteEvaluation>();
        lifecycle<bool>();
        lifecycle<int>();
        lifecycle<Q8>();
        lifecycle<BoostSupport>();
        lifecycle<TriggeredTreeInfo>();
        lifecycle<std::string>();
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

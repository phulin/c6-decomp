#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.parts/NodeDefinition.inl"

#include <cassert>
#include <utility>

using namespace GameCore::AI::BehaviorTree;

int main() {
    using E = BEHAVIOR_TREE_PRIORITY;
    using Priority = BehaviorTreePriority<GameCore::TechTypes>;
    Priority empty;
    assert(static_cast<int>(empty.Item) == -1 && empty.NumTurns == -1);
    assert(empty.Priority == E::BTP_NO_PRIORITY);
    Priority high(static_cast<GameCore::TechTypes>(2), 7, E::BTP_HIGH_PRIORITY);
    Priority low(static_cast<GameCore::TechTypes>(9), 1, E::BTP_LOW_PRIORITY);
    assert(high < low && !(low < high));
    low.Priority = high.Priority;
    assert(low < high && !(high < low));
    low.NumTurns = high.NumTurns;
    assert(!(low < high) && !(high < low));

    BlackboardData<int> slot;
    assert(slot.NextUnused() == -1 && slot.Data() == 0);
    slot.Data() = 72;
    slot.Uninitialize(9);
    const auto copy = slot;
    slot.Reset();
    assert(slot.NextUnused() == -1 && slot.Data() == 72);
    assert(copy.NextUnused() == 9 && copy.Data() == 72);

    BlackboardVector<int> list;
    list.reserve(1);
    assert(list.size() == 0);
    assert(list.emplace(21) == 0);
    assert(list.emplace(list[0]) == 1);
    list.emplace() = 33;
    assert(list.size() == 3 && std::as_const(list)[1] == 21 && list.at(2) == 33);
    list.free(3);
    list.free(UINT32_MAX);
    list.free(0);
    list.free(2);
    list.free(0);
    assert(list[0] == 21 && list[2] == 33);
    BlackboardVector<int> assigned;
    assigned = list;
    assert(list.emplace() == 33);
    assert(list.emplace(42) == 0);
    assert(list.emplace(5) == 3);
    assert(assigned.emplace(8) == 2 && assigned[0] == 21 && list[2] == 33);
    assigned.clear();
    assert(assigned.size() == 0 && assigned.emplace(1) == 0);

    auto handle = SharedData<int>::Zero();
    assert(handle.DataType() == -1 && handle.Index() == UINT32_MAX);
    assert(!handle.Get() && !std::as_const(handle).Get());
    handle.Release();

    NodeDefinition node{};
    node.Data.GetData = {};
    assert(static_cast<void*>(&node.Get<int>(0)) == &node.Data.GetData.Get[0]);
    assert(static_cast<void*>(&node.Get<bool>(8)) == &node.Data.GetData.Get[8]);

    Blackboard board;
    handle.Reinit(board);
    assert(!handle.Get());
    auto* ints = board.GetList<int>(DataTypes::INT_DATA);
    assert(ints == std::as_const(board).GetList<int>(DataTypes::INT_DATA));
    String::Basic name("turns"), other("max"), unnamed;
    const int initial = 15, updated = 8;
    const bool flag = true;
    assert((board.Get<int, DataTypes::INT_DATA>(name, &initial) == 0));
    assert((board.Get<int, DataTypes::INT_DATA>(name, nullptr) == 0));
    assert((*ints)[0] == initial);
    assert((board.Get<int, DataTypes::INT_DATA>(name, &updated) == 0));
    assert((*ints)[0] == updated);
    assert((board.Get<int, DataTypes::INT_DATA>(other, nullptr) == 1));
    assert((*ints)[1] == 0);
    assert((board.Get<bool, DataTypes::BOOL_DATA>(name, &flag) == 0));
    assert(board.GetList<bool>(DataTypes::BOOL_DATA)->at(0));
    assert((board.Get<int, DataTypes::INT_DATA>(unnamed, nullptr) == 2));
    assert((board.Get<int, DataTypes::INT_DATA>(unnamed, nullptr) == 3));
    board.Clear();
    assert(ints->size() == 0);
    assert((board.Get<int, DataTypes::INT_DATA>(other, &initial) == 0));
}

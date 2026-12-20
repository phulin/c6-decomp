#include "GameCore/AI/ValueManager.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "Serialization/AIRecordStream.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"

#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace {
using namespace GameCore;
using namespace GameCore::AI::BehaviorTree;
using enum DataTypes;
using enum BEHAVIOR_TREE_PRIORITY;

void check(bool value) {
    if (!value) throw std::runtime_error("behavior tree storage check failed");
}

static_assert(sizeof(BlackboardData<int>) == 8);
static_assert(sizeof(BlackboardData<Simulation::PlotCoord>) == 12);
static_assert(sizeof(BlackboardData<PriorityList<unsigned>>) == 32);
static_assert(sizeof(BlackboardVector<bool>) == 32);
static_assert(sizeof(SharedData<int>) == 16);
static_assert(sizeof(Blackboard::JobHolder) == 16);
static_assert(sizeof(DataEntry) == 52);
static_assert(sizeof(Blackboard) == 0x218);
static_assert(!std::is_trivially_destructible_v<Blackboard::JobHolder>);

template<class T>
bool same(const T& a, const T& b) { return a == b; }

template<class T>
bool same(const PriorityList<T>& a, const PriorityList<T>& b) {
    if (a.size() != b.size()) return false;
    for (unsigned i = 0; i < a.size(); ++i) {
        if (a[i].Item != b[i].Item || a[i].NumTurns != b[i].NumTurns ||
            a[i].Priority != b[i].Priority) return false;
    }
    return true;
}

template<class T, DataTypes Type>
void handles(Blackboard& board, const StoredValue<T>& expected) {
    auto* list = board.GetList<T>(Type);
    auto handle = SharedData<T>::Zero();
    check(handle.DataType() == -1 && handle.Index() == UINT32_MAX && !handle.Get());
    handle.Release();
    handle.Initialize(list, static_cast<int>(Type), 0);
    check(handle.Get() && same(*handle.Get(), expected));
    check(std::as_const(handle).Get() == handle.Get());
    std::stringstream bytes;
    handle.Write(bytes);
    check(bytes.str().size() == 8);
    SharedData<T> copy;
    copy.Read(bytes);
    check(!copy.Get() && copy.Index() == 0 && copy.DataType() == static_cast<int>(Type));
    copy.Reinit(board);
    check(copy.Get() == handle.Get());
    copy.Release();
    copy.Release();
    check(copy.Get() && same(*copy.Get(), expected));
    check(list->emplace(expected) == 0);
    copy.Initialize(list, static_cast<int>(Type), 1);
    check(!copy.Get());
    std::stringstream invalid;
    copy.Write(invalid);
    handle.Read(invalid);
    check(handle.Index() == UINT32_MAX && !handle.Get());
    handle.Initialize(list, -1, 0);
    handle.Reinit(board);
    check(!handle.Get());
}

template<DataTypes Type, class T>
void slots(const T& value) {
    const unsigned hashes[] = {0xf0000011, 0xdeadbeef};
    using Slot = BlackboardData<T>;
    using List = BlackboardVector<T>;
    Slot slot;
    check(slot.NextUnused() == -1 && same(slot.Data(), Slot::defaultValue()));
    slot.Data() = value;
    slot.Uninitialize(5);
    const Slot copied(slot);
    slot.Reset();
    check(slot.NextUnused() == -1 && copied.NextUnused() == 5 && same(copied.Data(), value));
    std::stringstream payload;
    Slot::Serialize(payload, copied, hashes);
    Slot restored;
    Slot::Deserialize(payload, restored, hashes);
    check(restored.NextUnused() == 5 && same(restored.Data(), value));

    List list;
    list.reserve(5);
    check(list.emplace(value) == 0 && list.emplace(value) == 1);
    check(&list.at(1) == &list[1] && same(std::as_const(list)[0], value));
    list.free(1);
    list.free(0);
    list.free(1);
    list.free(2);
    list.free(UINT32_MAX);
    check(list.size() == 2);
    List assigned;
    check(&(assigned = list) == &assigned);
    check(same(assigned.emplace(), value) && assigned.emplace(value) == 1);
    std::stringstream bytes;
    List::Serialize(bytes, list, hashes);
    list.clear();
    check(list.size() == 0 && list.emplace(value) == 0);
    List::Deserialize(bytes, list, hashes);
    check(list.emplace(value) == 0 && list.emplace(value) == 1 && list.emplace(value) == 2);
    check(same(list.emplace(), Slot::defaultValue()));

    Blackboard board;
    board.Initialize();
    check(board.Get<T, Type>(0u) == 0);
    auto* storage = board.GetList<T>(Type);
    check(std::as_const(board).GetList<T>(Type) == storage);
    check(same(storage->at(0), Slot::defaultValue()));
    check(board.Get<T, Type>(0u, &value) == 0 && same(storage->at(0), value));
    check(board.Get<T, Type>(0u) == 0 && same(storage->at(0), value));
    handles<T, Type>(board, value);
    handles<const T, Type>(board, value);
    check(board.Get<T, Type>(std::nullopt, &value) == 1);
    check(board.Get<T, Type>(std::nullopt) == 2);
    board.Clear();
    check(storage->size() == 0 && board.Get<T, Type>(0u, &value) == 0);
}

template<DataTypes Type, class T>
void priorities() {
    using Item = BehaviorTreePriority<T>;
    static_assert(sizeof(Item) == 12);
    Item unset;
    check(unset.Item == static_cast<T>(-1) && unset.NumTurns == -1 && unset.Priority == BTP_NO_PRIORITY);
    Item first(static_cast<T>(1), 4, BTP_HIGH_PRIORITY);
    Item second(static_cast<T>(0), 5, BTP_HIGH_PRIORITY);
    check(first < second && !(second < first) && first < unset && !(unset < first));
    second.NumTurns = 4;
    check(!(first < second) && !(second < first));
    const unsigned hashes[] = {0xf0000011, 0xdeadbeef};
    std::stringstream bytes;
    board_stream::Write(bytes, first, hashes);
    check(bytes.str().size() == 12);
    unsigned key;
    board_stream::Read(bytes, key);
    check(key == (std::is_same_v<T, unsigned> ? 1u : hashes[1]));
    bytes.seekg(0);
    board_stream::Read(bytes, unset, hashes);
    check(unset.Item == first.Item && unset.NumTurns == 4 && unset.Priority == BTP_HIGH_PRIORITY);
    slots<Type>(PriorityList<T>{first, second});
}

void tags() {
    AI::ValueManager rules{};
    DataEntry entry;
    check(entry.LabelHash == UINT32_MAX && entry.Indices.back() == -1);
    DataEntry named(77);
    named.Indices[3] = 91;
    std::stringstream bytes;
    Serialization::OStream out{bytes, rules, {}};
    Serialization::IStream in{bytes, rules, {}};
    check(&(out << named) == &out);
    check(bytes.str().size() == 60);
    check(&(in >> entry) == &in);
    check(entry.LabelHash == 77 && entry.Indices == named.Indices);
    for (int count : {-1, 2, 14}) {
        std::stringstream input;
        board_stream::Write(input, 1u);
        board_stream::Write(input, 90u);
        board_stream::Write(input, count);
        for (int i = 0; i < count; ++i) board_stream::Write(input, i);
        input.put('x');
        Serialization::IStream saved{input, rules, {}};
        saved >> entry;
        check(input.get() == 'x' && entry.LabelHash == 90 && entry.Indices[3] == (count > 3 ? 3 : 91));
    }
    StringTable table;
    unsigned index = 123;
    table.SetIndex(99, INT_DATA, 5);
    check(!table.GetIndex(99, INT_DATA, index) && index == 123);
    table.SetIndex(99, INT_DATA, 7);
    table.SetIndex(99, INT_DATA, 9);
    check(table.GetIndex(99, INT_DATA, index) && index == 7);
    check(!table.GetIndex(99, BOOL_DATA, index) && index == 7);
    table.SetIndex(99, BOOL_DATA, 0);
    StringTable copy;
    copy = table;
    table.Clear();
    check(!table.GetIndex(99, INT_DATA, index));
    std::stringstream stream;
    Serialization::OStream tableOut{stream, rules, {}};
    Serialization::IStream tableIn{stream, rules, {}};
    check(&(tableOut << copy) == &tableOut);
    check(stream.str().size() == 68);
    check(&(tableIn >> table) == &tableIn);
    check(table.GetIndex(99, BOOL_DATA, index) && index == 0);
}

void boardState() {
    Blackboard::JobHolder job;
    check(!job.Jobs);
    Blackboard board;
    check(board.toString().empty() && board.toString().capacity() >= 64);
    // The board only borrows job identities and never dereferences them.
    std::max_align_t tokens[2]{};
    auto* a = reinterpret_cast<Platform::Job*>(&tokens[0]);
    auto* b = reinterpret_cast<Platform::Job*>(&tokens[1]);
    check(board.AddJobs(a, 2) == 1 && board.AddJobs(a, 2) == 2 && board.AddJobs(b, 3) == 3);
    board.CleanJobs(3);
    check(!board.GetJobs(1) && !board.GetJobs(2) && board.GetJobs(3) == b);
    board.Clear();
    check(!board.GetJobs(3) && board.AddJobs(a, 4) == 4);

    int value = -5;
    board.Get<int, INT_DATA>(123, &value);
    auto* ints = board.GetList<int>(INT_DATA);
    SharedData<unsigned> u;
    u.Initialize(ints, 3, 0);
    check(*u.Get() == unsigned(-5));
    SharedData<const unsigned> cu;
    cu.Initialize(ints, 3, 0);
    cu.Reinit(board);
    check(cu.Get() == u.Get());
    std::stringstream handleBytes;
    cu.Write(handleBytes);
    u.Read(handleBytes);
    u.Reinit(board);
    check(std::as_const(u).Get() == std::as_const(cu).Get());
    u.Release();
    cu.Release();
    check(ints->emplace(-5) == 0);
    SharedData<void*> erased;
    erased.Initialize(nullptr, 3, 12);
    check(erased.DataType() == 3 && erased.Index() == 12);
    std::stringstream bytes;
    auto context = std::make_unique<Simulation::Test::DefinitionContext>();
    context->context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    AI::ValueManager rules{};
    Serialization::OStream out{bytes, rules, {}};
    Serialization::IStream in{bytes, rules, {}};
    check(&(out << board) == &out);
    check(bytes.str().size() == 4 + 68 + 12 * 12 + 12 + 4);
    bytes.seekg(4 + 68 + 3 * 12);
    for (int expected : {1, 1, 1, -5, -1, -2}) {
        int field;
        board_stream::Read(bytes, field);
        check(field == expected);
    }
    bytes.seekg(0);
    Blackboard loaded;
    check(&(in >> loaded) == &in);
    for (auto bad : {bytes.str().substr(0, 19), bytes.str().substr(0, bytes.str().size() - 1),
                     std::string(4, '\0') + bytes.str().substr(4)}) {
        std::istringstream raw(bad);
        Serialization::IStream malformed{raw, rules, {}};
        Blackboard rejected;
        bool failed = false;
        try { malformed >> rejected; }
        catch (const std::runtime_error&) { failed = true; }
        check(failed);
    }
    Context::Globals::ms_pkCurrentContext = nullptr;
    check(loaded.AddJobs(b, 5) == 5 && !loaded.GetJobs(4));
    check(loaded.Get<int, INT_DATA>(123) == 0 && loaded.GetList<int>(INT_DATA)->at(0) == -5);
    Blackboard assigned;
    assigned = board;
    check(assigned.GetList<int>(INT_DATA) == ints && assigned.GetJobs(4) == a);
    assigned.Clear();
    check(ints->size() == 1);
}

} // namespace

void NodeDefinitionSlots();

int main() {
    NodeDefinitionSlots();
    tags();
    boardState();
    slots<INT_DATA>(-101);
    slots<BOOL_DATA>(true);
    slots<STRING_DATA>(String::Basic("storage"));
    slots<MAP_POINT_DATA>(Simulation::PlotCoord{17, -4});
    slots<FIXED_POINT_DATA>(FixedPointT<8>::FromRaw(-257));
    priorities<UNIT_LIST, UnitTypes>();
    priorities<BUILDING_LIST, BuildingTypes>();
    priorities<TECH_LIST, TechTypes>();
    priorities<IMPROVEMENT_LIST, ImprovementTypes>();
    priorities<DISTRICT_LIST, DistrictTypes>();
    priorities<CIVICS_LIST, CivicTypes>();
    priorities<ID_LIST, unsigned>();
}

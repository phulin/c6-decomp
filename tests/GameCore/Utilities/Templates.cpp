#include "Civ6/Src/GameCore/Shared/MathAlgorithm_BoundedKnapsack.parts/BoundedKnapsack.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorEraseRange.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.parts/Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include <EASTL/list.h>
#include <EASTL/map.h>
#include <EASTL/utility.h>
#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

namespace {
// Player::Resources sorts these pairs by copying both fields together.
using PowerResource = eastl::pair<GameCore::ResourceTypes, int>;
static_assert(std::is_trivially_copy_assignable<PowerResource>::value);
static_assert(!std::is_copy_assignable<eastl::pair<std::unique_ptr<int>, int>>::value);

struct GrowthValue {
    int value;
    unsigned moves = 0;

    explicit GrowthValue(int n) : value(n) {}
    GrowthValue(const GrowthValue&) = default;
    GrowthValue& operator=(const GrowthValue&) = default;
    GrowthValue(GrowthValue&& other) : value(other.value), moves(other.moves + 1) {}
};

struct GrowthAllocator {
    using Block = Types::LinearAlloc::LinearBlock<GrowthValue>;

    // Expose a second slot in place, then force relocation on the third append.
    Block AllocLinearBlock(const Block& old, unsigned requested, bool) {
        Block block;
        block.nElements = requested;
        if (requested == 2)
            block.pBlock = old.pBlock;
        else
            block.pBlock = std::allocator<GrowthValue>().allocate(requested == 1 ? 2 : requested);
        return block;
    }

    void FreeLinearBlock(const Block& block) {
        if (block.pBlock)
            std::allocator<GrowthValue>().deallocate(block.pBlock, block.nElements == 1 ? 2 : block.nElements);
    }
};

void linearBlockGrowth() {
    Types::Vector<GrowthValue, GrowthAllocator> values;
    const GrowthValue first(10), second(20), third(30);
    values.push_back(first);
    const auto* initial = values.begin();
    values.push_back(second);
    assert(values.begin() == initial && values.size() == 2);
    assert(values[0].value == 10 && values[1].value == 20);
    assert(values[0].moves == 0 && values[1].moves == 0);
    values.push_back(third);
    assert(values.size() == 3);
    assert(values[0].value == 10 && values[0].moves == 1);
    assert(values[1].value == 20 && values[1].moves == 1);
    assert(values[2].value == 30 && values[2].moves == 0);

    auto* const start = values.begin();
    assert(values.erase(start + 2, start) == values.end() && values.size() == 3);
    assert(values.erase(start, start) == start && values.size() == 3);
    assert(values.erase(start, start + 1) == start + 1);
    assert(values.size() == 2 && values[0].value == 20 && values[1].value == 30);
    assert(values.erase(start, start + 2) == start + 2 && values.size() == 0);
}

struct Catalog {
    unsigned count;
    unsigned GetCount() const { return count; }
};
Catalog catalog{3};
const Catalog& definitions() { return catalog; }

template<class T>
using List = GameCore::IndexList<T, Catalog, definitions, void>;

void listSort() {
    struct Item { int priority; };
    auto lower = [](const Item& a, const Item& b) { return a.priority < b.priority; };
    eastl::list<Item> items;
    items.sort(lower);
    assert(items.empty());

    items.push_back(Item{2});
    const Item* first = &items.front();
    items.sort(lower);
    assert(&items.front() == first && items.size() == 1);

    items.push_back(Item{1});
    const Item* second = &items.back();
    items.push_back(Item{2});
    const Item* third = &items.back();
    items.push_back(Item{1});
    const Item* fourth = &items.back();
    items.push_back(Item{0});
    const Item* fifth = &items.back();
    items.sort(lower);

    auto it = items.begin();
    for (const Item* expected : {fifth, second, fourth, first, third}) {
        assert(it != items.end() && &*it == expected);
        ++it;
    }
    assert(it == items.end() && items.size() == 5);
    items.clear();
    assert(items.empty());
}

void lists() {
    List<int> values(3);
    const auto& ref = values;
    assert(values.end() - values.begin() == 3 && ref[0] == 3);
    values[-1] = 17;
    assert(ref[3] == 17 && !ref.IsValidIndex(-1) && ref.IsValidIndex(2));
    List<int> copyValues(values);
    copyValues[0] = 42;
    List<int> moved(std::move(copyValues));
    assert(moved[0] == 42 && moved[-1] == 17 && ref[0] == 3);
    List<int> assigned;
    assigned = std::move(moved);
    assert(assigned[0] == 42 && assigned[-1] == 17);
    values.Reset();
    assert(ref[2] == 0 && ref[-1] == 0);
    enum class Choice { empty, selected };
    List<Choice> choices;
    choices.Initialize(Choice::selected);
    choices.edit()[0] = Choice::empty;
    choices.Reset();
    assert(choices[0] == Choice::selected);
    using Objects = List<std::unique_ptr<int>>;
    static_assert(!std::is_copy_constructible<Objects>::value);
    static_assert(!std::is_copy_assignable<Objects>::value);
    Objects objects;
    objects.Reset();
    objects[0] = std::make_unique<int>(19);
    objects.Reset();
    assert(*objects[0] == 19 && !objects[1]);
    GameCore::ParentPtr<Catalog> ptr;
    assert(ptr.IsNULL());
    ptr = &catalog;
    const auto copy = ptr;
    assert(ptr == copy && !(ptr != copy) && copy.get() == ptr.edit());
    assert(&*ptr == &*copy && ptr->count == copy->count);
}
}

namespace {
using namespace GameCore::Utilities;

struct Roll {
    unsigned calls = 0;
    unsigned short bound = 0;
    unsigned short answer = 0;
    unsigned short draw(unsigned short n, const char* name) {
        assert(name && *name == 'R');
        ++calls;
        bound = n;
        return answer;
    }
};

void weights() {
    Roll roll;
    GameCore::Random::RandomNumberDelegate rnd(&roll, &Roll::draw);
    WeightedVector<int, 1> w;
    assert(w.ChooseByWeight(&rnd, "Roll") == 0 && roll.bound == 0);
    assert(w.push_back(3, 2) == 0);
    w.push_back(1, 3);
    w.push_back(2, 3);
    roll.answer = 2;
    assert(w.ChooseByWeight(&rnd, "Roll") == 1 && roll.bound == 8);
    w.StableSortItems();
    assert(w.GetElement(0) == 1 && w.GetElement(1) == 2);
    w.SetWeight(0, 65536);
    assert(w.ChooseByWeight(&rnd, "Roll") == 1 && roll.bound == 5);
    assert(w.ChooseAtRandom(&rnd, "Roll") == 3 && roll.bound == 3);
    roll.answer = 1;
    assert(w.RemoveAtRandom(&rnd, "Roll") == 2 && roll.calls == 5);
    assert(w.size() == 2 && w.GetElement(1) == 3);
    w.clear();
    w.reserve(8);
    assert(w.size() == 0);
}

struct Name { const char* text; };

AutoVariableString& operator<<(AutoVariableString& result, const Name& name) {
    result += name.text;
    return result;
}

void queues() {
    Queue<Name, 4> names;
    names.PushBack(Name{"one"});
    names.PushBack(Name{"two"});
    assert(names.toString() == "{(one), (two)}");
    const int source[] = {1, 2, 3};
    Queue<int, 4> q(nullptr, 3), range(source, 3);
    assert(q.IsEmpty() && !q.Front());
    q.PushBack(5);
    q.PushFront(range);
    q.PushBack(range);
    assert(q.GetSize() == 7 && !q.GetAt(7) && q.Contains(3));
    q.RemoveByValue(2);
    assert(q.Contains(2) && q.GetSize() == 6);
    q.Remove(range);
    assert(q.GetSize() == 1 && *q.Front() == 5);
    q.PushFront(8);
    q.InsertAt(1, 7);
    assert(q.Swap(0, 2) && !q.Swap(1, 1));
    assert(q.Move(2, 0) && q.Move(0, 1) && !q.Move(3, 2));
    assert(*q.GetAt(0) == 5 && *q.GetAt(1) == 8);
    q.RemoveAt(100);
    assert(q.GetSize() == 2);
    q.Remove(q.Front());
    assert(*q.Front() == 8);
    q.PopBack();
    q.PopFront();
    q = range;
    assert(!(q != range));
    q.PopFront();
    assert(q != range && *q.Front() == 2);
    q.Clear();
    assert(q.IsEmpty());
}
}

namespace {
struct Lifetime {
    static inline unsigned live;
    Lifetime() { ++live; }
    ~Lifetime() { --live; }
};

// Keep the implicit default constructor so value initialization clears
// the payload when a previously occupied slot is reused.
struct Object : Lifetime {
    int value;
};

struct ScoreCell {
    static inline unsigned defaults;
    static inline unsigned copies;
    int value;

    ScoreCell() : value(17) { ++defaults; }
    ScoreCell(const ScoreCell& other) : value(other.value) { ++copies; }
    ScoreCell& operator=(const ScoreCell&) = default;
};

void vectorRows() {
    // A single temporary initializes the row, even with trivial assignment.
    static_assert(std::is_trivially_copy_assignable<ScoreCell>::value);
    eastl::vector<ScoreCell> row(3);
    assert(ScoreCell::defaults == 1 && ScoreCell::copies == 3);
    assert(row.size() == 3 && row[0].value == 17 && row[2].value == 17);
    row[0].value = 1;
    row[1].value = 2;
    row[2].value = 3;
    row.reserve(8);
    ScoreCell fill;
    // Exercise both sides of the split between the inserted count and the tail size.
    row.insert(row.begin() + 1, 1u, fill);
    assert(row.size() == 4 && row[1].value == 17 && row[2].value == 2 && row[3].value == 3);
    row.insert(row.end() - 1, 2u, fill);
    assert(row.size() == 6 && row[3].value == 17 && row[4].value == 17 && row[5].value == 3);
    row.erase(row.begin() + 1, row.begin() + 3);
    assert(row.size() == 4 && row[0].value == 1 && row[1].value == 17 && row[3].value == 3);
    row.resize(1);
    assert(row.size() == 1 && row[0].value == 1);

    eastl::vector<std::unique_ptr<int>> owned(2);
    assert(!owned[0] && !owned[1]);
    owned[1] = std::make_unique<int>(11);
    auto* original = owned[1].get();
    owned.reserve(9);
    assert(owned.size() == 2 && owned.capacity() >= 9);
    assert(!owned[0] && owned[1].get() == original);
    auto* buffer = owned.data();
    owned.reserve(1);
    assert(owned.data() == buffer && owned.size() == 2);
    owned.erase(owned.begin(), owned.begin() + 1);
    assert(owned.size() == 1 && *owned[0] == 11);

    using GameCore::BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack;
    int scores[] = {3, 8, 5, 1};
    const auto better = [](int trial, int incumbent) { return trial > incumbent; };
    assert(bounded_knapsack(scores, scores + 4, 0, better) == scores);
    const auto end = bounded_knapsack(scores, scores + 4, 2, better);
    assert(end == scores + 2 && scores[0] == 5 && scores[1] == 8);
}

void mapAssignment() {
    // The map members of a moved diplomacy blackboard retain their contents.
    eastl::map<long, unsigned> source;
    source[7] = 31;
    eastl::map<long, unsigned> destination;
    destination[3] = 47;
    destination = std::move(source);
    assert(destination.size() == 1 && destination.begin()->first == 7);
    assert(destination.begin()->second == 31);
    destination.begin()->second = 17;
    assert(source.size() == 1 && source.begin()->second == 31);
}

void vectorGrowth() {
    eastl::vector<eastl::vector<int>> rows;
    rows.reserve(1);
    rows.push_back(eastl::vector<int>{17, 29});
    // XP2 relocates the prefix first. The original row moves into the
    // new buffer, then the aliased argument refers to the emptied vector.
    rows.push_back(rows.front());
    assert(rows.size() == 2 && rows[0][1] == 29 && rows[1].empty());
    rows[1] = rows[0];
    rows[0][1] = 31;
    assert(rows[1][1] == 29);
    rows.set_capacity(rows.size());
    rows.push_back(eastl::vector<int>{53});
    assert(rows.size() == 3 && rows[0][1] == 31 && rows[2][0] == 53);
    rows.set_capacity(rows.size());
    rows.push_back().push_back(71);
    assert(rows.size() == 4 && rows[3][0] == 71 && rows[2][0] == 53);
}

void recycled() {
    RecycledIDContainer<Object, 8, 16> slots;
    static_assert(sizeof(slots) == 72);
    assert(!slots.Capacity() && slots.BeginFreeEntryIndex() == ~0u);
    slots.Reserve(9);
    assert(slots.Capacity() == 16);
    auto* last = slots.AddAt(15);
    assert(last == slots.AddAt(0x1000f) && Object::live == 1 && last->value == 0);
    last->value = 15;
    Object* first;
    auto id = slots.Add(&first);
    assert(id == 0x10000 && slots.Find(0) == first && !slots.Find(~0u));
    assert(slots.GetAtIndex(-1) == nullptr && slots.FreeSize() == 14);
    slots.AddAt(5)->value = 5;
    assert(slots.NextFreeEntryIndex(4) == 6 && slots.GetLastIndex() == 15);
    const auto& view = slots;
    int index;
    assert(view.BeginIndex(&index) == first && index == 1);
    assert(view.NextIndex(&index)->value == 5 && index == 6);
    auto it = slots.begin();
    auto before = it++;
    assert(&*before == first && it->value == 5);
    assert(slots.Remove(it)->value == 15);
    assert(slots.Add(nullptr) == 0x20005);
    slots.Remove(id);
    assert(!slots.Find(id) && slots.BeginFreeEntryIndex() == 0);
    assert(view.begin()->value == 0 && slots.Size() == 2);
    slots.Clear();
    assert(!Object::live && slots.Capacity() == 16 && slots.Add(nullptr) == id);
    slots.Destroy();
    assert(!slots.Size() && !slots.Capacity() && !Object::live);

    // Fill the final free slot, then unlink the tail, head and only entry.
    for (unsigned i = 0; i < 8; ++i) slots.AddAt(i)->value = i;
    assert(slots.BeginFreeEntryIndex() == ~0u && slots.Size() == 8);
    assert(slots.Remove(7) == nullptr);
    assert(slots.AddAt(7)->value == 0);
    for (unsigned i = 0; i < 7; ++i) assert(slots.Remove(i) != nullptr);
    assert(slots.Remove(7) == nullptr && slots.begin() == slots.end());
    assert(!Object::live && slots.FreeSize() == 8);
}
}

int main() {
    linearBlockGrowth();
    listSort();
    lists();
    queues();
    weights();
    vectorRows();
    mapAssignment();
    vectorGrowth();
    recycled();
}

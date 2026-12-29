#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"

#include <cassert>
#include <utility>
#include <vector>

namespace {

using namespace GameCore::Definition;

struct Row {
    int id;
    uint32_t hash;
    uint32_t index;
    std::vector<uint32_t>& destroyed;

    ~Row() { destroyed.push_back(index); }
    int GetDatabaseRowId() const { return id; }
    uint32_t GetTypeHash() const { return hash; }
    uint32_t GetCollectionIndex() const { return index; }
};

template<class Collection>
void checkRange(Collection& rows, Row* first, Row* last) {
    const auto& view = rows;
    assert(rows.begin() != rows.end() && *rows.begin() == first);
    assert(view.begin() == view.cbegin() && view.end() == view.cend());
    assert(view.end() - view.begin() == view.GetCount());
    assert(view.end()[-1] == last);
    assert(view.At(0) == first && !view.At(view.GetCount()) && !view.At(UINT32_MAX));
}

void checkPlain() {
    std::vector<uint32_t> destroyed;
    {
        DefinitionCollection<Row> rows;
        rows.reserve(3);
        auto* first = new Row{-7, 1, 5, destroyed};
        auto* next = new Row{-7, 2, 6, destroyed};
        rows.push_back(first);
        rows.push_back(next);
        assert(rows.AtRow(-7) == first && !rows.AtRow(3));
        rows.push_back(nullptr);
        assert(rows.size() == 3 && !rows.At(2));
        checkRange(rows, first, nullptr);
        rows.clear();
        assert(rows.GetCount() == 0 && !rows.AtRow(-7));
        assert((destroyed == std::vector<uint32_t>{5, 6}));
        rows.push_back(new Row{1, 3, 7, destroyed});
    }
    assert((destroyed == std::vector<uint32_t>{5, 6, 7}));
}

void checkIndexed() {
    constexpr uint32_t settler = 0xd0649d28u;
    std::vector<uint32_t> destroyed;
    DefinitionCollectionWithTypeIndex<Row> rows;
    rows.reserve(4);
    rows.push_back(nullptr);
    assert(rows.size() == 0 && !rows.Find(0u));

    auto* first = new Row{45, settler, 15, destroyed};
    auto* low = new Row{47, 19, 11, destroyed};
    auto* latest = new Row{46, settler, 18, destroyed};
    auto* collision = new Row{48, 1, 20, destroyed};
    rows.push_back(first);
    rows.push_back(low);
    rows.push_back(latest);
    rows.push_back(collision);
    checkRange(rows, first, collision);
    assert(rows.AtRow(46) == latest && !rows.AtRow(-1));
    assert(rows.Find(1u) == low && rows.Find(19u) == low);
    assert(rows.Find(settler) == latest && rows.FindIndex(settler) == 18);
    assert(!rows.Find(20u) && rows.FindIndex(UINT32_MAX) == -1);
    assert(rows.Find("UNIT_SETTLER") == latest && rows.FindIndex("UNIT_SETTLER\0x") == 18);
    assert(!rows.Find("unit_settler") && rows.FindIndex("") == -1);

    DefinitionCollectionWithTypeIndex<Row> moved;
    moved.push_back(new Row{42, 16, 8, destroyed});
    moved = std::move(rows);
    assert(moved.Find(settler) == latest && moved.At(0) == first);
    moved.clear();
    assert(!moved.Find(settler) && moved.size() == 0);
    assert((destroyed == std::vector<uint32_t>{8, 15, 11, 18, 20}));
}

void checkReferences() {
    std::vector<uint32_t> destroyed;
    Row a{1, 42, 5, destroyed};
    Row b{1, 42, 5, destroyed};
    {
        DefinitionReferenceCollection<Row> refs;
        refs.push_back(&a);
        refs.push_back(nullptr);
        refs.push_back(&a);
        assert(refs.Contains(&a) && refs.Contains(nullptr) && !refs.Contains(&b));
        DefinitionReferenceCollection<Row> moved;
        moved.push_back(&b);
        moved = std::move(refs);
        assert(moved.GetCount() == 3 && !moved.At(1));
        checkRange(moved, &a, &a);
    }
    assert(destroyed.empty());
}

} // namespace

int main() {
    checkPlain();
    checkIndexed();
    checkReferences();
}

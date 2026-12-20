#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/DataTypes.hpp"
#include "GameCore/City/Operations/Types/TypeHash.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Types/Functions.inl"
#include "Serialization/Array.inl"

#include <cassert>
#include <cstdlib>
#include <vector>

namespace {

using GameCore::UnitTypes;
using namespace Serialization;

struct Row {
    uint hash, index;
    const char* type;
    const char* name;
    const char* description;

    uint GetTypeHash() const { return hash; }
    uint GetCollectionIndex() const { return index; }
    const char* GetTypeName() const { return type; }
    const char* GetName() const { return name; }
    const char* GetDescription() const { return description; }
};

GameCore::Definition::DefinitionCollectionWithTypeIndex<Row> rows;
constexpr uint high = 0xf0123456u;

// Exercise the hash adapters through ADL on this test's private collection.
enum class RowKey : uint {};
uint GetHash(RowKey key) { return GameCore::Types::GetTypeHashT(rows, key); }
RowKey GetIndex(RowKey key) { return GameCore::Types::GetTypeIndexT(rows, key); }
const char* GetName(RowKey key) { return GameCore::Types::GetTypeNameT(rows, key); }

struct Output final : OStream {
    std::vector<uint> words;
    bool IsOpen() const override { return true; }
    std::size_t GetOffset() const override { return words.size() * sizeof(uint); }
    void SetOffset(std::size_t) override { std::abort(); }
    int Write(const void*, std::size_t) override { std::abort(); }
    int Write(const Platform::MemoryBuffer&) override { std::abort(); }
};

struct Input final : IStream {
    std::vector<uint> words;
    std::size_t cursor = 0;
    Input(std::initializer_list<uint> data) : words(data) {}
    uint next() { return words.at(cursor++); }
};

void typeLookups() {
    using namespace GameCore::Types;
    const auto zero = UnitTypes(0);
    const auto hash = static_cast<UnitTypes>(high);
    assert(GetTypeHashT(rows, zero) == high);
    assert(GetTypeHashT(rows, UnitTypes(2047)) == UINT32_MAX);
    assert(GetTypeHashT(rows, UnitTypes(2048)) == 2048);
    assert(GetTypeIndexT(rows, zero) == zero);
    assert(GetTypeIndexT(rows, hash) == UnitTypes(2));
    assert(GetTypeIndexT(rows, UnitTypes(2047)) == UnitTypes::NO_UNIT);
    assert(GetTypeIndexT(rows, UnitTypes(2048)) == UnitTypes::NO_UNIT);
    assert(GetTypeNameT(rows, zero) == rows.At(0)->type);
    assert(GetTypeDisplayNameT(rows, hash) == rows.At(0)->name);
    assert(GetTypeDisplayDescriptionT(rows, hash) == rows.At(0)->description);
    assert(!GetTypeDisplayDescriptionT(rows, UnitTypes(1)));
    assert(*GetTypeNameT(rows, UnitTypes(2047)) == 0);
    assert(*GetTypeDisplayNameT(rows, UnitTypes(2048)) == 0);
    assert(GetHashT<RowKey>(GameCore::HashID(0)) == high);
    assert(GetIndexT<RowKey>(GameCore::HashID(high)) == RowKey(2));
    assert(GetNameT<RowKey>(GameCore::HashID(high)) == rows.At(0)->type);
}

void scalar() {
    assert(HashToIndex(0, rows) == 2);
    assert(HashToIndex(2047, rows) == 0);
    assert(HashToIndex(2048, rows) == -1);
    assert(IndexToHash(0, rows) == high);
    assert(IndexToHash(high, rows) == high);
    assert(IndexToHash(2048, rows) == UINT32_MAX);
    Output out;
    WriteIndexToHash(out, 1, rows);
    assert((out.words == std::vector<uint>{2047}));
    out << GameCore::AI::BehaviorTree::DataTypes::INT_DATA;
    out << GameCore::City::Operations::Types::BUILD;
    assert((out.words == std::vector<uint>{2047, 3, 739199558}));
    Input in{high, 2048};
    assert(ReadHashToIndexVersioned(in, rows, -1, 0, -8) == -8 && !in.cursor);
    assert(ReadHashToIndexVersioned(in, rows, 0, 0, -8) == 2);
    assert(ReadHashToIndex(in, rows) == -1 && in.cursor == 2);
}

void arrays() {
    int values[]{-4, 5, 6};
    Output out;
    assert(WriteIndexHashArray(out, values, rows));
    assert((out.words == std::vector<uint>{2, high, uint(-4), 2047, 5}));
    Input in{4, high, 10, 2048, 11, 2047, 12, high, 13};
    assert(ReadIndexHashArrayVersioned(in, values, rows, -1, 0, -9));
    assert(!in.cursor && values[0] == -9 && values[1] == 5 && values[2] == -9);
    assert(ReadIndexHashArrayVersioned(in, values, rows, 0, 0, -9));
    assert(in.cursor == 9 && values[0] == 12 && values[1] == 5 && values[2] == 13);

    GameCore::FixedPoint q8[3], fallback;
    assert(q8[0].GetRaw() == 0);
    fallback.SetRaw(-321);
    Input plain{3, uint(-1), 129, 512};
    assert(ReadArrayVersioned(plain, q8, 2, 0, 1, fallback) == 2);
    assert(!plain.cursor && q8[0].GetRaw() == -321 && q8[1].GetRaw() == -321);
    assert(ReadArrayVersioned(plain, q8, 2, 1, 1, fallback) == 3);
    assert(plain.cursor == 4 && q8[0].GetRaw() == -1 && q8[1].GetRaw() == 129);
    assert(q8[2].GetRaw() == 0);
    assert(&(out << q8[0]) == &out && out.words.back() == UINT32_MAX);
    assert(ReadIndexHashArrayVersioned(plain, q8, rows, 0, 1, -2));
    assert(q8[0].GetRaw() == -512 && q8[1].GetRaw() == 129 && q8[2].GetRaw() == -512);
}

} // namespace

// Isolate host I/O and repository selection at the native call boundaries.
namespace Serialization {
OStream::~OStream() = default;
bool OStream::IsMemoryStream() const { return false; }
void OStream::WriteObject(const uint& v) { static_cast<Output*>(this)->words.push_back(v); }
void OStream::WriteObject(const int& v) { static_cast<Output*>(this)->words.push_back(uint(v)); }
void IStream::ReadObject(uint& v) { v = static_cast<Input*>(this)->next(); }
void IStream::ReadObject(int& v) { v = static_cast<int>(static_cast<Input*>(this)->next()); }
} // namespace Serialization

int main() {
    rows.push_back(new Row{high, 2, "TYPE", "Name", "Description"});
    rows.push_back(new Row{2047, 0, "OTHER", nullptr, nullptr});
    typeLookups();
    scalar();
    arrays();

    rows.push_back(new Row{high, 1, "LATEST", nullptr, nullptr});
    assert(Serialization::HashToIndex(high, rows) == 1);
    assert(GameCore::Types::GetNameT<RowKey>(GameCore::HashID(high)) == rows.At(2)->type);
}

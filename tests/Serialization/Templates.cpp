#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"

#include "WordInput.hpp"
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
    int Write(const void* data, std::size_t size) override {
        assert(size == sizeof(uint));
        uint word;
        std::memcpy(&word, data, size);
        words.push_back(word);
        return 1;
    }
    int Write(const Platform::MemoryBuffer&) override { std::abort(); }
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

void playerIds() {
    using GameCore::PlayerTypes;
    Output out;
    EnumToStream(out, PlayerTypes::NO_PLAYER);
    EnumToStream(out, PlayerTypes::BARBARIAN_PLAYER);
    assert((out.words == std::vector<uint>{UINT32_MAX, 63}));
    Input in{UINT32_MAX, 63};
    PlayerTypes id{};
    EnumFromStream(in, id);
    assert(id == PlayerTypes::NO_PLAYER);
    EnumFromStream(in, id);
    assert(id == PlayerTypes::BARBARIAN_PLAYER && in.cursor == 2);
}

void scalar() {
    assert(ValidateHash(0, rows) == high);
    assert(ValidateHash(high, rows) == high);
    assert(ValidateHash(2048, rows) == UINT32_MAX);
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
    assert(in.GetSizeLeft() == 8);
    assert(ReadHashToIndexVersioned(in, rows, -1, 0, -8) == -8 && !in.cursor);
    assert(ReadHashToIndexVersioned(in, rows, 0, 0, -8) == 2);
    assert(ReadHashToIndex(in, rows) == -1 && in.cursor == 2);
    assert(!in.OutstandingRequests() && in.GetSizeLeft() == 0);
    in.SetOffset(12);
    assert(in.GetSizeLeft() == 0);
}

void records() {
    using GameCore::RelicSource;
    Output out;
    const GameCore::PlotCoord tile(-2, 4);
    const auto source = RelicSource::NO_RELIC_SOURCE;
    GameCore::AI::CityPlotReservationInfo reservation;
    reservation.Controller = high;
    reservation.Value.SetRaw(-325);
    reservation.Tag = 21;
    assert(&(out << tile << source << reservation) == &out);
    assert((out.words == std::vector<uint>{uint(-2), 4, UINT32_MAX, 1, high, uint(-325), 21}));

    Input in{uint(-2), 4, UINT32_MAX, 1, high, uint(-325), 21};
    GameCore::PlotCoord result;
    RelicSource restored{};
    GameCore::AI::CityPlotReservationInfo copy;
    assert(&(in >> result >> restored >> copy) == &in);
    assert(result.x == -2 && result.y == 4 && restored == source);
    assert(copy.Controller == high && copy.Value.GetRaw() == -325 && copy.Tag == 21);
    assert(!in.OutstandingRequests() && in.GetSizeLeft() == 0);
}

using Catalog = GameCore::Definition::DefinitionCollectionWithTypeIndex<Row>;
Catalog yields;
const Catalog& yieldDefinitions() { return yields; }

void indexLists() {
    yields.push_back(new Row{high, 0, "A", nullptr, nullptr});
    yields.push_back(new Row{2047, 1, "B", nullptr, nullptr});
    GameCore::IndexList<GameCore::FixedPoint, Catalog, yieldDefinitions, void> values;
    values.Reset();
    values[0].SetRaw(-325);
    values[1].SetRaw(400);
    Output out;
    assert(&(out << values) == &out);
    assert((out.words == std::vector<uint>{2, high, uint(-325), 2047, 400}));
    // Restore by hash, consume unrecognized values and clear absent ones.
    Input in{2, 2047, 123, 9999, 456};
    assert(&(in >> values) == &in && in.cursor == 5);
    assert(values[0].GetRaw() == 0 && values[1].GetRaw() == 123);
}

void visibilityCounts() {
    GameCore::Map::Player::Visibility::PlayerTypeCount count{};
    count.uCount = 12;
    Input older{4, 63, 42};
    assert(&(older >> count) == &older);
    assert(count.ePlayer == GameCore::PlayerTypes::BARBARIAN_PLAYER);
    assert(count.uCount == 0 && older.cursor == 2 && !older.pending);
    Input current{5, UINT32_MAX, 21, 42};
    assert(&(current >> count) == &current);
    assert(count.ePlayer == GameCore::PlayerTypes::NO_PLAYER);
    assert(count.uCount == 21 && current.cursor == 3 && !current.pending);
}

void climateRecords() {
    GameCore::Game::Climate::CarbonSequestered record;
    record.m_ePlayer = GameCore::PlayerTypes::BARBARIAN_PLAYER;
    record.m_iAmount = -17;
    Output out;
    assert(&(out << record) == &out);
    assert((out.words == std::vector<uint>{28, 63, uint(-17)}));

    Input in{28, UINT32_MAX, 3200, 42};
    assert(&(in >> record) == &in);
    assert(record.m_ePlayer == GameCore::PlayerTypes::NO_PLAYER);
    assert(record.m_iAmount == 3200);
    assert(in.cursor == 3 && !in.pending);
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

int main() {
    rows.push_back(new Row{high, 2, "TYPE", "Name", "Description"});
    rows.push_back(new Row{2047, 0, "OTHER", nullptr, nullptr});
    typeLookups();
    playerIds();
    scalar();
    records();
    climateRecords();
    visibilityCounts();
    arrays();
    indexLists();

    rows.push_back(new Row{high, 1, "LATEST", nullptr, nullptr});
    assert(Serialization::HashToIndex(high, rows) == 1);
    assert(GameCore::Types::GetNameT<RowKey>(GameCore::HashID(high)) == rows.At(2)->type);
}

#include "GameCore/Map/SparsePlotData.hpp"

// XP2 test 0x2ddb7c0 SparsePlotData::Deserialize
// XP2 test 0x2ddbac0 SparsePlotData::Serialize
// XP2 test 0x2ddf900 SparsePlotData::Deserialize
// XP2 test 0x2ddfc00 SparsePlotData::Serialize

#include <stdexcept>
#include <utility>

namespace {
using namespace GameCore::Map;

void check(bool value) {
    if (!value) throw std::runtime_error("unexpected sparse plot data");
}

template<class Row>
void exercise(Row initial) {
    SparsePlotData<Row> data;
    const auto& view = data;
    check(&view[0] == &view[-1]);
    data.Initialize(3, initial);
    initial[0] = 30;
    check(view[1][0] == 7 && &view[1] == &view[-1]);
    data[3][0] = -4;
    check(&data[3] == &data[-2] && view[0][0] == -4);
    check(data[2][0] == -4);
    data[2][0] = 13;
    data[0][0] = 16;
    check(view[2][0] == 13 && view[1][0] == -4);
    check(data.toString().empty());

    SparsePlotData<Row> copied, moved;
    check(&(copied = data) == &copied);
    copied[0][0] = 1;
    check(&(moved = std::move(copied)) == &moved);
    check(moved[0][0] == 1 && view[0][0] == 16);
    check(std::as_const(moved)[1][0] == -4 && moved[2][0] == 13);
    data.Initialize(1, initial);
    check(&view[0] == &view[1] && data[0][0] == 30);
}
} // namespace

int main() {
    PlotYieldList yields;
    yields.values = {7, 8};
    exercise(yields);
    exercise(eastl::vector<int>{7, 8});

    SparsePlotData<eastl::vector<int>> data;
    check(data.IsEmpty() && !data.Size() && !data.IsAllocated(0));
    data.Initialize(2, {9});
    check(!data.IsEmpty() && data.Size() == 2 && !data.IsAllocated(0));
    check(!data.IsAllocated(-1) && !data.IsAllocated(2));
    data[0][0] = 11;
    check(data.IsAllocated(0) && !data.IsAllocated(1));
    data.Clear();
    check(data.IsEmpty() && !data.IsAllocated(0) && data[0][0] == 9);
}

#include "GameCore/Map/SparsePlotData.hpp"

#include <sstream>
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
    check(!data.IsEmpty() && data.Size() == 3 && !data.IsAllocated(1));
    initial[0] = 30;
    check(view[1][0] == 7 && &view[1] == &view[-1]);
    data[3][0] = -4;
    check(&data[3] == &data[-2] && view[0][0] == -4);
    check(data[2][0] == -4);
    data[2][0] = 13;
    data[0][0] = 16;
    check(view[2][0] == 13 && view[1][0] == -4);
    check(data.IsAllocated(2) && !data.IsAllocated(1) && data.IsAllocated(0));
    check(data.toString().empty());

    SparsePlotData<Row> copied, moved;
    check(&(copied = data) == &copied);
    copied[0][0] = 1;
    check(&(moved = std::move(copied)) == &moved);
    check(moved[0][0] == 1 && view[0][0] == 16);
    check(std::as_const(moved)[1][0] == -4 && moved[2][0] == 13);
    data.Initialize(1, initial);
    check(!data.IsAllocated(0) && &view[0] == &view[1] && data[0][0] == 30);
    data.Clear();
    check(data.IsEmpty() && data.Size() == 0 && view[0][0] == 30);
}
std::string words(std::initializer_list<int> values) {
    std::string bytes;
    for (unsigned int word : values)
        for (int i = 0; i < 4; ++i) bytes.push_back(static_cast<char>(word >> (8 * i)));
    return bytes;
}

void vectorStream() {
    using Plots = SparsePlotData<eastl::vector<int>>;
    Plots plots;
    plots.Initialize(3, {-2});
    plots[2].push_back(9);
    plots[0].clear();
    std::ostringstream out;
    Plots::Serialize(out, plots, {});
    const auto expected = words({4, 1, -2, 3, 1, -1, 0, 2, 2, -2, 9, 0});
    check(out.str() == expected);

    std::istringstream in(expected + "!");
    plots.Initialize(8, {1, 2, 3});
    Plots::Deserialize(in, plots, {});
    const auto& view = plots;
    check(in.get() == '!' && plots.Size() == 3);
    check(plots.IsAllocated(0) && view[0].empty() && !plots.IsAllocated(1));
    check(view[1].size() == 1 && view[1][0] == -2 && view[2].size() == 2 && view[2][1] == 9);
    std::ostringstream again;
    Plots::Serialize(again, plots, {});
    check(again.str() == expected);
}

void yieldStream() {
    using Plots = SparsePlotData<PlotYieldList>;
    const std::uint32_t hashes[] = {9001, 9002};
    PlotYieldList empty;
    empty.values = {7, 8};
    empty.fallback = 99;
    Plots plots;
    plots.Initialize(2, empty);
    plots[1][0] = -11;
    std::ostringstream out;
    Plots::Serialize(out, plots, {hashes});
    const auto expected = words({4, 2, 9001, 7, 9002, 8, 2, -1, 0, 1, 2, 9001, -11, 9002, 8});
    check(out.str() == expected);

    const std::uint32_t reordered[] = {9002, 9003, 9001};
    std::istringstream in(expected + "!");
    Plots::Deserialize(in, plots, {reordered});
    const auto& view = plots;
    check(in.get() == '!' && view[0].fallback == 0 && !plots.IsAllocated(0));
    check(view[0].values == std::vector<int>({8, 0, 7}));
    check(view[1].values == std::vector<int>({8, 0, -11}));

    std::istringstream missing(expected.substr(0, expected.size() - 1));
    bool failed = false;
    try {
        Plots::Deserialize(missing, plots, {hashes});
    } catch (const std::runtime_error&) {
        failed = true;
    }
    check(failed && view[1].values == std::vector<int>({-11, 0}));
}
} // namespace

int main() {
    vectorStream();
    yieldStream();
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

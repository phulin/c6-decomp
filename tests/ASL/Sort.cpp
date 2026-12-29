#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/algorithm"

#include <cassert>
#include <vector>

namespace {
struct Item {
    int key;
    int index;
    bool operator<(const Item& other) const { return key < other.key; }
};
}

int main() {
    for (int size : {0, 1, 2, 31, 32, 33, 41, 42, 64, 127, 257}) {
        for (int distinct : {1, 2, 11, 257}) {
            std::vector<int> values;
            for (int i = size; i > 0; --i) values.push_back((i * 53) % distinct);
            auto expected = values;
            std::sort(expected.begin(), expected.end());
            auto heap = values;
            ASL::StdLib::Sort::sort(values.begin(), values.end());
            assert(values == expected);
            ASL::StdLib::Sort::make_heap(heap.begin(), heap.end());
            assert(std::is_heap(heap.begin(), heap.end()));
            ASL::StdLib::Sort::sort_heap(heap.begin(), heap.end());
            assert(heap == expected);

            const auto descending = [](int a, int b) { return a > b; };
            std::reverse(expected.begin(), expected.end());
            ASL::StdLib::Sort::sort(values.begin(), values.end(), descending);
            assert(values == expected);
            ASL::StdLib::Sort::make_heap(heap.begin(), heap.end(), descending);
            assert(std::is_heap(heap.begin(), heap.end(), descending));
            ASL::StdLib::Sort::sort_heap(heap.begin(), heap.end(), descending);
            assert(heap == expected);
        }
    }
    // XP2 promotes the right child when both children have equal keys.
    std::vector<Item> tied{{0, 0}, {2, 1}, {2, 2}};
    ASL::StdLib::Sort::make_heap(tied.begin(), tied.end());
    assert(tied.front().index == 2);
}

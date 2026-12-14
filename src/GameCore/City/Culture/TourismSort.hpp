#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <span>
#include <utility>

namespace Simulation::Detail {

// Shared partition and tie order of XP2 tourism, park and city rankings.
template<class T, class Compare>
void SortTourismEntries(std::span<T> plots, Compare before) {
    if (plots.empty()) return;
    // The depth-limit path moves the lesser child up, choosing the right
    // child on ties, then promotes the displaced entry from the leaf.
    const auto heap_sort = [&](std::span<T> range) {
        const auto adjust = [&](std::size_t root, std::size_t length, T value) {
            auto hole = root;
            while (2 * hole + 1 < length) {
                auto child = 2 * hole + 1;
                if (child + 1 < length && !before(range[child + 1], range[child])) ++child;
                range[hole] = range[child];
                hole = child;
            }
            while (hole > root && before(range[(hole - 1) / 2], value)) {
                range[hole] = range[(hole - 1) / 2];
                hole = (hole - 1) / 2;
            }
            range[hole] = value;
        };
        for (auto i = range.size() / 2; i > 0; --i) adjust(i - 1, range.size(), range[i - 1]);
        for (auto n = range.size(); n > 1; --n) {
            const auto value = std::exchange(range[n - 1], range[0]);
            adjust(0, n - 1, value);
        }
    };
    const auto partition = [&](auto&& self, std::span<T> range, int depth) -> void {
        if (depth == 0) return heap_sort(range);
        if (range.size() <= 28) return;
        std::array<T, 3> sample{range.front(), range[range.size() / 2], range.back()};
        std::ranges::sort(sample, before);
        const T pivot = sample[1];
        std::size_t i = 0, j = range.size();
        while (true) {
            while (before(range[i], pivot)) ++i;
            do { --j; } while (before(pivot, range[j]));
            if (i >= j) break;
            std::swap(range[i++], range[j]);
        }
        self(self, range.subspan(i), depth - 1);
        self(self, range.first(i), depth - 1);
    };
    partition(partition, plots, 2 * (static_cast<int>(std::bit_width(plots.size())) - 1));
    // A stable final pass preserves the partition order within ties.
    std::stable_sort(plots.begin(), plots.end(), before);
}

} // namespace Simulation::Detail

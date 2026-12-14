#pragma once

#include <algorithm>
#include <bit>
#include <span>
#include <vector>

namespace Simulation::MapGeneration {

// XP2 partitions ranges larger than 28 before the final insertion pass.
// Swaps across equal keys affect both starting regions and water territory IDs.
template<class T, class Compare>
void partition_rows(std::span<T> rows, int depth, Compare before) {
    if (!depth) {
        std::partial_sort(rows.begin(), rows.end(), rows.end(), before);
        return;
    }
    if (rows.size() <= 28) return;
    const auto& a = rows.front();
    const auto& b = rows[rows.size() / 2];
    const auto& c = rows.back();
    const T pivot = before(a, b) ? (before(b, c) ? b : before(a, c) ? c : a)
                                 : (before(a, c) ? a : before(b, c) ? c : b);
    auto left = rows.begin(), right = rows.end();
    for (;;) {
        while (before(*left, pivot)) ++left;
        do { --right; } while (before(pivot, *right));
        if (left >= right) break;
        std::iter_swap(left++, right);
    }
    const auto cut = left - rows.begin();
    partition_rows(rows.subspan(cut), depth - 1, before);
    partition_rows(rows.first(cut), depth - 1, before);
}

template<class T, class Compare>
void sort_map_rows(std::vector<T>& rows, Compare before) {
    if (rows.empty()) return;
    partition_rows(std::span(rows), 2 * (std::bit_width(rows.size()) - 1), before);
    std::stable_sort(rows.begin(), rows.end(), before);
}

} // namespace Simulation::MapGeneration

#pragma once

#include <span>
#include <utility>

namespace Simulation::Detail {

// The native heap fallback promotes the right child on a tie, then pushes
// the saved element back up the path only on strict comparisons.
template<class T, class Less>
void HeapSort(std::span<T> rows, Less less) {
    const auto adjust = [&](std::size_t start, std::size_t end) {
        auto pos = start;
        const auto saved = rows[pos];
        while (pos < end / 2) {
            auto child = 2 * pos + 1;
            if (child + 1 < end && !less(rows[child + 1], rows[child])) ++child;
            rows[pos] = rows[child];
            pos = child;
        }
        while (pos > start && less(rows[(pos - 1) / 2], saved)) {
            rows[pos] = rows[(pos - 1) / 2];
            pos = (pos - 1) / 2;
        }
        rows[pos] = saved;
    };
    for (auto i = rows.size() / 2; i > 0; --i) adjust(i - 1, rows.size());
    for (auto n = rows.size(); n > 1; --n) {
        std::swap(rows[0], rows[n - 1]);
        adjust(0, n - 1);
    }
}

// Above 32 rows, equal keys can move during partitioning. This affects
// allocation and emergency selection even when the keys compare equal.
template<class T, class Less>
void AslSort(std::span<T> rows, std::size_t budget, Less less) {
    const auto n = rows.size();
    if (n <= 32) {
        for (std::size_t i = 1; i < n; ++i) {
            for (auto j = i; j > 0 && less(rows[j], rows[j - 1]); --j)
                std::swap(rows[j], rows[j - 1]);
        }
        return;
    }
    if (budget == 0) return HeapSort(rows, less);

    const auto median = [&](std::size_t a, std::size_t b, std::size_t c) {
        if (less(rows[b], rows[a])) std::swap(rows[a], rows[b]);
        if (less(rows[c], rows[b])) std::swap(rows[b], rows[c]);
        if (less(rows[b], rows[a])) std::swap(rows[a], rows[b]);
    };
    const auto mid = n / 2;
    if (n > 41) {
        const auto step = n / 8;
        median(0, step, 2 * step);
        median(mid - step, mid, mid + step);
        median(n - 1 - 2 * step, n - 1 - step, n - 1);
        median(step, mid, n - 1 - step);
    } else {
        median(0, mid, n - 1);
    }

    // Grow a block of pivot ties [lo, hi) while scanning outwards.
    const auto pivot = rows[mid];
    auto lo = mid, hi = mid + 1;
    auto left = lo, right = hi;
    for (;;) {
        while (right < n && !less(rows[right], pivot)) {
            if (!less(pivot, rows[right])) std::swap(rows[hi++], rows[right]);
            ++right;
        }
        while (left > 0 && !less(pivot, rows[left - 1])) {
            --left;
            if (!less(rows[left], pivot)) std::swap(rows[--lo], rows[left]);
        }
        if (left == 0 && right == n) break;
        if (left == 0) {
            if (right != hi) std::swap(rows[lo], rows[hi]);
            ++hi;
            std::swap(rows[lo++], rows[right++]);
        } else if (right == n) {
            std::swap(rows[--left], rows[--lo]);
            std::swap(rows[lo], rows[--hi]);
        } else {
            std::swap(rows[--left], rows[right++]);
        }
    }
    budget = budget / 2 + budget / 4;
    AslSort(rows.first(lo), budget, less);
    AslSort(rows.subspan(hi), budget, less);
}

} // namespace Simulation::Detail

#pragma once

#include <algorithm>
#include <functional>
#include <iterator>
#include <utility>

namespace ASL::StdLib::Sort {

// XP2's heap fallback selects the right child when both compare equal.
template<class Iterator, class Compare>
void adjustHeap(Iterator rows, std::size_t start, std::size_t end, Compare less) {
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
}

// Linux XP2 RVA 0x2cef230
template<class Iterator, class Compare>
void make_heap(Iterator first, Iterator last, Compare less) {
    const auto n = static_cast<std::size_t>(last - first);
    for (auto i = n / 2; i > 0; --i) adjustHeap(first, i - 1, n, less);
}

// Linux XP2 RVA 0x245e310
template<class Iterator>
void make_heap(Iterator first, Iterator last) {
    Sort::make_heap(first, last, std::less<>{});
}

// Linux XP2 RVA 0x2cef270
template<class Iterator, class Compare>
void sort_heap(Iterator first, Iterator last, Compare less) {
    while (last - first > 1) {
        std::iter_swap(first, --last);
        adjustHeap(first, 0, static_cast<std::size_t>(last - first), less);
    }
}

// Linux XP2 RVA 0x245e360
template<class Iterator>
void sort_heap(Iterator first, Iterator last) {
    Sort::sort_heap(first, last, std::less<>{});
}

// Linux XP2 RVA 0x2cef280
template<class Iterator, class Compare>
void _Insertion_sort(Iterator first, Iterator last, Compare less) {
    for (auto i = first + 1; i != last; ++i)
        for (auto j = i; j != first && less(*j, *(j - 1)); --j)
            std::iter_swap(j, j - 1);
}

// Linux XP2 RVA 0x245e370
template<class Iterator>
void _Insertion_sort(Iterator first, Iterator last) {
    Sort::_Insertion_sort(first, last, std::less<>{});
}

// Linux XP2 RVA 0x2cef010
template<class Iterator, class Compare>
std::pair<Iterator, Iterator> _Unguarded_partition(Iterator rows, Iterator last, Compare less) {
    const auto n = static_cast<std::size_t>(last - rows);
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
    return {rows + lo, rows + hi};
}

// Linux XP2 RVA 0x245e0b0
template<class Iterator>
std::pair<Iterator, Iterator> _Unguarded_partition(Iterator rows, Iterator last) {
    return Sort::_Unguarded_partition(rows, last, std::less<>{});
}

// Linux XP2 RVA 0x2ceef00
template<class Iterator, class Difference, class Compare>
void _Sort(Iterator first, Iterator last, Difference budget, Compare less) {
    while (last - first > 32 && budget > 0) {
        const auto equal = _Unguarded_partition(first, last, less);
        budget = budget / 2 + budget / 4;
        if (equal.first - first < last - equal.second) {
            _Sort(first, equal.first, budget, less);
            first = equal.second;
        } else {
            _Sort(equal.second, last, budget, less);
            last = equal.first;
        }
    }
    if (last - first > 32) {
        Sort::make_heap(first, last, less);
        Sort::sort_heap(first, last, less);
    } else if (last - first > 1) {
        _Insertion_sort(first, last, less);
    }
}

// Linux XP2 RVA 0x245dfa0
template<class Iterator, class Difference>
void _Sort(Iterator first, Iterator last, Difference budget) {
    while (last - first > 32 && budget > 0) {
        const auto equal = _Unguarded_partition(first, last);
        budget = budget / 2 + budget / 4;
        if (equal.first - first < last - equal.second) {
            _Sort(first, equal.first, budget);
            first = equal.second;
        } else {
            _Sort(equal.second, last, budget);
            last = equal.first;
        }
    }
    if (last - first > 32) {
        Sort::make_heap(first, last);
        Sort::sort_heap(first, last);
    } else if (last - first > 1) {
        _Insertion_sort(first, last);
    }
}

// Linux XP2 RVA 0x2ceee00
template<class Iterator, class Compare>
void sort(Iterator first, Iterator last, Compare less) {
    _Sort(first, last, last - first, less);
}

// Linux XP2 RVA 0x241f2f0
template<class Iterator>
void sort(Iterator first, Iterator last) {
    _Sort(first, last, last - first);
}

} // namespace ASL::StdLib::Sort

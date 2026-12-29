#pragma once

#include <algorithm>
#include <functional>
#include <iterator>
#include <utility>

namespace ASL::StdLib::Sort {

#ifdef _MSC_VER
// XP2 calls the VS2015 standard library on Windows. Its sort helpers
// include the comparator for each individual call site.
using std::sort;
#else

// Linux XP2 RVA 0x2053060
template<class Iterator>
typename std::iterator_traits<Iterator>::difference_type* _Dist_type(Iterator) {
    return nullptr;
}

// Linux XP2 RVA 0x2053070
template<class Iterator>
typename std::iterator_traits<Iterator>::value_type* _Val_type(Iterator) {
    return nullptr;
}

// Linux XP2 RVA 0x2cef570
template<class Iterator, class Difference, class Value, class Compare>
void _Push_heap(Iterator first, Difference hole, Difference top, Value value, Compare less) {
    for (auto parent = (hole - 1) / 2; hole > top && less(first[parent], value);
         parent = (hole - 1) / 2) {
        first[hole] = first[parent];
        hole = parent;
    }
    first[hole] = value;
}

// Linux XP2 RVA 0x2cef4c0
template<class Iterator, class Difference, class Value, class Compare>
void _Adjust_heap(Iterator first, Difference hole, Difference count, Value value, Compare less) {
    const auto top = hole;
    auto child = 2 * hole + 2;
    while (child < count) {
        // XP2 promotes the right child when keys compare equal.
        if (less(first[child], first[child - 1])) --child;
        first[hole] = first[child];
        hole = child;
        child = 2 * hole + 2;
    }
    if (child == count) {
        first[hole] = first[count - 1];
        hole = count - 1;
    }
    _Push_heap(first, hole, top, value, less);
}

// Linux XP2 RVA 0x2cef460
template<class Iterator, class Difference, class Value, class Compare>
void _Make_heap(Iterator first, Iterator last, Compare less, Difference*, Value*) {
    const Difference count = last - first;
    for (Difference hole = count / 2; hole > 0;) {
        --hole;
        _Adjust_heap(first, hole, count, Value(first[hole]), less);
    }
}

// Linux XP2 RVA 0x2cef230
template<class Iterator, class Compare>
void make_heap(Iterator first, Iterator last, Compare less) {
    if (last - first > 1)
        _Make_heap(first, last, less, _Dist_type(first), _Val_type(first));
}

// Linux XP2 RVA 0x245e310
template<class Iterator>
void make_heap(Iterator first, Iterator last) {
    Sort::make_heap(first, last, std::less<>{});
}

// Linux XP2 RVA 0x2cef6a0
template<class Iterator, class Difference, class Value, class Compare>
void _Pop_heap(Iterator first, Iterator last, Iterator result, Value value, Compare less, Difference*) {
    *result = *first;
    _Adjust_heap(first, Difference(0), Difference(last - first), value, less);
}

// Linux XP2 RVA 0x2cef670
template<class Iterator, class Value, class Compare>
void _Pop_heap_0(Iterator first, Iterator last, Compare less, Value*) {
    --last;
    _Pop_heap(first, last, last, Value(*last), less, _Dist_type(first));
}

// Linux XP2 RVA 0x2cef630
template<class Iterator, class Compare>
void pop_heap(Iterator first, Iterator last, Compare less) {
    if (last - first > 1) _Pop_heap_0(first, last, less, _Val_type(first));
}

// Linux XP2 RVA 0x2cef5e0
template<class Iterator, class Compare>
void _Sort_heap(Iterator first, Iterator last, Compare less) {
    for (; last - first > 1; --last) Sort::pop_heap(first, last, less);
}

// Linux XP2 RVA 0x2cef270
template<class Iterator, class Compare>
void sort_heap(Iterator first, Iterator last, Compare less) {
    _Sort_heap(first, last, less);
}

// Linux XP2 RVA 0x245e360
template<class Iterator>
void sort_heap(Iterator first, Iterator last) {
    Sort::sort_heap(first, last, std::less<>{});
}

// Linux XP2 RVA 0x2cef280
template<class Iterator, class Compare>
void _Insertion_sort(Iterator first, Iterator last, Compare less) {
    if (first == last) return;
    for (auto current = first; ++current != last;) {
        if (less(*current, *first)) {
            auto next = current;
            std::rotate(first, current, ++next);
        } else {
            auto position = current;
            for (auto previous = current; less(*current, *--previous);)
                position = previous;
            if (position != current) {
                auto next = current;
                std::rotate(position, current, ++next);
            }
        }
    }
}

// Linux XP2 RVA 0x245e370
template<class Iterator>
void _Insertion_sort(Iterator first, Iterator last) {
    Sort::_Insertion_sort(first, last, std::less<>{});
}

// Linux XP2 RVA 0x2cef3f0
template<class Iterator, class Compare>
void _Med3(Iterator first, Iterator mid, Iterator last, Compare less) {
    if (less(*mid, *first)) std::iter_swap(mid, first);
    if (less(*last, *mid)) std::iter_swap(last, mid);
    if (less(*mid, *first)) std::iter_swap(mid, first);
}

// Linux XP2 RVA 0x2cef350
template<class Iterator, class Compare>
void _Median(Iterator first, Iterator mid, Iterator last, Compare less) {
    if (last - first > 40) {
        const auto step = (last - first + 1) / 8;
        _Med3(first, first + step, first + 2 * step, less);
        _Med3(mid - step, mid, mid + step, less);
        _Med3(last - 2 * step, last - step, last, less);
        _Med3(first + step, mid, last - step, less);
    } else {
        _Med3(first, mid, last, less);
    }
}

// Linux XP2 RVA 0x2cef010
template<class Iterator, class Compare>
std::pair<Iterator, Iterator> _Unguarded_partition(Iterator first, Iterator last, Compare less) {
    auto lo = first + (last - first) / 2;
    auto hi = lo + 1;
    _Median(first, lo, last - 1, less);

    // Keep the pivot and its ties in [lo, hi) as the scans move outward.
    while (first < lo && !less(*(lo - 1), *lo) && !less(*lo, *(lo - 1))) --lo;
    while (hi < last && !less(*hi, *lo) && !less(*lo, *hi)) ++hi;
    auto right = hi;
    auto left = lo;
    for (;;) {
        for (; right < last; ++right) {
            if (less(*lo, *right)) continue;
            if (less(*right, *lo)) break;
            std::iter_swap(hi++, right);
        }
        for (; first < left; --left) {
            if (less(*(left - 1), *lo)) continue;
            if (less(*lo, *(left - 1))) break;
            std::iter_swap(--lo, left - 1);
        }
        if (first == left && right == last) return {lo, hi};
        if (first == left) {
            if (right != hi) std::iter_swap(lo, hi);
            ++hi;
            std::iter_swap(lo++, right++);
        } else if (right == last) {
            if (--left != --lo) std::iter_swap(left, lo);
            std::iter_swap(lo, --hi);
        } else {
            std::iter_swap(right++, --left);
        }
    }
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

#endif

} // namespace ASL::StdLib::Sort

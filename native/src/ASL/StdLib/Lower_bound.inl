#pragma once

#include <iterator>

namespace ASL::StdLib::Lower_bound {

// Linux XP2 RVA 0x2115170
// Linux XP2 RVA 0x22a72a0
template<class Iterator, class Value, class Compare>
Iterator _Lower_bound_unchecked(Iterator first, Iterator last,
                                const Value& value, Compare& compare) {
    auto count = std::distance(first, last);
    while (count > 0) {
        const auto half = count / 2;
        auto middle = first;
        std::advance(middle, half);
        if (compare(*middle, value)) {
            first = ++middle;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}

// Linux XP2 RVA 0x2115160
// Linux XP2 RVA 0x22a7060
template<class Iterator, class Value, class Compare>
Iterator lower_bound(Iterator first, Iterator last,
                     const Value& value, Compare compare) {
    return _Lower_bound_unchecked(first, last, value, compare);
}

} // namespace ASL::StdLib::Lower_bound

#pragma once

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <utility>
#include <EASTL/vector.h>

namespace GameCore::BOUNDEDKNAPSACK_ALGORITHM {

// XP2 defines this aggregate inside bounded_knapsack. Its implicit special
// members operate on the accumulated score and two non-owning links.
// Linux XP2 RVA 0x2058370
// Linux XP2 RVA 0x2058400
// Linux XP2 RVA 0x2058420
// Linux XP2 RVA 0x2058820
// Linux XP2 RVA 0x20588d0
// Linux XP2 RVA 0x2058940
// Linux XP2 RVA 0x206a470
// Linux XP2 RVA 0x206a4d0
// Linux XP2 RVA 0x206a840
// Linux XP2 RVA 0x206a8c0
// Linux XP2 RVA 0x206a920
// Linux XP2 RVA 0x206b170
// Linux XP2 RVA 0x206b1d0
// Linux XP2 RVA 0x206b540
// Linux XP2 RVA 0x206b5c0
// Linux XP2 RVA 0x206b620
// Linux XP2 RVA 0x2177aa0
// Linux XP2 RVA 0x28708a0
template<class Iterator>
struct KnapsackTracker {
    typename std::iterator_traits<Iterator>::value_type value{};
    Iterator item{};
    const KnapsackTracker* prev = nullptr;
};

// 0/1 knapsack over [first, last) within an unsigned integer capacity.
// Each candidate's value is accumulated with operator+, ranked against the
// incumbent via comp(candidate, incumbent), and selected items are written
// back to [first, out) in reverse traversal order, matching XP2.
// Linux XP2 RVA 0x2057990
// Linux XP2 RVA 0x20677f0
// Linux XP2 RVA 0x2067b30
// Linux XP2 RVA 0x2176dd0
// Linux XP2 RVA 0x286ff40
template<class Iterator, class Compare, class Weight>
Iterator bounded_knapsack(Iterator first, Iterator last, unsigned int capacity, Compare comp, Weight weight) {
    if (capacity == 0 || first == last) return first;

    using Value = typename std::iterator_traits<Iterator>::value_type;
    using Tracker = KnapsackTracker<Iterator>;
    const auto num_items = static_cast<std::size_t>(std::distance(first, last));
    eastl::vector<eastl::vector<Tracker>> table(num_items + 1);
    for (auto& cells : table) cells.resize(static_cast<std::size_t>(capacity) + 1);
    for (auto& cell : table[0]) cell.item = last;

    std::size_t row = 0;
    for (Iterator it = first; it != last; ++it, ++row) {
        const auto& prev_row = table[row];
        auto& curr_row = table[row + 1];
        for (std::size_t c = 0; c < curr_row.size(); ++c) {
            if (c < static_cast<unsigned int>(weight(*it))) {
                curr_row[c].value = prev_row[c].value;
                curr_row[c].item = last;
                curr_row[c].prev = &prev_row[c];
                continue;
            }
            Value candidate = prev_row[c - static_cast<unsigned int>(weight(*it))].value + *it;
            if (comp(candidate, prev_row[c].value)) {
                curr_row[c].value = candidate;
                curr_row[c].item = it;
                curr_row[c].prev = &prev_row[c - static_cast<unsigned int>(weight(*it))];
            } else {
                curr_row[c].value = prev_row[c].value;
                curr_row[c].item = last;
                curr_row[c].prev = &prev_row[c];
            }
        }
    }

    eastl::vector<Value> chosen;
    chosen.reserve(num_items);
    for (const Tracker* cur = &table.back().back(); cur && cur->prev != nullptr; cur = cur->prev) {
        if (cur->item != last) chosen.push_back(*cur->item);
    }
    return std::copy(chosen.begin(), chosen.end(), first);
}

// Linux XP2 RVA 0x286fd10
template<class Iterator, class Compare>
Iterator bounded_knapsack(Iterator first, Iterator last, unsigned int capacity, Compare comp) {
    using Value = typename std::iterator_traits<Iterator>::value_type;
    return bounded_knapsack(first, last, capacity, std::move(comp),
        [](const Value&) noexcept { return 1u; });
}

} // namespace GameCore::BOUNDEDKNAPSACK_ALGORITHM

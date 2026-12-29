#pragma once

#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include <algorithm>
#include <utility>
#include <vector>

namespace Collection {

// Linux XP2 RVA 0x2a02200
template<class Iterator>
Iterator UnsortedUnique(Iterator first, Iterator last) {
    // Game_NameManager.cpp sorts the iterators themselves. Equal text in
    // different slots therefore retains both positions in the weighted draw.
    std::vector<Iterator> slots;
    slots.reserve(last - first);
    for (auto it = first; it != last; ++it) slots.push_back(it);
    ASL::StdLib::Sort::sort(slots.begin(), slots.end());
    slots.erase(std::unique(slots.begin(), slots.end()), slots.end());

    auto out = first;
    std::size_t index = 0;
    for (auto it = first; it != last && index != slots.size(); ++it) {
        if (it != slots[index]) continue;
        std::swap(*it, *out);
        ++index;
        ++out;
    }
    return out;
}

} // namespace Collection

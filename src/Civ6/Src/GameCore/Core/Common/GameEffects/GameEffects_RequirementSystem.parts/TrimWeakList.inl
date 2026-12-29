#pragma once

#include <algorithm>
#include <vector>

// Linux XP2 RVA 0x241dd20
// Linux XP2 RVA 0x241dd50
template<class Weak>
void RequirementSystem_TrimWeakList(std::vector<Weak>& list, bool force) {
    if (!force && list.size() != list.capacity()) return;
    const auto end = std::remove_if(list.begin(), list.end(),
        // Linux XP2 RVA 0x244e1f0
        // Linux XP2 RVA 0x244e370
        [](Weak& item) { return item.expired(); });
    list.erase(end, list.end());
}

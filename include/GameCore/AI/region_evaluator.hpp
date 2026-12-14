#pragma once

#include <algorithm>
#include <cstdint>
#include <vector>

namespace GameCore::AI {
template<class Site>
struct RegionEvaluator {
    static void Execute(std::int32_t id, std::vector<Site>& sites, bool& has_location, bool& complete,
                        const auto& plots, auto evaluate) {
        has_location = false;
        std::ranges::fill(sites, Site{});
        if (id != -1) {
            std::size_t filled = 0;
            std::int32_t scratch = 0;
            for (std::int32_t i = 0; i < static_cast<std::int32_t>(plots.size()); ++i) {
                if (plots[i].region != id) continue;
                if (filled == sites.size()) break;
                has_location |= evaluate(i, sites[filled++], scratch);
            }
        }
        std::stable_sort(sites.begin(), sites.end());
        complete = true;
    }
};
} // namespace GameCore::AI

#include "c6/improvement_capture.hpp"
#include "c6/fortify.hpp"

#include <algorithm>

namespace c6 {

// Linux XP2 RVA 0x20e0990
std::span<const ImprovementCapture::Id> ImprovementCapture::GetImprovementPlots() const noexcept {
    return improvement_plots;
}

// Linux XP2 RVA 0x2bee850
bool ImprovementCapture::IsOccupiedByEnemy(Id index, bool major_only) const {
    const auto it = plots.find(index);
    if (!map.GetPlot(index) || it == plots.end()) return false;
    for (const auto* unit : it->second.layer_zero) {
        if (unit && !unit->IsDelayedDeath() && fortify::IsCombat(unit->movement) &&
            at_war(unit->health.owner) && (!major_only || major)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b1d1d0
bool ImprovementCapture::IsOccupiedByEnemy(Id index) const {
    return std::ranges::find(improvement_plots, index) != improvement_plots.end() &&
           IsOccupiedByEnemy(index, true);
}

// Linux XP2 RVA 0x2b1d270
ImprovementCapture::Id ImprovementCapture::GetOccupyingPlayer(Id index) const {
    Id result = -1;
    for (auto plot : improvement_plots) {
        if (plot != index || !map.GetPlot(index)) continue;
        const auto it = plots.find(index);
        if (it == plots.end()) continue;
        for (const auto* unit : it->second.layer_zero) {
            if (unit && !unit->IsDelayedDeath()) result = unit->health.owner;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2bebea0
void ImprovementCapture::HandleImprovementVisResets(Id) noexcept {}

// Linux XP2 RVA 0x2beb930
void ImprovementCapture::ExecuteImprovementCaptures() {
    for (auto index : GetImprovementPlots()) {
        const auto* plot = map.GetPlot(index);
        const auto it = plots.find(index);
        if (!plot || it == plots.end()) continue;
        auto& site = it->second;
        const Id type = site.type;
        const auto def = definitions.find(type);
        if (def == definitions.end() || !def->second.outside_territory ||
            !def->second.capturable || !IsOccupiedByEnemy(index)) continue;

        if (def->second.air_slots > 0 && site.improvement_is_parent) {
            const auto children = site.children;
            for (auto child : children) {
                if (child.type != 1) continue;
                auto* unit = find_unit(child);
                if (!unit || try_rebase(*unit, *plot, true)) continue;
                notify(unit->health.owner, 0xf9daff70, plot->location);
                kill(*unit, true, -1);
            }
        }
        const auto owner = GetOccupyingPlayer(index);
        if (site.has_owning_city || owner == -1) continue;
        site.type = site.improvement_owner = -1;
        if (set_improvement) set_improvement(plot->location, -1, -1, -1, false);
        site.type = type;
        site.improvement_owner = owner;
        if (set_improvement) set_improvement(plot->location, type, owner, -1, false);
    }
}

} // namespace c6

#include "c6/production.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6 {
namespace {

constexpr std::int32_t one = 256;

// Widen first, then keep the low 32 bits of each Q8 operation.
std::int32_t Add(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} + b);
}

std::int32_t Subtract(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} - b);
}

std::int32_t FromWhole(std::int32_t value) noexcept {
    return static_cast<std::int32_t>(std::int64_t{value} * one);
}

std::int32_t Multiply(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>((std::int64_t{a} * b) >> 8);
}

std::int32_t Divide(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} * one / b);
}

float AsFloat(std::int32_t value) noexcept {
    return static_cast<float>(value >> 8) + static_cast<float>(value & 255) / one;
}

std::int32_t FromPercent(std::int32_t percent, float base) noexcept {
    const float value = base + static_cast<float>(percent) * 0.01f;
    const float whole = std::floor(value);
    const auto fraction = static_cast<std::int32_t>((value - whole) * one);
    return FromWhole(static_cast<std::int32_t>(whole)) | (fraction & 255);
}

bool HasOrdinaryFront(const CityBuildQueue& queue) noexcept {
    if (queue.entries.empty()) {
        return false;
    }
    const auto kind = queue.entries.front().item.kind;
    return kind >= ProductionKind::unit && kind <= ProductionKind::project;
}

template <typename Queue>
auto& ProgressList(Queue& queue, ProductionKind kind) {
    switch (kind) {
    case ProductionKind::unit: return queue.units_q8;
    case ProductionKind::building: return queue.buildings_q8;
    case ProductionKind::district: return queue.districts_q8;
    case ProductionKind::project: return queue.projects_q8;
    }
    throw std::invalid_argument("unknown production kind");
}

void SetPercent(std::vector<std::int32_t>& list, std::int32_t index,
    std::int32_t cost, std::int32_t percent) {
    if (index >= 0 && static_cast<std::size_t>(index) < list.size()) {
        const auto product = static_cast<std::int32_t>(std::int64_t{cost} * percent);
        list[index] = FromWhole(product / 100);
    }
}

std::int32_t ApplyPlotModifiers(std::int32_t value, const ProductionRules& rules, bool district) {
    if (district || rules.wonder) {
        if (!district) {
            value = Multiply(value, rules.wonder_q8);
        }
        value = Multiply(value, rules.river_q8);
        if (rules.natural_wonder_q8 > one) {
            value = Multiply(value, rules.natural_wonder_q8);
        }
    }
    if (district || !rules.wonder) {
        if (rules.adjacent_city_river_q8 > one) {
            value = Multiply(value, rules.adjacent_city_river_q8);
        }
        if (!district) {
            value = Multiply(value, rules.non_wonder_q8);
        }
    }
    return value;
}

std::int32_t ApplyPrerequisiteDistrict(
    std::int32_t value, const ProductionRules& rules, const CityBuildQueue& queue) {
    if (rules.prerequisite_district == -1) {
        return value;
    }
    return Multiply(value, queue.GetTotalDistrictBuildingModifier(rules.prerequisite_district));
}

// Updates build a single multiplier first. Estimates instead scale the
// yield at each step, so their intermediate rounding can differ.
std::int32_t ProgressMultiplier(
    ProductionKind kind, const ProductionRules& rules, const CityBuildQueue& queue,
    std::int32_t initial_q8 = one) {
    auto percent = rules.government_percent;
    if (kind == ProductionKind::unit) {
        percent = Add(percent, rules.unit_percent);
    } else if (kind == ProductionKind::district) {
        percent = Add(percent, rules.district_percent);
    }
    auto government = FromPercent(percent, 1.0f);
    if (kind == ProductionKind::building) {
        if (rules.wonder) {
            government = Add(government, FromPercent(rules.wonder_percent, 0.0f));
        }
        const auto plot = ApplyPlotModifiers(initial_q8, rules, false);
        const auto combined = Multiply(plot, Multiply(government, rules.multiplier_q8));
        return ApplyPrerequisiteDistrict(combined, rules, queue);
    }
    const auto combined = Multiply(government, rules.multiplier_q8);
    return kind == ProductionKind::district ? ApplyPlotModifiers(combined, rules, true) : combined;
}

void ValidateCompletion(std::int32_t index, const BuildingCompletion& completion) {
    (void)completion.buildings.entries.at(index);
    if (std::ranges::any_of(completion.yield_percent, [](auto percent) { return percent > 0; })) {
        if (!completion.grant_yield) {
            throw std::invalid_argument("building completion requires a player yield sink");
        }
        (void)completion.economic.AdjustForGameSpeed(FromWhole(completion.definition_cost));
    }
}

void ValidateFront(const CityBuildQueue& queue, const ProductionRules& rules,
    const BuildingCompletion* completion) {
    if (!queue.entries.empty()) {
        const auto item = queue.entries.front().item;
        (void)ProgressList(queue, item.kind).at(item.index);
        if (completion && item.kind == ProductionKind::building) {
            if (rules.wonder) {
                throw std::invalid_argument("wonder creation unsupported");
            }
            ValidateCompletion(item.index, *completion);
            const auto* work = completion->work;
            if (work && !work->resources && !queue.CanIgnoreStrategicResourceRequirements() &&
                !queue.HasProductionProgress(item) &&
                std::ranges::any_of(work->costs, [&](const auto& row) {
                    return row.building == item.index && row.resource >= 0;
                })) {
                throw std::invalid_argument("building start cost requires resources");
            }
        }
    }
}

}  // namespace

std::int32_t Utilities::ComputeTurnsLeft(
    std::int32_t cost, std::int32_t progress_q8, std::int32_t rate_q8) noexcept {
    const auto remaining = Subtract(FromWhole(cost), progress_q8);
    if (rate_q8 <= 0) {
        return -1;
    }
    if (remaining <= 0) {
        return 1;
    }
    const auto turns = Divide(remaining, rate_q8) >> 8;
    const float produced = static_cast<float>(turns) * AsFloat(rate_q8);
    return turns + (produced < AsFloat(remaining));
}

std::int32_t Utilities::ComputePercentComplete(std::int32_t cost, std::int32_t progress_q8) {
    if (cost <= 0) {
        return -1;
    }
    const auto cost_q8 = FromWhole(cost);
    if (cost_q8 == 0) {
        throw std::domain_error("production cost wraps to zero in Q8");
    }
    const auto percent = Divide(Multiply(progress_q8, FromWhole(100)), cost_q8);
    return std::min(100, percent >> 8);
}

std::uint32_t CityBuildQueue::NumEntries(ProductionItem item) const noexcept {
    return static_cast<std::uint32_t>(std::ranges::count(entries, item, &BuildQueueNode::item));
}

bool CityBuildQueue::IsBuildingQueued(std::int32_t index) const noexcept {
    return NumEntries({ProductionKind::building, index}) != 0;
}

std::int32_t CityBuildQueue::GetCurrentProduction(ProductionKind kind) const noexcept {
    return !entries.empty() && entries.front().item.kind == kind ? entries.front().item.index : -1;
}

std::int32_t CityBuildQueue::GetCurrentProductionTypeModifier() const noexcept {
    return !entries.empty() && entries.front().item.kind == ProductionKind::unit
        ? entries.front().formation : -1;
}

// Linux XP2 RVA 0x284dff0
std::uint32_t CityBuildQueue::GetCurrentProductionKind() const noexcept {
    if (GetCurrentProductionBuilding() != -1) {
        return 0xd8a30267u;
    }
    if (GetCurrentProduction(ProductionKind::unit) != -1) {
        return 0x15d11e18u;
    }
    if (GetCurrentProduction(ProductionKind::district) != -1) {
        return 0x080d3734u;
    }
    return 0xffffffffu;
}

std::uint32_t CityBuildQueue::GetPreviousProductionTypeHash() const noexcept {
    return previous_type_hash;
}

std::int32_t CityBuildQueue::GetCurrentBuildProgress() const {
    if (!HasOrdinaryFront(*this)) {
        return 0;
    }
    const auto item = entries.front().item;
    return ProgressList(*this, item.kind).at(item.index);
}

// Linux XP2 RVA 0x284f800
std::int32_t CityBuildQueue::GetCurrentBuildProgressRequired(const ProductionCostQueries& costs) const {
    if (entries.empty()) {
        return 0;
    }
    const auto& front = entries.front();
    const auto index = front.item.index;
    switch (front.item.kind) {
    case ProductionKind::unit: return costs.unit(index, front.formation);
    case ProductionKind::building: return costs.building(index, -1);
    case ProductionKind::district: return costs.district(index, -1);
    case ProductionKind::project: return costs.project(index);
    }
    return 0;
}

std::int32_t CityBuildQueue::GetProgress(ProductionItem item) const {
    return ProgressList(*this, item.kind).at(item.index) >> 8;
}

bool CityBuildQueue::HasProductionProgress(ProductionItem item) const {
    const auto& list = ProgressList(*this, item.kind);
    return item.index >= 0 && static_cast<std::size_t>(item.index) < list.size()
        && list[item.index] > 0;
}

std::int32_t CityBuildQueue::GetPercentComplete(ProductionItem item, std::int32_t cost) const {
    const auto stored = ProgressList(*this, item.kind).at(item.index);
    return Utilities::ComputePercentComplete(cost, Add(stored, overflow_q8));
}

void CityBuildQueue::SetBuildingPercentComplete(
    std::int32_t index, std::int32_t cost, std::int32_t percent) {
    SetPercent(buildings_q8, index, cost, percent);
}

void CityBuildQueue::SetDistrictPercentComplete(
    std::int32_t index, std::int32_t cost, std::int32_t percent) {
    SetPercent(districts_q8, index, cost, percent);
}

void CityBuildQueue::AddDistrictBuildingModifier(std::int32_t district, std::int32_t percent) {
    district_building_modifiers.push_back({district, percent});
}

void CityBuildQueue::RemoveDistrictBuildingModifier(std::int32_t district, std::int32_t percent) {
    auto& list = district_building_modifiers;
    const auto match = std::ranges::find(list, DistrictBuildingModifier{district, percent});
    if (match != list.end()) {
        list.erase(match);
    }
}

std::int32_t CityBuildQueue::GetTotalDistrictBuildingModifier(std::int32_t district) const noexcept {
    std::int32_t total = one;
    for (const auto& entry : district_building_modifiers) {
        if (entry.district == district) {
            total = Add(total, FromPercent(entry.percent, 0.0f));
        }
    }
    return total;
}

std::int32_t CityBuildQueue::GetTurnsLeft(ProductionItem item, const ProductionRules& rules,
    std::int32_t yield_q8, std::int32_t adjustment_q8) const {
    if (item.index < 0) {
        return 0;
    }
    const auto stored = ProgressList(*this, item.kind).at(item.index);
    auto rate = yield_q8;
    switch (item.kind) {
    case ProductionKind::unit:
    case ProductionKind::building:
        rate = Multiply(rate, Add(rules.multiplier_q8, adjustment_q8));
        if (item.kind == ProductionKind::building) {
            rate = ApplyPrerequisiteDistrict(rate, rules, *this);
            rate = ApplyPlotModifiers(rate, rules, false);
        }
        break;
    case ProductionKind::district:
        rate = ApplyPlotModifiers(rate, rules, true);
        rate = Multiply(rate, rules.multiplier_q8);
        if (adjustment_q8 != 0) {
            rate = Multiply(rate, adjustment_q8);
        }
        break;
    case ProductionKind::project:
        rate = Multiply(Multiply(rate, rules.multiplier_q8), Add(one, adjustment_q8));
        break;
    }
    return Utilities::ComputeTurnsLeft(rules.cost, Add(stored, overflow_q8), rate);
}

std::int32_t CityBuildQueue::GetTurnsLeft(const ProductionRules& rules, std::int32_t yield_q8) const {
    return HasOrdinaryFront(*this) ? GetTurnsLeft(entries.front().item, rules, yield_q8) : -1;
}

// Linux XP2 RVA 0x2863e90
std::int32_t CityBuildings::GetBuildingLocation(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < entries.size() ? entries[index].location : -1;
}

// Linux XP2 RVA 0x2863f50
void CityBuildings::SetBuildingLocation(std::int32_t index, std::int32_t plot) noexcept {
    if (static_cast<std::size_t>(index) < entries.size()) {
        entries[index].location = static_cast<std::int16_t>(plot);
    }
}

// Linux XP2 RVA 0x2863e70
bool CityBuildings::HasBuilding(std::int32_t index) const noexcept {
    return GetBuildingLocation(index) >= 0;
}

// Linux XP2 RVA 0x2864b60
bool CityBuildings::IsPillaged(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < entries.size() && entries[index].pillaged;
}

// Linux XP2 RVA 0x28646f0
std::int32_t CityBuildings::GetNumBuildingsAtLocation(std::int32_t plot) const noexcept {
    return static_cast<std::int32_t>(std::ranges::count_if(entries, [plot](const auto& entry) {
        return entry.location >= 0 && entry.location == plot;
    }));
}

// Linux XP2 RVA 0x289c360
std::int32_t CityBuildings::GetEraCreated(std::int32_t index) const {
    return entries.at(index).era_created;
}

// Linux XP2 RVA 0x2864f00
void CityBuildings::SetEraCreatedToGameEra(std::int32_t index, std::int32_t game_era) {
    entries.at(index).era_created = static_cast<std::int16_t>(game_era);
}

// Linux XP2 RVA 0x2a1be80
void BuildingStats::OnBuildingConstructed(std::int32_t index, std::int32_t plot, bool constructed) {
    if (plot >= 0 && index != -1 && constructed) {
        auto& count = static_cast<std::size_t>(index) < counts.size() ? counts[index] : fallback;
        count = Add(count, 1);
    }
}

// Linux XP2 RVA 0x28bcd80
std::int32_t BuildingStats::GetNumBuildingsBuilt(std::int32_t index) const {
    return static_cast<std::size_t>(index) < counts.size() ? counts[index] : fallback;
}

// Linux XP2 RVA 0x270bb70
std::int32_t BuildQueueNode::GetBuildingType() const noexcept {
    return item.kind == ProductionKind::building ? item.index : -1;
}

// Linux XP2 RVA 0x284e3e0
std::int32_t CityBuildQueue::GetCurrentProductionBuilding() const noexcept {
    const auto* order = Front();
    return order && order->item.kind == ProductionKind::building ? order->GetBuildingType() : -1;
}

// Linux XP2 RVA 0x2705c70
bool CityBuildQueue::CanIgnoreStrategicResourceRequirements() const noexcept {
    return ignore_strategic_resources;
}

// Linux XP2 RVA 0x2428600
void CityBuildQueue::SetIgnoreStrategicResourceRequirements(bool value) noexcept {
    ignore_strategic_resources = value;
}

// Linux XP2 RVA 0x28570f0
bool CityBuildQueue::HasBuildingBeenPlaced(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < construction_plots.size() && construction_plots[index] >= 0;
}

// Linux XP2 RVA 0x285bbe0
bool CityBuildQueue::JustRemoveBuilding(std::int32_t index, const BuildingWork& work) {
    if (HasBuildingBeenPlaced(index)) {
        const auto plot = GetConstructionPlot(index);
        if (work.remove) work.remove(index, plot);
        if (!work.shutting_down && work.report) work.report(BuildingEvent::removed, index, plot, 0);
        if (work.wonder && work.wonder(plot) == index && work.clear_wonder) work.clear_wonder(plot);
    }
    SetConstructionPlot(index, -1);
    bool removed = false;
    for (std::size_t i = 0; i < entries.size();) {
        if (entries[i].item != ProductionItem{ProductionKind::building, index}) {
            ++i;
            continue;
        }
        if (i == 0) JustPopFront();
        else entries.erase(entries.begin() + i);
        if (!effects.delayed_death) {
            if (work.report) work.report(BuildingEvent::order_removed, index, -1, -1);
            if (entries.empty()) {
                if (effects.report) effects.report(QueueChange::cleared);
            } else if (effects.report_removed) {
                effects.report_removed(static_cast<std::int32_t>(i));
            }
        }
        removed = true;
        i = 0;
    }
    if (static_cast<std::size_t>(index) < buildings_q8.size()) buildings_q8[index] = 0;
    CheckProduction();
    return removed;
}

// Linux XP2 RVA 0x2852980
bool CityBuildQueue::PreCreateBuilding(std::int32_t index, std::int32_t requested_plot,
    const ProductionRules& rules, const BuildingCompletion& completion) {
    if (!completion.work || rules.wonder) return false;
    const auto& work = *completion.work;
    auto plot = work.center;
    if (rules.prerequisite_district != -1) {
        const auto plots = work.district_plots;
        if (plots.empty()) return false;
        if (requested_plot >= 0 && std::ranges::find(plots, requested_plot) == plots.end()) return false;
        plot = requested_plot < 0 ? plots.front() : requested_plot;
    }
    if (plot < 0 || static_cast<std::size_t>(index) >= construction_plots.size()) return false;
    auto conflict = -1;
    for (auto other : work.exclusive) {
        if (GetConstructionPlot(other) == plot) {
            conflict = other;
            break;
        }
    }
    if (work.religious) {
        for (auto other : work.religious_buildings) {
            if (other != index && GetConstructionPlot(other) == plot) {
                conflict = other;
                break;
            }
        }
    }
    if (conflict != -1) JustRemoveBuilding(conflict, work);
    if (conflict != -1 || GetConstructionPlot(index) == -1) {
        const bool is_new = conflict != -1 || !completion.buildings.HasBuilding(index);
        SetConstructionPlot(index, plot);
        if (work.place) work.place(index, plot, is_new);
        if (work.report) {
            work.report(is_new ? BuildingEvent::started : BuildingEvent::plot_progress, index, plot, 0);
        }
    }
    if (!work.visibility_disabled && work.revealed && work.revealed(plot) && work.report) {
        work.report(BuildingEvent::revealed, index, plot, 0);
    }
    return true;
}

// Linux XP2 RVA 0x284ff30
void CityBuildQueue::UpdateBuildingProgress(const BuildQueueNode& node, const ProductionRules& rules,
    ProgressUpdateParameters& update, const BuildingCompletion* completion) {
    if (node.item.kind != ProductionKind::building) return;
    const auto index = node.GetBuildingType();
    if (index == -1) {
        PopFront();
        return;
    }
    const bool started = buildings_q8.at(index) > 0;
    update.multiplier_q8 = ProgressMultiplier(node.item.kind, rules, *this, update.multiplier_q8);
    const auto* work = completion ? completion->work : nullptr;
    if (!started && !CanIgnoreStrategicResourceRequirements() && work) {
        for (const auto& row : work->costs) {
            if (row.building != index || row.resource < 0) continue;
            if (!work->resources) throw std::invalid_argument("building start cost requires resources");
            auto& resources = *work->resources;
            const auto delta = Subtract(0, row.amount);
            resources.ChangeReservedResourceAmount(row.resource, delta);
            resources.ChangeResourceAmount(row.resource, ResourceOwnership::Owned, delta,
                                           work->resource_effects);
            if (work->resource_effects.consume_for_building) {
                work->resource_effects.consume_for_building(row.resource, row.amount);
            }
        }
    }
    update.amount_q8 = Multiply(update.amount_q8, update.multiplier_q8);
    buildings_q8[index] = Add(buildings_q8[index], update.amount_q8);
    if (work) {
        if (!HasBuildingBeenPlaced(index)) PreCreateBuilding(index, -1, rules, *completion);
        const auto percent = GetPercentComplete({ProductionKind::building, index}, rules.cost);
        if (work->report) work->report(BuildingEvent::progress, index, -1, 0);
        const auto plot = GetConstructionPlot(index);
        if (percent < 100 && plot >= 0) {
            if (work->update) work->update(index, plot, percent);
            if (work->report) work->report(BuildingEvent::plot_progress, index, plot, percent);
        }
        update.type = work->type;
    }
    update.progress_q8 = buildings_q8[index];
}

// Linux XP2 RVA 0x2855900
std::int32_t CityBuildQueue::GetConstructionPlot(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < construction_plots.size() ? construction_plots[index] : -1;
}

// Linux XP2 RVA 0x2858710
void CityBuildQueue::SetConstructionPlot(std::int32_t index, std::int32_t plot) noexcept {
    if (static_cast<std::size_t>(index) < construction_plots.size()) {
        construction_plots[index] = static_cast<std::int16_t>(plot);
    }
}

// Linux XP2 RVA 0x2859570
bool CityBuildQueue::PostCreateBuilding(std::int32_t index, std::int32_t plot,
    const BuildingCompletion& completion) {
    if (plot < 0) {
        plot = GetConstructionPlot(index);
        if (plot < 0) {
            return false;
        }
    }
    ValidateCompletion(index, completion);
    for (std::size_t yield = 0; yield < completion.yield_percent.size(); ++yield) {
        const auto percent = completion.yield_percent[yield];
        if (percent > 0) {
            // The integer speed adjustment discards fractions before ScaleByPercentage.
            const auto cost = completion.economic.AdjustForGameSpeed(FromWhole(completion.definition_cost)) >> 8;
            const auto scaled = std::int64_t{FromWhole(cost)} * FromWhole(percent) / FromWhole(100);
            completion.grant_yield(static_cast<std::int32_t>(yield), static_cast<std::int32_t>(scaled));
        }
    }
    auto& buildings = completion.buildings;
    buildings.SetBuildingLocation(index, plot);
    buildings.SetEraCreatedToGameEra(index, completion.game_era);
    SetConstructionPlot(index, -1);
    if (completion.stats) {
        completion.stats->OnBuildingConstructed(index, buildings.GetBuildingLocation(index), true);
    }
    return true;
}

// Linux XP2 RVA 0x2858e80
bool CityBuildQueue::CheckIfBuildingFinished(const ProductionRules& rules, BuildProgressStatus& status,
    const BuildingCompletion* completion) {
    status.finished = false;
    if (entries.empty() || entries.front().item.kind != ProductionKind::building) {
        return false;
    }
    const auto index = entries.front().item.index;
    status.cost = rules.cost;
    if (static_cast<std::size_t>(index) >= buildings_q8.size()) {
        return false;
    }
    status.progress_q8 = buildings_q8[index];
    if (status.progress_q8 < FromWhole(status.cost)) {
        return false;
    }

    ValidateFront(*this, rules, completion);
    JustPopFront();
    previous_type_hash = rules.type_hash;
    if (completion) {
        auto& buildings = completion->buildings;
        if (buildings.IsPillaged(index)) {
            if (buildings.HasBuilding(index)) {
                buildings.entries[index].pillaged = false;
                SetBuildingPercentComplete(index, rules.cost, 100);
            }
            SetConstructionPlot(index, -1);
            buildings.SetEraCreatedToGameEra(index, completion->game_era);
        } else if (const auto plot = GetConstructionPlot(index); plot != -1) {
            PostCreateBuilding(index, plot, *completion);
        }
    }
    buildings_q8[index] = 0;
    status.finished = true;
    return true;
}

// Linux XP2 RVA 0x284e030
bool CityBuildQueue::AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
    std::int32_t base_q8, bool allow_overflow, const BuildingCompletion* completion) {
    ValidateFront(*this, rules, completion);
    if (entries.empty()) {
        if (allow_overflow) {
            overflow_q8 = Add(overflow_q8, base_q8);
        }
        CheckProduction();
        return false;
    }

    const auto item = entries.front().item;
    auto& progress = ProgressList(*this, item.kind).at(item.index);
    const auto cost = FromWhole(rules.cost);
    const auto remaining = std::max(0, Subtract(cost, progress));
    const auto available = Add(amount_q8, overflow_q8);
    if (item.kind == ProductionKind::building) {
        ProgressUpdateParameters update;
        update.amount_q8 = available;
        UpdateBuildingProgress(entries.front(), rules, update, completion);
    } else {
        progress = Add(progress, Multiply(available, ProgressMultiplier(item.kind, rules, *this)));
    }
    ClearOverflow();
    bool finished = false;
    if (item.kind == ProductionKind::building) {
        BuildProgressStatus status;
        finished = CheckIfBuildingFinished(rules, status, completion);
    } else if (progress >= cost) {
        finished = true;
        if (item.kind != ProductionKind::unit) {
            progress = 0;
        }
        JustPopFront();
        if (item.kind == ProductionKind::unit) {
            progress = 0;
        }
        previous_type_hash = rules.type_hash;
    }
    if (finished && allow_overflow && base_q8 >= remaining) {
        overflow_q8 = std::max(0, Subtract(std::min(base_q8, amount_q8), remaining));
    }
    DoNewFrontCheck();
    CheckProduction();
    return finished;
}

// Linux XP2 RVA 0x284e390
bool CityBuildQueue::AddProgress(const ProductionRules& rules, std::int32_t amount_q8,
    const BuildingCompletion* completion) {
    return AddProgress(rules, amount_q8, amount_q8, true, completion);
}

// Linux XP2 RVA 0x2850fd0
bool CityBuildQueue::FinishProgress(const ProductionRules& rules, const BuildingCompletion* completion) {
    if (entries.empty()) {
        return false;
    }
    return AddProgress(rules, Subtract(FromWhole(rules.cost), GetCurrentBuildProgress()), completion);
}

// Linux XP2 RVA 0x2850f40
bool CityBuildQueue::AddSalvageProgress(const ProductionRules& rules, std::int32_t amount_q8,
    ProductionOwnerTurn owner_turn, const BuildingCompletion* completion) {
    if (owner_turn == ProductionOwnerTurn::active) {
        return AddProgress(rules, amount_q8, completion);
    }
    if (owner_turn == ProductionOwnerTurn::inactive) {
        salvage_q8 = Add(salvage_q8, amount_q8);
    }
    return false;
}

// Linux XP2 RVA 0x284dea0
bool CityBuildQueue::DoBuilds(const ProductionRules& rules, const BuildYields& yields,
    const BuildingCompletion* completion) {
    const auto selected = yields.calculate(GetCurrentProductionKind());
    const auto generic = yields.calculate(0);
    yields.clear_project();
    return AddProgress(rules, selected.Value(), generic.Value(), true, completion);
}

// Linux XP2 RVA 0x285e1b0
bool CityBuildQueue::DoTurnActivate(const ProductionRules& rules, const BuildYields& yields,
    const BuildingCompletion* completion) {
    ValidateFront(*this, rules, completion);
    if (!yields.calculate || !yields.clear_project) {
        throw std::invalid_argument("missing production yield binding");
    }
    overflow_q8 = Add(overflow_q8, salvage_q8);
    salvage_q8 = 0;
    return DoBuilds(rules, yields, completion);
}

// Linux XP2 RVA 0x285e1b0
bool CityBuildQueue::DoTurnActivate(
    const ProductionRules& rules, std::int32_t yield_q8, std::int32_t base_q8,
    const BuildingCompletion* completion) {
    // Resolved inputs have no pending project state.
    return DoTurnActivate(rules, BuildYields{[=](std::uint32_t kind) {
        return GameAttribute{{kind ? yield_q8 : base_q8}};
    }, [] {}}, completion);
}

// Linux XP2 RVA 0x285e970
std::uint32_t CityBuildQueue::GetSize() const noexcept {
    return static_cast<std::uint32_t>(entries.size());
}

// Linux XP2 RVA 0x285e980
const BuildQueueNode* CityBuildQueue::GetAt(std::uint32_t index) const noexcept {
    return index < GetSize() ? &entries[index] : nullptr;
}

// Linux XP2 RVA 0x284dc50
void CityBuildQueue::OnRemoveFrontEntry() {
    const auto* front = Front();
    if (!front || pending_front || front->item.index == -1) return;
    switch (front->item.kind) {
    case ProductionKind::unit:
    case ProductionKind::building:
    case ProductionKind::project:
        if (!HasProductionProgress(front->item) && effects.release_reservation) {
            effects.release_reservation(*front);
        }
        break;
    default: break;
    }
}

// Linux XP2 RVA 0x284db80
void CityBuildQueue::JustPopFront() {
    OnRemoveFrontEntry();
    if (!entries.empty()) entries.erase(entries.begin());
    if (!entries.empty()) pending_front = true;
}

// Linux XP2 RVA 0x284db60
void CityBuildQueue::PopFront() {
    JustPopFront();
    DoNewFrontCheck();
}

// Linux XP2 RVA 0x284dcd0
bool CityBuildQueue::OnNewFrontEntry() {
    if (!GetSize()) return false;
    const auto kind = static_cast<std::size_t>(Front()->item.kind);
    const bool changed = kind < effects.new_front.size() && effects.new_front[kind]
                      && effects.new_front[kind]();
    return DoNewFrontCheck() || changed;
}

// Linux XP2 RVA 0x284dbc0
bool CityBuildQueue::DoNewFrontCheck() {
    if (!pending_front || effects.uninitializing) return false;
    pending_front = false;
    if (!GetSize() || !OnNewFrontEntry()) return false;
    if (effects.report) effects.report(QueueChange::new_front);
    return true;
}

// Linux XP2 RVA 0x284de20
void CityBuildQueue::Clear() {
    OnRemoveFrontEntry();
    if (!GetSize()) return;
    entries.clear();
    if (effects.report) effects.report(QueueChange::cleared);
}

// Linux XP2 RVA 0x284f6e0
void CityBuildQueue::CheckProduction() {
    if (!effects.delayed_death && !Front() && effects.choose_production) {
        effects.choose_production();
    }
}

// Linux XP2 RVA 0x1fe5090
const BuildQueueNode* CityBuildQueue::Front() const noexcept {
    return entries.empty() ? nullptr : &entries.front();
}

// Linux XP2 RVA 0x1fe48a0
BuildQueueNode* CityBuildQueue::Front() noexcept {
    return entries.empty() ? nullptr : &entries.front();
}

// Linux XP2 RVA 0x2850fc0
// Linux XP2 RVA 0x2850fc0
void CityBuildQueue::ClearOverflow() noexcept {
    overflow_q8 = 0;
}

}  // namespace c6

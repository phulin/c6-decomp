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
    if (kind == ProductionKind::district) {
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

template <typename Completion>
void GrantCompletionYields(std::int32_t definition_cost, const Completion& completion) {
    for (std::size_t yield = 0; yield < completion.yield_percent.size(); ++yield) {
        const auto percent = completion.yield_percent[yield];
        if (percent > 0) {
            if (!completion.grant_yield) throw std::invalid_argument("missing completion yield sink");
            // The integer speed adjustment discards fractions before ScaleByPercentage.
            const auto cost = completion.economic.AdjustForGameSpeed(FromWhole(definition_cost)) >> 8;
            const auto scaled = std::int64_t{FromWhole(cost)} * FromWhole(percent) / FromWhole(100);
            completion.grant_yield(static_cast<std::int32_t>(yield), static_cast<std::int32_t>(scaled));
        }
    }
}

PlayerResources& UnitResources(const UnitTraining& training) {
    if (!training.resources) throw std::invalid_argument("unit start cost requires resources");
    return *training.resources;
}

void ChargeForUnit(const CityBuildQueue& queue, std::int32_t index, std::int32_t formation) {
    const auto* training = queue.effects.units;
    if (!training || !training->major || queue.CanIgnoreStrategicResourceRequirements() ||
        static_cast<std::size_t>(index) >= training->definitions.size()) return;
    const auto resource = training->definitions[index].strategic_resource;
    if (resource < 0) return;
    auto& resources = UnitResources(*training);
    const auto amount = queue.GetUnitResourceCost(index, formation);
    const auto delta = Subtract(0, amount);
    resources.ChangeReservedResourceAmount(resource, delta);
    resources.ChangeResourceAmount(resource, ResourceOwnership::Owned, delta, training->resource_effects);
    if (training->consume_for_unit) training->consume_for_unit(resource, amount);
}

template <typename Completion>
void ValidateGrants(std::int32_t cost, const Completion& completion) {
    if (std::ranges::any_of(completion.yield_percent, [](auto percent) { return percent > 0; })) {
        if (!completion.grant_yield) throw std::invalid_argument("missing completion yield sink");
        (void)completion.economic.AdjustForGameSpeed(FromWhole(cost));
    }
}

void ValidateCompletion(std::int32_t index, const BuildingCompletion& completion) {
    (void)completion.buildings.entries.at(index);
    ValidateGrants(completion.definition_cost, completion);
}

void ValidateFront(const CityBuildQueue& queue, const ProductionRules& rules,
    const BuildingCompletion* completion) {
    if (!queue.entries.empty()) {
        const auto item = queue.entries.front().item;
        (void)ProgressList(queue, item.kind).at(item.index);
        if (const auto* training = queue.effects.units; training && item.kind == ProductionKind::unit) {
            (void)queue.unit_modifiers.at(item.index);
            (void)training->player.entries.at(item.index);
            if (static_cast<std::size_t>(item.index) < training->definitions.size()) {
                const auto& definition = training->definitions[item.index];
                if (definition.formation_class && *definition.formation_class != 2) {
                    ValidateGrants(definition.cost, *training);
                }
                if (definition.strategic_resource >= 0 && training->major &&
                    !queue.CanIgnoreStrategicResourceRequirements() && !queue.HasProductionProgress(item)) {
                    (void)UnitResources(*training);
                }
            }
        }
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

// Linux XP2 RVA 0x2854e80 (unit), 0x2854f50 (building), 0x2855160 (district), 0x28552f0 (project)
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
        rate = Multiply(rate, Add(item.kind == ProductionKind::unit && effects.units
            ? GetUnitProductionMultiplier(item.index) : rules.multiplier_q8, adjustment_q8));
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

// Linux XP2 RVA 0x21c1290
std::int32_t PlayerUnitProduction::GetUnitProductionMultiplier(std::int32_t index) const {
    return entries.at(index).multiplier_q8;
}

// Linux XP2 RVA 0x21c12c0
std::int32_t PlayerUnitProduction::GetExtraUnitCopy(std::int32_t index) const {
    return entries.at(index).extra_copies;
}

// Linux XP2 RVA 0x2ba5b10
std::int32_t PlayerUnitProduction::GetResourceCost(std::int32_t index, std::int32_t formation,
    bool has_definition) const {
    const auto base = entries.at(index).resource_cost;
    if (!has_definition) return base;
    if (formation == 1) return Add(base, base);
    if (formation == 2) return Add(base, Add(base, base));
    return base;
}

// Linux XP2 RVA 0x2ba5b60
std::int32_t PlayerUnitProduction::RecomputeResourceCost(std::int32_t index,
    const TrainingDefinition& definition, const Economic& economic) {
    std::int32_t cost = 0;
    if (definition.strategic_resource >= 0 && definition.resource_cost) {
        const auto base = *definition.resource_cost;
        cost = economic.AdjustForGameSpeed(FromWhole(base)) >> 8;
        if (base > 0) cost = std::max(1, cost);
    }
    entries.at(index).resource_cost = cost;
    return cost;
}

// Linux XP2 RVA 0x241ff60
void CityBuildQueue::ChangeProductionModifier(std::int32_t index, std::int32_t percent) {
    auto& modifier = unit_modifiers.at(index).production_q8;
    modifier = Add(modifier, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2420040
void CityBuildQueue::ChangeCorpsArmiesProductionDiscount(std::int32_t index, std::int32_t percent) {
    auto& discount = unit_modifiers.at(index).formation_discount_q8;
    discount = Add(discount, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242b4a0
void CityBuildQueue::ChangeStrategicResourceRequirementModifier(std::int32_t percent) noexcept {
    strategic_resource_modifier_q8 = Add(strategic_resource_modifier_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x28588b0
void CityBuildQueue::ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) noexcept {
    if (static_cast<std::size_t>(index) < unit_modifiers.size()) {
        auto& copies = unit_modifiers[index].extra_copies;
        copies = Add(copies, delta);
    }
}

// Linux XP2 RVA 0x2858990
std::int32_t CityBuildQueue::GetExtraUnitCopy(std::int32_t index) const {
    if (static_cast<std::size_t>(index) >= unit_modifiers.size()) return 0;
    const auto owner = effects.units ? effects.units->player.GetExtraUnitCopy(index) : 0;
    return Add(owner, unit_modifiers[index].extra_copies);
}

// Linux XP2 RVA 0x2852450
std::int32_t CityBuildQueue::GetUnitProductionMultiplier(std::int32_t index) const {
    const auto owner = effects.units ? effects.units->player.GetUnitProductionMultiplier(index) : one;
    return Add(owner, unit_modifiers.at(index).production_q8);
}

// Linux XP2 RVA 0x28524c0
std::int32_t CityBuildQueue::GetUnitResourceCost(std::int32_t index, std::int32_t formation) const {
    const auto* training = effects.units;
    if (!training || static_cast<std::size_t>(index) >= training->definitions.size() ||
        training->definitions[index].strategic_resource < 0) return 0;
    auto cost = training->player.GetResourceCost(index, formation);
    if (formation == 1 || formation == 2) {
        const auto discount = unit_modifiers.at(index).formation_discount_q8;
        cost = Subtract(cost, Multiply(discount, FromWhole(cost)) >> 8);
    }
    const auto reduction = Multiply(strategic_resource_modifier_q8, FromWhole(cost));
    // FixedPointT::Round adds fraction bit 7 to the arithmetic whole part.
    return std::max(1, Subtract(cost, (reduction >> 8) + ((reduction >> 7) & 1)));
}

// Partial. Non-unit reservation removal remains a supplied queue hook.
// Linux XP2 RVA 0x285a1a0
void CityBuildQueue::RemoveReservedResources(const BuildQueueNode* node) {
    if (!node) return;
    const auto* training = effects.units;
    if (node->item.kind != ProductionKind::unit || !training) {
        if (effects.release_reservation) effects.release_reservation(*node);
        return;
    }
    const auto index = node->item.index;
    if (!training->major || HasProductionProgress(node->item) ||
        static_cast<std::size_t>(index) >= training->definitions.size()) return;
    const auto resource = training->definitions[index].strategic_resource;
    if (resource < 0) return;
    const auto amount = GetUnitResourceCost(index, node->formation);
    UnitResources(*training).ChangeReservedResourceAmount(resource, Subtract(0, amount));
}

// Linux XP2 RVA 0x2bf4190
bool UnitTraining::HasPrerequisites(const TrainingDefinition& definition) const {
    return (definition.technology < 0 || (has_tech && has_tech(definition.technology))) &&
           (definition.civic < 0 || (has_civic && has_civic(definition.civic)));
}

// Linux XP2 RVA 0x2bf4100
std::int32_t UnitTraining::GetNextUpgrade(const TrainingDefinition& definition) const {
    for (const auto target : definition.upgrades) {
        if (target == -1) continue;
        const auto replacement = build_unit ? build_unit(target) : -1;
        return replacement == -1 ? target : replacement;
    }
    return -1;
}

// Linux XP2 RVA 0x2bf52e0
std::int32_t UnitTraining::GetNextUpgrade(std::int32_t index) const {
    if (static_cast<std::size_t>(index) >= definitions.size()) return -1;
    return GetNextUpgrade(definitions[index]);
}

// Linux XP2 RVA 0x2bf4200
bool UnitTraining::CheckForUnitUpgradeCycle(const TrainingDefinition& definition) const {
    auto slow = GetNextUpgrade(definition);
    auto fast = GetNextUpgrade(slow);
    while (slow != -1 && fast != -1) {
        if (slow == fast) return true;
        slow = GetNextUpgrade(slow);
        fast = GetNextUpgrade(GetNextUpgrade(fast));
    }
    return false;
}

// Linux XP2 RVA 0x2bf4080
std::int32_t UnitTraining::GetAvailableUpgrade(const TrainingDefinition& definition) const {
    const auto next = GetNextUpgrade(definition);
    if (static_cast<std::size_t>(next) >= definitions.size()) return -1;
    const auto& candidate = definitions[next];
    if (!HasPrerequisites(candidate)) return -1;
    if (CheckForUnitUpgradeCycle(candidate)) return next;
    const auto further = GetAvailableUpgrade(candidate);
    return further == -1 ? next : further;
}

// Partial. The two training calls use false preview and no failure report.
// Remaining legality checks are supplied by the owner and world.
// Linux XP2 RVA 0x2851040
bool CityBuildQueue::CanTrain(std::int32_t index, std::int32_t formation, bool queued) const {
    const auto* training = effects.units;
    if (!training || effects.delayed_death ||
        static_cast<std::size_t>(index) >= training->definitions.size()) return false;
    const auto& definition = training->definitions[index];
    if (definition.major_only && !training->major) return false;
    if (!training->HasPrerequisites(definition)) return false;
    if (training->requirements && !training->requirements(index, formation, queued)) return false;
    auto minimum = definition.prerequisite_population;
    if (definition.population_cost && *definition.population_cost >= minimum) {
        minimum = Add(*definition.population_cost, 1);
    }
    if (training->city && training->city->GetPopulation() < minimum) return false;
    const auto resource = definition.strategic_resource;
    if (!queued && training->major && resource >= 0 && !CanIgnoreStrategicResourceRequirements() &&
        !HasProductionProgress({ProductionKind::unit, index})) {
        const auto cost = GetUnitResourceCost(index, formation);
        const auto owned = UnitResources(*training).GetResourceAmount(resource, ResourceOwnership::Owned, true);
        if (Subtract(cost, owned) > 0) return false;
    }
    return true;
}

// Linux XP2 RVA 0x285abd0
bool CityBuildQueue::OnNewFrontUnit() {
    const auto* training = effects.units;
    if (!training || !Front() || Front()->item.kind != ProductionKind::unit) return false;
    const auto [item, formation] = *Front();
    const auto index = item.index;
    bool accepted = static_cast<std::size_t>(index) < training->definitions.size();
    if (accepted) {
        const auto resource = training->definitions[index].strategic_resource;
        if (!CanTrain(index, formation, true)) {
            JustPopFront();
            accepted = false;
        } else if (resource >= 0 && !HasProductionProgress(item)) {
            auto& resources = UnitResources(*training);
            const auto amount = GetUnitResourceCost(index, formation);
            if (resources.GetResourceAmount(resource, ResourceOwnership::Owned, true) < amount) {
                // This rejection uses the underlying queue, bypassing reservation release.
                entries.erase(entries.begin());
                if (!entries.empty()) pending_front = true;
                accepted = false;
            } else {
                resources.ChangeReservedResourceAmount(resource, amount);
            }
        }
    }
    if (training->report) training->report(UnitProductionEvent::front, index, formation);
    return accepted;
}

// Partial. Only insertion mode 2, used by UpdateUnitProgress.
// Linux XP2 RVA 0x285a7c0
bool CityBuildQueue::AddFrontOrder(BuildQueueNode node) {
    if (entries.empty()) previous_type_hash = 0;
    entries.insert(entries.begin(), node);
    pending_front = true;
    return DoNewFrontCheck();
}

// Linux XP2 RVA 0x284f8c0
void CityBuildQueue::UpdateUnitProgress(const BuildQueueNode& node, const ProductionRules& rules,
    ProgressUpdateParameters& update) {
    if (node.item.kind != ProductionKind::unit) return;
    const auto [item, formation] = node;
    const auto index = item.index;
    if (index == -1) {
        PopFront();
        return;
    }
    const auto* training = effects.units;
    const bool started = units_q8.at(index) > 0;
    const bool upgrade = training && !CanTrain(index, formation, true);
    auto target = index;
    if (upgrade) {
        target = static_cast<std::size_t>(index) < training->definitions.size()
            ? training->GetAvailableUpgrade(training->definitions[index]) : -1;
        if (target == -1) {
            PopFront();
            return;
        }
        (void)units_q8.at(target);
    }
    const auto stored = units_q8[index];
    const auto multiplier = training ? GetUnitProductionMultiplier(target) : rules.multiplier_q8;
    const auto government = FromPercent(Add(rules.government_percent, rules.unit_percent), 1.0f);
    update.multiplier_q8 = Multiply(update.multiplier_q8, Multiply(multiplier, government));
    if (!upgrade && !started) ChargeForUnit(*this, index, formation);
    update.amount_q8 = Multiply(update.amount_q8, update.multiplier_q8);
    if (upgrade) {
        const auto transferred = Add(stored, update.amount_q8);
        if (!CanTrain(target, 0, false)) return;
        PopFront();
        // XP2 ignores the result of Add and overwrites the destination even
        // when the second queued training check removed the replacement.
        AddFrontOrder({{ProductionKind::unit, target}, formation});
        units_q8[target] = transferred;
        units_q8[index] = Subtract(units_q8[index], transferred);
        if (transferred > 0) ChargeForUnit(*this, target, formation);
    } else {
        units_q8[index] = Add(units_q8[index], update.amount_q8);
    }
    if (training && static_cast<std::size_t>(target) < training->definitions.size()) {
        update.type = training->definitions[target].type;
    }
    update.progress_q8 = units_q8[target];
    if (training && training->report) training->report(UnitProductionEvent::progress, target, formation);
}

// Linux XP2 RVA 0x2858a00
bool CityBuildQueue::CheckIfUnitFinished(const ProductionRules& rules, BuildProgressStatus& status) {
    status.finished = false;
    if (!Front() || Front()->item.kind != ProductionKind::unit) return false;
    const auto index = Front()->item.index;
    status.cost = rules.cost;
    const auto* training = effects.units;
    if (static_cast<std::size_t>(index) >= units_q8.size() ||
        (training && static_cast<std::size_t>(index) >= training->definitions.size())) return false;
    status.progress_q8 = units_q8[index];
    if (status.progress_q8 < FromWhole(status.cost)) return false;

    const auto formation = Front()->formation == -1 ? 0 : Front()->formation;
    if (training) {
        const auto& definition = training->definitions[index];
        // Each creation may change the number of extra copies.
        for (std::int64_t copy = 0; copy <= GetExtraUnitCopy(index); ++copy) {
            if (definition.formation_class && *definition.formation_class != 2) {
                GrantCompletionYields(definition.cost, *training);
            }
            if (training->create_unit) {
                const auto id = training->create_unit(index, formation);
                if (id && training->city) {
                    if (training->game_signal) training->game_signal(*id);
                    if (training->player_signal) training->player_signal(*id);
                }
            }
        }
        if (auto* city = training->city) {
            if (definition.population_cost && training->settler_consume_pop) {
                const auto cost = std::min(*definition.population_cost, Subtract(city->GetPopulation(), 1));
                city->ChangePopulation(Subtract(0, cost), training->population_effects);
            }
            const auto delta = static_cast<std::size_t>(index) < training->population_unit_created.size()
                ? training->population_unit_created[index] : 0;
            if (Add(city->GetPopulation(), delta) >= 2) {
                city->ChangePopulation(delta, training->population_effects);
            }
        }
    }
    JustPopFront();
    units_q8[index] = 0;
    previous_type_hash = rules.type_hash;
    if (training && training->report) training->report(UnitProductionEvent::finished, index, formation);
    status.finished = true;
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
    GrantCompletionYields(completion.definition_cost, completion);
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

// Linux XP2 RVA 0x2850eb0
bool CityBuildQueue::CheckIfBuildFinished(const ProductionRules& rules, BuildProgressStatus& status,
    const BuildingCompletion* completion) {
    if (!Front()) return false;
    const auto item = Front()->item;
    switch (item.kind) {
    case ProductionKind::unit: return CheckIfUnitFinished(rules, status);
    case ProductionKind::building: return CheckIfBuildingFinished(rules, status, completion);
    case ProductionKind::district:
    case ProductionKind::project: {
        // Partial. Ordinary accounting for these two kinds only.
        auto& progress = ProgressList(*this, item.kind).at(item.index);
        status.cost = rules.cost;
        status.progress_q8 = progress;
        status.finished = progress >= FromWhole(status.cost);
        if (status.finished) {
            progress = 0;
            JustPopFront();
            previous_type_hash = rules.type_hash;
        }
        return status.finished;
    }
    }
    return false;
}

// Partial. Building legality and special district and project effects remain external.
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

    const auto front = *Front();
    const auto item = front.item;
    const auto remaining = std::max(0, Subtract(FromWhole(rules.cost), GetCurrentBuildProgress()));
    ProgressUpdateParameters update;
    update.amount_q8 = Add(amount_q8, overflow_q8);
    if (item.kind == ProductionKind::unit) {
        UpdateUnitProgress(front, rules, update);
    } else if (item.kind == ProductionKind::building) {
        UpdateBuildingProgress(front, rules, update, completion);
    } else {
        auto& progress = ProgressList(*this, item.kind).at(item.index);
        progress = Add(progress, Multiply(update.amount_q8, ProgressMultiplier(item.kind, rules, *this)));
    }
    ClearOverflow();
    BuildProgressStatus status;
    auto current = rules;
    if (Front() && *Front() != front) {
        if (!effects.units || !effects.units->rules_for) {
            throw std::invalid_argument("missing cost and hash for replacement order");
        }
        current = effects.units->rules_for(*Front());
    }
    const bool finished = CheckIfBuildFinished(current, status, completion);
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
        if (!HasProductionProgress(front->item)) RemoveReservedResources(front);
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
    const bool changed = effects.units && Front()->item.kind == ProductionKind::unit
        ? OnNewFrontUnit()
        : kind < effects.new_front.size() && effects.new_front[kind] && effects.new_front[kind]();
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
void CityBuildQueue::ClearOverflow() noexcept {
    overflow_q8 = 0;
}

}  // namespace c6

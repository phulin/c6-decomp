#include "c6/utilities.hpp"
#include "c6/starting_grants.hpp"
#include "c6/production.hpp"
#include "c6/project_definitions.hpp"
#include "c6/civics.hpp"
#include "c6/research.hpp"
#include "c6/definition/definition_building.hpp"
#include "c6/definition/definition_district.hpp"
#include "c6/definition/definition_project_prereq.hpp"
#include "c6/definition/definition_project_yield_conversion.hpp"
#include "c6/definition/definition_yield.hpp"
#include "c6/score.hpp"
#include "c6/game_stats.hpp"
#include "c6/stats.hpp"
#include "c6/player_events.hpp"
#include "c6/city_yield.hpp"
#include "c6/city_transfer.hpp"
#include "c6/wonders.hpp"
#include "c6/district_placement.hpp"
#include "c6/harvest.hpp"
#include "c6/turn.hpp"
#include "c6/training.hpp"
#include "c6/found_city.hpp"
#include "c6/espionage.hpp"
#include "c6/relics.hpp"
#include "c6/trade.hpp"
#include "c6/climate.hpp"
#include "c6/terrain.hpp"
#include "c6/map_instance.hpp"
#include "c6/fallout.hpp"
#include "c6/pillage.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x2863580
CityBuildings CityBuildings::Construct() noexcept { return {}; }

// Linux XP2 RVA 0x2ae03e0
PlayerDistrictProduction PlayerDistrictProduction::Construct(initialization::Player* player) {
    PlayerDistrictProduction result{};
    result.owner = player;
    return result;
}

// Linux XP2 RVA 0x28218d0
std::string BuildParameters::toString(const TypeName& name) const {
    std::string result;
    result.reserve(256);
    const auto append = [&](ProductionKind kind, const char* label) {
        const auto id = Type(kind);
        result += label;
        result += std::to_string(id) + " (" + name(kind, id) + ")";
    };
    append(ProductionKind::unit, "unit type: ");
    append(ProductionKind::district, ", district type: ");
    append(ProductionKind::building, ", building type: ");
    append(ProductionKind::project, ", project type: ");
    result += ", mil-formation type: " + std::to_string(formation);
    result += ", uiModifiers: " + std::to_string(modifiers);
    return result;
}

// Linux XP2 RVA 0x284d210
std::string BuildQueueNode::toString(const TypeName& name) const {
    BuildParameters parameters;
    static_cast<BuildQueueNode&>(parameters) = *this;
    const auto details = parameters.toString(name);
    return "production type: " + std::to_string(static_cast<std::int32_t>(item.kind)) +
        ", flags: " + std::to_string(flags) + details;
}

// Linux XP2 RVA 0x2d4c7f0
void ProductionDiagnostics::AddString(std::uint32_t key, ProductionDiagnostic message) {
    auto* messages = std::get_if<Messages>(&values[key]);
    if (!messages) return;
    if (to_utf8) message.utf8 = to_utf8(message);
    messages->push_back(std::move(message));
}

namespace {
bool Reject(ProductionDiagnostics* diagnostics, const char* key, std::vector<std::int32_t> arguments = {}) {
    if (diagnostics) diagnostics->AddString(ProductionDiagnostics::failure, {key, std::move(arguments)});
    return false;
}

constexpr std::int32_t one = 256;

// Widen first, then keep the low 32 bits of each Q8 operation.
std::int32_t Add(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} + b);
}

std::int32_t Subtract(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} - b);
}

bool Shortage(ProductionDiagnostics* diagnostics, const char* partial, const char* full,
    std::int32_t resource, std::int32_t amount, std::int32_t owned) {
    return Reject(diagnostics, owned > 0 ? partial : full,
        {owned > 0 ? Subtract(amount, owned) : amount, resource});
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
    if (queue.IsEmpty()) {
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

wonders::Construction* WonderFor(const CityBuildQueue& queue, std::int32_t index) {
    const auto* production = queue.effects.buildings;
    if (!production || !production->wonders || static_cast<std::size_t>(index) >= production->definitions.size() ||
        !production->definitions[index].rules.wonder) return nullptr;
    return production->wonders;
}

ProductionRules BuildingModifiers(const CityBuildQueue& queue, std::int32_t index, ProductionRules rules) {
    if (!queue.building_multipliers_q8.empty())
        rules.multiplier_q8 = queue.GetBuildingProductionMultiplier(index);
    if (rules.wonder) {
        if (queue.effects.buildings || queue.wonder_q8 != one) rules.wonder_q8 = queue.wonder_q8;
        if (WonderFor(queue, index)) {
            rules.river_q8 = queue.IsConstructionPlotRiver(index) ? queue.river_wonder_q8 : one;
            rules.natural_wonder_q8 = queue.IsConstructionPlotValidAdjacentNaturalWonder(index);
        }
    } else {
        if (queue.effects.buildings || queue.GetBuildingNonWonderProductionModifier() != one)
            rules.non_wonder_q8 = queue.GetBuildingNonWonderProductionModifier();
        if (queue.effects.districts)
            rules.adjacent_city_river_q8 = queue.GetAdjacentCityRiverBuildingProductionMultiplierCalculated(index);
    }
    return rules;
}

// Building updates combine the modifiers before scaling production.
std::int32_t BuildingProgressMultiplier(const ProductionRules& rules, const CityBuildQueue& queue,
    std::int32_t initial_q8) {
    auto government = FromPercent(rules.government_percent, 1.0f);
    if (rules.wonder) government = Add(government, FromPercent(rules.wonder_percent, 0.0f));
    const auto plot = ApplyPlotModifiers(initial_q8, rules, false);
    const auto combined = Multiply(plot, Multiply(government, rules.multiplier_q8));
    return ApplyPrerequisiteDistrict(combined, rules, queue);
}

template <typename Completion>
std::span<const std::int32_t> CompletionRates(const Completion& completion) {
    return completion.yield_percent;
}

std::span<const std::int32_t> CompletionRates(const UnitTraining& training) {
    return training.completion_yields ? std::span{training.completion_yields->units} : training.yield_percent;
}

std::span<const std::int32_t> CompletionRates(const BuildingCompletion& completion) {
    return completion.completion_yields ? std::span{completion.completion_yields->buildings} : completion.yield_percent;
}

std::int32_t CompletionPercent(const UnitTraining& training, std::int32_t yield) {
    return training.GetYieldPerUnitComplete(yield);
}

template <typename Completion>
std::int32_t CompletionPercent(const Completion& completion, std::int32_t yield) {
    return completion.yield_percent[yield];
}

std::int32_t CompletionPercent(const BuildingCompletion& completion, std::int32_t yield) {
    return completion.GetYieldPerBuildingComplete(yield);
}

template <typename Completion>
void GrantCompletionYields(std::int32_t definition_cost, const Completion& completion) {
    for (std::size_t yield = 0; yield < CompletionRates(completion).size(); ++yield) {
        const auto percent = CompletionPercent(completion, static_cast<std::int32_t>(yield));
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
    if (std::ranges::any_of(CompletionRates(completion), [](auto percent) { return percent > 0; })) {
        if (!completion.grant_yield) throw std::invalid_argument("missing completion yield sink");
        (void)completion.economic.AdjustForGameSpeed(FromWhole(cost));
    }
}

struct WonderGrants {
    const Economic& economic;
    const std::vector<std::int32_t>& yield_percent;
    const decltype(BuildingCompletion::grant_yield)& grant_yield;
};

void ValidateCompletion(std::int32_t index, const BuildingCompletion& completion,
    const wonders::Construction* wonder) {
    (void)completion.buildings.entries.at(index);
    if (wonder) {
        ValidateGrants(completion.definition_cost,
            WonderGrants{completion.economic, wonder->yield_percent, completion.grant_yield});
    } else {
        ValidateGrants(completion.definition_cost, completion);
    }
}

// Initialized definitions take precedence over the compact fixture inputs.
std::int32_t ReferenceIndex(const auto* reference, std::int32_t fallback) {
    return reference ? static_cast<std::int32_t>(reference->GetCollectionIndex()) : fallback;
}

void ForProjectConversions(const ProjectDefinition& def, auto visit) {
    const auto& conversions = def.GetYieldConversionsCollectionReference().m_Items;
    if (conversions.empty()) {
        for (const auto& row : def.conversions) visit(row);
        return;
    }
    for (const auto* row : conversions) {
        if (!row) continue;
        visit(ProjectConversion{ReferenceIndex(row->GetYieldReference(), -1), row->GetPercentOfProductionRate()});
    }
}

void ValidateFront(const CityBuildQueue& queue, const ProductionRules& rules,
    const BuildingCompletion* completion) {
    if (!queue.IsEmpty()) {
        const auto item = queue.entries.front().item;
        (void)ProgressList(queue, item.kind).at(item.index);
        if (item.kind == ProductionKind::building && !queue.building_multipliers_q8.empty())
            (void)queue.building_multipliers_q8.at(item.index);
        if (const auto* work = queue.effects.districts; work && item.kind == ProductionKind::district) {
            (void)queue.district_multipliers_q8.at(item.index);
            if (static_cast<std::size_t>(item.index) >= work->player.definitions.size())
                throw std::out_of_range("district definition");
        }
        if (const auto* work = queue.effects.projects; work && item.kind == ProductionKind::project &&
            static_cast<std::size_t>(item.index) < work->definitions.size()) {
            (void)queue.project_multipliers_q8.at(item.index);
            const auto& def = work->definitions[item.index];
            if (def.create_building != -1 && !queue.building_multipliers_q8.empty())
                (void)queue.building_multipliers_q8.at(def.create_building);
            ForProjectConversions(def, [&](const ProjectConversion& row) {
                if (row.yield == -1) return;
                if (!work->yields) throw std::invalid_argument("missing city project yields");
                (void)work->yields->effects.at(row.yield);
            });
        }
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
            const auto* wonder = WonderFor(queue, item.index);
            if (!completion->buildings.IsPillaged(item.index)) {
                if (rules.wonder && !wonder) throw std::invalid_argument("missing wonder construction");
                ValidateCompletion(item.index, *completion, wonder);
            }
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

// Linux XP2 RVA 0x284cc90
void CityBuildQueue::Reset(ProductionCatalogSizes sizes) {
    buildings_q8.assign(sizes.buildings, 0);
    construction_plots.assign(sizes.buildings, -1);
    units_q8.assign(sizes.units, 0);
    districts_q8.assign(sizes.districts, 0);
    projects_q8.assign(sizes.projects, 0);
    zoning_plots.assign(sizes.districts, -1);
    building_multipliers_q8.assign(sizes.buildings, one);
    // The combined unit row holds production, extra copies and formation discount.
    unit_modifiers.assign(sizes.units, {});
    district_multipliers_q8.assign(sizes.districts, one);
    project_multipliers_q8.assign(sizes.projects, one);
    valid_district_features.clear();
    valid_wonder_features.assign(sizes.features, false);
    entries.clear();
    overflow_q8 = salvage_q8 = 0;
    wonder_q8 = river_wonder_q8 = river_district_q8 = one;
    building_q8 = non_wonder_q8 = city_unit_q8 = district_q8 = one;
    adjacent_city_river_building_q8 = adjacent_city_river_district_q8 = one;
    district_feature_multipliers_q8.assign(sizes.features, one);
    wonder_feature_multipliers_q8.assign(sizes.features, one);
    previous_type_hash = 0;
    pending_front = ignore_strategic_resources = false;
    strategic_resource_modifier_q8 = 0;
    district_building_modifiers.clear();
}

// Linux XP2 RVA 0x284d8a0
void CityBuildQueue::Initialize(found_city::Record& city, PurchaseYield yield, ProductionCatalogSizes sizes) {
    parent = &city;
    production_yield = yield;
    Reset(sizes);
}

// Linux XP2 RVA 0x285f450
const found_city::Record& CityBuildQueue::GetCity() const {
    if (!parent) throw std::logic_error("Build queue requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x285f510
found_city::Record& CityBuildQueue::EditCity() {
    if (!parent) throw std::logic_error("Build queue requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x284de90
void CityBuildQueue::DoFoundCity() {}

// Linux XP2 RVA 0x28606e0
ProductionKind BuildQueueNode::GetOrderType() const noexcept {
    return item.kind;
}

// Linux XP2 RVA 0x284ddd0
void CityBuildQueue::CopyFromOperationNode(BuildQueueNode& node, const BuildOperation& operation) {
    const auto* parameters = CityBuildOperation::GetParameters(operation);
    if (!parameters) throw std::invalid_argument("missing build parameters");
    // Operation subtype is represented by the active kind in our decoded block.
    const auto flags = node.flags;
    node = *parameters;
    node.flags = flags;
}

// Linux XP2 RVA 0x270bb80
std::int32_t BuildQueueNode::GetDistrictType() const noexcept {
    return Type(ProductionKind::district);
}

// Linux XP2 RVA 0x2424f00
std::int32_t BuildQueueNode::GetProjectType() const noexcept {
    return Type(ProductionKind::project);
}

namespace {

std::int32_t Product(std::int32_t a, std::int32_t b) noexcept {
    return static_cast<std::int32_t>(std::int64_t{a} * b);
}

std::int32_t Truncate(double value) noexcept {
    // cvttsd2si and cvttss2si return integer indefinite on overflow.
    return value >= -2147483648.0 && value < 2147483648.0
        ? static_cast<std::int32_t>(value) : std::numeric_limits<std::int32_t>::min();
}

std::int32_t PercentRatio(std::int32_t percent) {
    return Divide(FromWhole(percent), FromWhole(100));
}

template<class Collection>
bool Valid(const Collection& collection, std::int32_t index) {
    return static_cast<std::size_t>(index) < collection.size();
}

DistrictWork* DistrictAt(const DistrictProduction& work, std::int32_t plot) {
    const auto* tile = work.world.map.GetPlot(plot);
    return tile ? work.EditDistrictAt(tile->location) : nullptr;
}

ProductionRules DistrictModifiers(const CityBuildQueue& queue, std::int32_t index, ProductionRules rules) {
    if (queue.effects.districts) {
        rules.multiplier_q8 = queue.GetDistrictProductionMultiplier(index);
        rules.river_q8 = queue.IsZoningPlotRiver(index) ? queue.river_district_q8 : one;
        rules.natural_wonder_q8 = queue.IsZoningPlotValidAdjacentNaturalWonder(index);
        rules.adjacent_city_river_q8 = queue.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(index);
    }
    return rules;
}

std::int32_t OrderCost(const CityBuildQueue& queue, ProductionItem item, const ProductionRules& rules,
    std::int32_t feature = -1) {
    if (item.kind == ProductionKind::building && queue.effects.buildings && queue.effects.buildings->costs)
        return queue.GetBuildingProductionCost(item.index, feature);
    if (item.kind == ProductionKind::district && queue.effects.districts)
        return queue.GetDistrictProductionCost(item.index, feature);
    if (item.kind == ProductionKind::project && queue.effects.projects)
        return queue.GetProjectProductionCost(item.index);
    return rules.cost;
}

template<class Action>
void ForProjectCosts(const ProjectProduction& work, std::int32_t index, Action action) {
    for (const auto& row : work.costs) {
        if (row.project != index || row.resource < 0) continue;
        if (!work.resources) throw std::invalid_argument("project start cost requires resources");
        action(*work.resources, row.resource, AdjustWholeForGameSpeed(work.scaling.economic, row.amount));
    }
}

} // namespace

// Linux XP2 RVA 0x2be38b0
std::int32_t AdjustWholeForGameSpeed(const Economic& economic, std::int32_t cost) {
    return economic.AdjustForGameSpeed(FromWhole(cost)) >> 8;
}

// Linux XP2 RVA 0x2be2ea0
std::int32_t ProductionCosts::ComputeCostEscalation(std::int32_t model, std::int32_t cost,
    std::int32_t parameter, std::int32_t count) const {
    switch (model) {
    case 0: case 6: case 8: return Add(cost, Product(parameter, count));
    case 1: {
        const auto difference = Subtract(Product(parameter, cost) / 100, cost);
        return Add(cost, Product(difference, count) / 100);
    }
    case 2: case 3: case 4: {
        const double factor = model == 4 ? static_cast<float>(count) / 100.0f : count;
        cost = Truncate(cost * std::exp(factor * (parameter / 100.0)));
        if (model != 3 && count <= 0) return cost;
        break;
    }
    case 5:
        if (count != 0) cost = Product(Subtract(100, parameter), cost) / 100;
        break;
    case 7: return era_chronology < 2 ? cost : Add(cost, Product(era_chronology - 1, parameter));
    default: return cost;
    }
    return ComputeCostEscalation(1, cost, game_escalation, std::max(tech_percent, civic_percent));
}

// Linux XP2 RVA 0x2ae12f0
std::int32_t PlayerDistrictProduction::GetCost(std::int32_t index) const {
    return costs.at(index);
}

// Linux XP2 RVA 0x2ae1310
std::int32_t PlayerDistrictProduction::RecomputeCost(std::int32_t index) {
    if (!Valid(definitions, index)) throw std::out_of_range("district definition");
    const auto& def = definitions[index];
    auto cost = def.cost;
    const score::Player stats{.zoning = this};
    if (def.model >= 0 && def.model <= 5) {
        std::int32_t count;
        if (def.model == 1) count = std::max(scaling.tech_percent, scaling.civic_percent);
        else if (def.model == 3) count = city_count;
        else count = district_count ? district_count(index) : stats.GetNumDistrictsOfType(index, true, true, true);
        if (def.model == 4 || def.model == 5) {
            const auto average = average_constructable_q8 ? average_constructable_q8()
                                                          : stats.GetAverageNumConstructableDistricts();
            const auto value = AsFloat(average);
            const auto n = static_cast<float>(count);
            if (def.model == 4) {
                count = value >= n ? 0 : Truncate(static_cast<float>(Product(count, 100)) - value * 100.0f);
            } else {
                count = (average >> 8) > 0 && value >= n ? Truncate(value * 100.0f - n * 100.0f) : 0;
            }
        }
        cost = scaling.ComputeCostEscalation(def.model, cost, def.parameter, count);
    }
    auto rate = era_rate;
    if (!rate && owner && owner->game && owner->GetEra() != -1)
        rate = initialization::Initializer::GetDistrictProductionRate(owner->game->config);
    const auto multiplier = rate ? PercentRatio(Subtract(100, *rate)) : one;
    const auto adjusted = FromWhole(AdjustWholeForGameSpeed(scaling.economic, cost));
    return costs.at(index) = std::max(1, Multiply(adjusted, multiplier) >> 8);
}

// Linux XP2 RVA 0x2ae1e10
std::int32_t PlayerDistrictProduction::GetDistrictCreationUnit(std::int32_t index) const {
    for (const auto& row : creation_units) {
        if (row.MatchesCreation(index)) return ResolveCreationUnit(row.unit);
    }
    return -1;
}

// Linux XP2 RVA 0x285f7b0
std::int32_t DistrictWork::GetCost() const noexcept {
    return cost;
}

// Linux XP2 RVA 0x28606f0
void DistrictWork::SetCost(std::int32_t amount) noexcept {
    cost = amount;
}

// Linux XP2 RVA 0x2885980
bool DistrictProduction::IsPillaged(const DistrictWork* district) const noexcept {
    return district && district->IsPillaged();
}

// Linux XP2 RVA 0x2885990
bool DistrictProduction::AreAllPillaged(std::int32_t index) const {
    bool found = false;
    for (const auto* district : districts) {
        if (!district || district->state.type != index) continue;
        if (!district->state.pillaged) return false;
        found = true;
    }
    return found;
}

// Linux XP2 RVA 0x2886000
bool DistrictProduction::IsContaminated(const DistrictWork* district) const {
    if (!district) return false;
    return fallout_turns ? fallout_turns(district->plot) > 0 : district->combat && district->combat->contaminated;
}

// Linux XP2 RVA 0x2885f70
bool DistrictProduction::IsContaminated(std::int32_t index) const {
    if (!Valid(player.definitions, index)) return false;
    for (const auto* district : districts) {
        if (district && district->state.type == index && IsContaminated(district)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2855510
std::int32_t CityBuildQueue::GetDistrictProductionCost(std::int32_t index, std::int32_t feature) const {
    const auto& work = *effects.districts;
    if (auto* district = work.GetDistrict(index); district && district->GetCost() > 0)
        return district->GetCost();
    if (!Valid(work.player.definitions, index)) return -1;
    auto cost = work.player.GetCost(index);
    if (feature != -1 && work.has_feature_removal && !work.has_feature_removal(feature) && work.builder_cost)
        cost = Add(cost, work.builder_cost() / 2);
    return cost;
}

// Linux XP2 RVA 0x2854a60
void CityBuildQueue::SetDistrictPercentComplete(std::int32_t index, std::int32_t percent) {
    auto& work = *effects.districts;
    if (!Valid(work.player.definitions, index)) return;
    auto* district = work.GetDistrict(index);
    SetDistrictPercentComplete(index, district ? district->GetCost() : work.player.GetCost(index), percent);
}

// Linux XP2 RVA 0x2855940
std::int32_t CityBuildQueue::GetZoningPlot(std::int32_t index) const noexcept {
    return Valid(zoning_plots, index) ? zoning_plots[index] : -1;
}

// Linux XP2 RVA 0x28587e0
void CityBuildQueue::SetZoningPlot(std::int32_t index, std::int32_t plot) noexcept {
    if (Valid(zoning_plots, index)) zoning_plots[index] = static_cast<std::int16_t>(plot);
}

// Linux XP2 RVA 0x2857740
bool CityBuildQueue::HasDistrictBeenPlaced(std::int32_t index) const noexcept {
    return GetZoningPlot(index) >= 0;
}

// Linux XP2 RVA 0x285b610
std::int32_t CityBuildQueue::GetDistrictConstructionPlot(std::int32_t index) const {
    return Valid(effects.districts->player.definitions, index) ? GetZoningPlot(index) : -1;
}

// Linux XP2 RVA 0x285f640
std::int32_t CityBuildQueue::GetDistrictProductionMultiplier(std::int32_t index) const {
    return district_multipliers_q8.at(index);
}

// Linux XP2 RVA 0x28532c0
bool CityBuildQueue::IsZoningPlotRiver(std::int32_t index) const {
    const auto& world = effects.districts->world;
    const auto plot = GetZoningPlot(index);
    return world.map.GetPlot(plot) && world.plots.at(plot).river;
}

// Linux XP2 RVA 0x285e7d0
void CityBuildQueue::ApplyZoningFeatureMultiplier(const Map::Plot& plot, std::int32_t& result_q8) const {
    const auto feature = effects.districts->world.plots.at(plot.index).feature;
    if (feature == -1) return;
    const auto multiplier = district_feature_multipliers_q8.at(feature);
    if (multiplier > one) result_q8 = Multiply(result_q8, multiplier);
}

// Linux XP2 RVA 0x2853330
std::int32_t CityBuildQueue::IsZoningPlotValidAdjacentNaturalWonder(std::int32_t index) const {
    if (!Valid(zoning_plots, index)) return 0;
    const auto& work = *effects.districts;
    const auto& map = work.world.map;
    const auto* plot = map.GetPlot(GetZoningPlot(index));
    if (!plot) return one;
    auto result = one;
    map.IterateNeighbors(plot->location.x, plot->location.y, 1, [&](const Map::Plot* neighbor) {
        ApplyZoningFeatureMultiplier(*neighbor, result);
    });
    return result;
}

// Linux XP2 RVA 0x285f940
std::int32_t CityBuildQueue::GetAdjacentCityRiverDistrictProductionMultiplier() const {
    return adjacent_city_river_district_q8;
}

// Linux XP2 RVA 0x2853480
std::int32_t CityBuildQueue::GetAdjacentCityRiverDistrictProductionMultiplierCalculated(
    std::int32_t index, std::int32_t fallback_plot) const {
    const auto multiplier = GetAdjacentCityRiverDistrictProductionMultiplier();
    if (multiplier <= one) return one;
    const auto& work = *effects.districts;
    const auto& map = work.world.map;
    auto* plot = map.GetPlot(GetZoningPlot(index));
    if (!plot) plot = map.GetPlot(fallback_plot);
    if (!plot || !map.GetPlot(work.center) || map.GetPlotDistance(work.center, plot->index) != 1) return one;
    const auto direction = map.GetDirectionToPlot(work.center, plot->index);
    return work.river_crossing && work.river_crossing(direction) ? multiplier : one;
}

// Linux XP2 RVA 0x285cd30
std::int32_t CityBuildQueue::GetRequiredDistrict(std::int32_t building) const {
    const auto* work = effects.buildings;
    if (!work || !Valid(work->definitions, building)) return -1;
    return work->definitions[building].rules.prerequisite_district;
}

namespace {
void remove_building_order(CityBuildQueue& queue, std::int32_t index) {
    const auto* completion = queue.effects.buildings->definitions[index].completion;
    const BuildingWork empty{};
    queue.JustRemoveBuilding(index, completion && completion->work ? *completion->work : empty);
}
} // namespace

// Linux XP2 RVA 0x284d820
void CityBuildQueue::RemoveAllIncompleteBuildings() {
    if (!effects.buildings) {
        const BuildingWork empty{};
        for (std::int32_t i = 0; Valid(buildings_q8, i); ++i) JustRemoveBuilding(i, empty);
        return;
    }
    for (std::int32_t i = 0; Valid(effects.buildings->definitions, i); ++i)
        remove_building_order(*this, i);
}

// Linux XP2 RVA 0x285c490
void CityBuildQueue::RemoveDistrictDependentBuildings(std::int32_t district) {
    if (!effects.buildings) return;
    for (std::int32_t i = 0; Valid(effects.buildings->definitions, i); ++i) {
        const auto prerequisite = GetRequiredDistrict(i);
        if (prerequisite != -1 && prerequisite == district) remove_building_order(*this, i);
    }
}

// Linux XP2 RVA 0x285c510
void CityBuildQueue::RemoveDistrictBuildings(const DistrictWork* district) {
    if (!district || !effects.buildings) return;
    const auto plot = district->plot;
    if (plot < 0) return;
    for (std::int32_t i = 0; Valid(effects.buildings->definitions, i); ++i)
        if (GetConstructionPlot(i) == plot) remove_building_order(*this, i);
}

// Linux XP2 RVA 0x285e930
bool CityBuildQueue::MatchesDistrictRepair(std::int32_t type, const DistrictWork* excluded,
    const DistrictWork& candidate) {
    return &candidate != excluded && candidate.GetType() == type && candidate.IsPillaged();
}

// Linux XP2 RVA 0x285c5b0
void CityBuildQueue::RemoveDistrictProgress(const DistrictWork* district) {
    if (!district || district->plot < 0) return;
    const auto index = district->state.type;
    if (GetZoningPlot(index) != district->plot) return;
    auto& work = *effects.districts;
    for (const auto* other : work.districts) {
        if (other && MatchesDistrictRepair(index, district, *other)) {
            SetDistrictPercentComplete(index, Subtract(100, PillageRepairPercent()));
            SetZoningPlot(index, other->plot);
            return;
        }
    }
    districts_q8.at(index) = 0;
    SetZoningPlot(index, -1);
}

// Linux XP2 RVA 0x285cd70
std::int32_t CityBuildQueue::OnDistrictPillagedStateChanged(const DistrictWork* district) {
    if (!district) return 0;
    if (!district->IsPillaged()) {
        RemoveDistrictProgress(district);
        return 100;
    }
    const auto index = district->state.type;
    const auto percent = Subtract(100, PillageRepairPercent());
    if (GetZoningPlot(index) == -1) {
        SetDistrictPercentComplete(index, percent);
        SetZoningPlot(index, district->plot);
    }
    return percent;
}

// Linux XP2 RVA 0x2ae2620
bool PlayerDistrictProduction::CanEverZone(std::int32_t index) const {
    return Valid(definitions, index) && (build_districts.empty() ||
        (Valid(build_districts, index) && build_districts[index] == index));
}

// Linux XP2 RVA 0x2ae2690
bool PlayerDistrictProduction::HaveTechToZone(std::int32_t index, std::int32_t* missing) const {
    if (!Valid(definitions, index)) return true;
    const auto technology = definitions[index].technology;
    if (technology == -1 || (has_tech && has_tech(technology)) ||
        HasDistrictUnlockModifiedTech(index) || (modified_tech && modified_tech(index)))
        return true;
    if (missing) *missing = technology;
    return false;
}

// Linux XP2 RVA 0x2ae2720
bool PlayerDistrictProduction::HaveCivicToZone(std::int32_t index, std::int32_t* missing) const {
    if (!Valid(definitions, index)) return true;
    const auto civic = definitions[index].civic;
    if (civic == -1 || (has_civic && has_civic(civic)) ||
        HasDistrictUnlockModifiedCivic(index) || (modified_civic && modified_civic(index)))
        return true;
    if (missing) *missing = civic;
    return false;
}

// Both prerequisite queries run even on failure.
// Linux XP2 RVA 0x2ae27b0
bool PlayerDistrictProduction::HaveTechAndCivicToZone(std::int32_t index, ProductionDiagnostics* diagnostics) const {
    std::int32_t missing = -1;
    const bool tech = HaveTechToZone(index, &missing);
    if (!tech) Reject(diagnostics, "LOC_DISTRICT_REPAIR_MISSING_PREREQ_TECH", {missing});
    const bool civic = HaveCivicToZone(index, &missing);
    if (!civic) Reject(diagnostics, "LOC_DISTRICT_REPAIR_MISSING_PREREQ_CIVIC", {missing});
    return tech && civic;
}

// Linux XP2 RVA 0x2a5a6a0
bool PlayerDistrictProduction::IsCityProductionBanned(std::int32_t district) const {
    return std::ranges::find(banned_districts, district) != banned_districts.end();
}

// Linux XP2 RVA 0x28869c0
DistrictProduction::Match DistrictProduction::GetMatchPillaged() const {
    // Linux XP2 RVA 0x2886b70
    return [this](const DistrictWork* district) { return IsPillaged(district); };
}

// Linux XP2 RVA 0x2886730
DistrictWork* DistrictProduction::EditNext(Match match, std::uint32_t ordinal) {
    for (auto* district : districts) {
        if (!district || !match(district)) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2886800
DistrictWork* DistrictProduction::EditNext(std::int32_t type, Match match, std::uint32_t ordinal) {
    return EditNext([&](const DistrictWork* district) {
        return district->GetType() == type && match(district);
    }, ordinal);
}

// Linux XP2 RVA 0x2886570
const DistrictWork* DistrictProduction::GetNext(std::int32_t type, Match match, std::uint32_t ordinal) const {
    for (const auto* district : districts) {
        if (!district || district->GetType() != type || !match(district)) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28577e0
bool CityBuildQueue::CanZone(std::int32_t index, std::int32_t plot, bool preview,
    ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death || !effects.districts) return false;
    const auto& work = *effects.districts;
    const auto& player = work.player;
    index = player.GetDistrictIndex(index);
    if (!Valid(player.definitions, index) || !player.HaveTechAndCivicToZone(index, diagnostics) ||
        !player.CanEverZone(index) || player.IsCityProductionBanned(index) ||
        (player.banned && player.banned(index))) return false;
    const auto& def = player.definitions[index];
    if (def.internal) return false;
    const auto* repair = work.GetNext(index, work.GetMatchPillaged(), 0);
    const auto* current = repair ? repair : work.GetDistrict(index);
    const bool flooded = current && work.flooded && work.flooded(current->plot);
    const bool contaminated = current && work.IsContaminated(current);
    const bool blocked = current && (work.blocked_location ? work.blocked_location(current->plot)
        : work.sites && work.sites->world.IsAdjacentToCanalWonder(current->GetLocation(work.world.map), false));
    if (def.max_per_player > -1) {
        const auto count = work.sites
            ? work.sites->world.GetNumDistrictsOfType(work.sites->city.key.owner, index, true, true)
            : (player.district_count ? player.district_count(index) : 0);
        if (static_cast<float>(count) >= def.max_per_player && !current) return false;
    }
    if (current && def.one_per_city) {
        const auto* first = work.GetDistrict(index);
        if (first && first->IsComplete() && !repair) return false;
    }
    for (const auto other : def.exclusive) {
        if (other != -1 && work.GetDistrict(player.GetBuildDistrict(other))) return false;
    }
    if (preview || blocked) return !blocked;
    if (flooded) return Reject(diagnostics, "LOC_DISTRICT_REPAIR_LOCATION_FLOODED");
    if (contaminated) {
        if (!diagnostics) return false;
        const auto* first = work.GetDistrict(index);
        if (!first) return false;
        if (work.fallout_turns)
            return Reject(diagnostics, "LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED", {work.fallout_turns(first->plot)});
        return Reject(diagnostics, "LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED");
    }
    if (work.IsOccupiedByEnemy(index))
        return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_IS_OCCUPIED");
    if (!repair && def.requires_population && work.population_allows_district &&
        !work.population_allows_district() && !current) {
        if (diagnostics && work.sites) {
            const auto count = Subtract(work.GetNumDistricts(true, false, true, false, false), work.GetExtraDistricts());
            const auto required = static_cast<std::int32_t>(std::int64_t{count} * work.sites->world.population_per + 1);
            return Reject(diagnostics, "LOC_DISTRICT_ZONE_POPULATION_TOO_LOW_SHORT", {required});
        }
        return Reject(diagnostics, "LOC_DISTRICT_ZONE_POPULATION_TOO_LOW_SHORT");
    }
    if (work.can_zone && !work.can_zone(index, plot)) return false;
    if (plot < 0) {
        if (HasDistrictBeenPlaced(index)) return true;
        if (work.sites ? work.sites->Allows(index, plot, diagnostics) : bool(work.can_zone)) return true;
        return Reject(diagnostics, "LOC_DISTRICT_ZONE_NO_SUITABLE_LOCATION");
    }
    if (repair && repair->plot == plot) return true;
    if (!work.world.map.GetPlot(plot)) return false;
    if (work.sites && !diagnostics) return work.sites->Allows(index, plot);
    const auto conditions = work.sites ? work.sites->Probe(index, plot, true)
        : (work.placement ? work.placement(index, plot) : DistrictPlacement{});
    if (!conditions.allowed || !diagnostics) return conditions.allowed;

    const auto& tile = work.world.plots.at(plot);
    const auto feature = conditions.without_feature_removal ? -1 : tile.feature;
    const auto warning = [&](const char* key, std::int32_t id) {
        if (id != -1) diagnostics->AddString(ProductionDiagnostics::warning, {key, {id}});
    };
    warning("LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE", feature);
    if (!conditions.without_harvest) warning("LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE", tile.resource);
    warning("LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT", tile.improvement);
    const auto with_feature = GetDistrictProductionCost(index, feature);
    const auto extra = Subtract(with_feature, GetDistrictProductionCost(index));
    if (extra > 0) {
        const auto turns = [&](std::int32_t removal) {
            const auto yield = work.production_yield_q8 ? work.production_yield_q8() : 0;
            return GetTurnsLeft({ProductionKind::district, index}, {}, yield, 0, removal);
        };
        const auto with_removal = turns(feature);
        const auto delta = Subtract(with_removal, turns(-1));
        diagnostics->AddString(ProductionDiagnostics::warning,
            {"LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION", {delta, extra}});
    }
    return true;
}

// Linux XP2 RVA 0x2885930
bool DistrictProduction::IsComplete(const DistrictWork* district) const {
    return district && district->IsComplete();
}

// Linux XP2 RVA 0x2857170
bool CityBuildQueue::CanZoneFront(std::int32_t index, std::int32_t plot,
    ZoningResults* results, ZoningOptions options) const {
    if (effects.delayed_death || !effects.districts) return false;
    ZoningResults scratch;
    auto& out = results ? *results : scratch;
    const auto reject = [&] {
        out.blocked = true;
        return false;
    };
    const auto& work = *effects.districts;
    const auto& player = work.player;
    index = player.GetDistrictIndex(index);
    if (!Valid(player.definitions, index) || player.definitions[index].internal) return reject();
    const auto& def = player.definitions[index];
    if (work.can_zone && !work.can_zone(index, plot)) return false;
    if (def.one_per_city) {
        if (const auto* current = work.GetDistrict(index)) {
            if (!work.IsComplete(current)) {
                if (plot >= 0 && plot != GetZoningPlot(index)) {
                    out.already_built = true;
                    return reject();
                }
            } else {
                if ((plot >= 0 && current->plot != plot) ||
                    (current->plot >= 0 && work.flooded && work.flooded(current->plot)) ||
                    !work.IsPillaged(current)) {
                    out.already_built = true;
                    return reject();
                }
                // Repair checks layer zero directly, separately from movement occupancy.
                if (work.sites && work.sites->world.at_war) {
                    const auto& sites = work.sites->world;
                    const auto& units = sites.terrain.builder.game.grants.occupants;
                    for (const auto& unit : units.GetUnits(current->GetLocation(work.world.map), 0)) {
                        if (sites.at_war(work.world.plots.at(current->plot).owner, unit.owner)) {
                            out.occupied = true;
                            return false;
                        }
                    }
                } else if (work.district_occupied && work.district_occupied(index)) {
                    out.occupied = true;
                    return false;
                }
                if (work.IsContaminated(index)) out.contaminated = true;
            }
            out.resumed = true;
            return true;
        }
        if (HasDistrictBeenPlaced(index)) return false;
    }
    for (const auto other : def.exclusive) {
        if (other != -1 && work.GetDistrict(player.GetBuildDistrict(other))) return reject();
    }
    const bool tech = options.ignore_tech || player.HaveTechToZone(index, &out.technology);
    const bool civic = options.ignore_civic || player.HaveCivicToZone(index, &out.civic);
    bool enough_population = true;
    if (def.requires_population && work.population_allows_district && !work.population_allows_district() &&
        !HasDistrictBeenPlaced(index)) {
        enough_population = work.meets_population_threshold && work.meets_population_threshold();
        if (!enough_population) {
            const auto count = work.GetNumDistricts(true, false, true, false, false);
            const auto per = work.sites ? work.sites->world.population_per : 3;
            out.population = static_cast<std::int32_t>((std::int64_t{count} + 1) * per);
        }
    }
    if (plot >= 0) {
        const auto* p = work.world.map.GetPlot(plot);
        if (work.sites && p) {
            const auto flags = work.sites->permissions(p, index);
            if (!options.ignore_placement && !work.sites->world.CanHaveDistrict(p, index,
                work.sites->city.key.owner, flags, &work.sites->city)) return reject();
        } else if (!options.ignore_placement && (!p || (work.placement && !work.placement(index, plot).allowed))) {
            return reject();
        }
    } else if (work.has_build_location && !work.has_build_location(index)) return reject();
    return tech && civic && enough_population;
}

namespace {
template<class Action>
void ForBuildingCosts(const BuildingWork& work, std::int32_t index, Action action) {
    for (const auto& row : work.costs) {
        if (row.building != index || row.resource < 0) continue;
        if (!work.resources) throw std::invalid_argument("building start cost requires resources");
        action(*work.resources, row.resource, row.amount);
    }
}
} // namespace

// Linux XP2 RVA 0x1fccc30
std::int32_t PlayerBuildingProduction::GetBuildBuilding(std::int32_t index) const {
    return Valid(build_buildings, index) ? build_buildings[index] : -1;
}

// Linux XP2 RVA 0x1fe29e0
bool PlayerBuildingProduction::CanEverConstruct(std::int32_t index) const {
    return Valid(build_buildings, index) && build_buildings[index] == index;
}

// Linux XP2 RVA 0x2b2bc40
bool PlayerBuildingProduction::ObsoleteWonders(const BuildingTraits& traits, const BuildingDefinition* def) {
    return traits.start_chronology && def && def->obsolete_chronology &&
        *traits.start_chronology >= *def->obsolete_chronology;
}

// Linux XP2 RVA 0x2a57e70
void PlayerBuildingProduction::SetCanEverConstruct(std::span<const BuildingDefinition> definitions,
    const BuildingTraits& traits) {
    build_buildings.assign(definitions.size(), -1);
    if (!traits.civilization && !traits.leader) return;
    std::vector<std::int32_t> unique;
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto index = static_cast<std::int32_t>(i);
        const auto& def = definitions[i];
        if (def.unlocks_from_effect) {
            build_buildings[i] = -1;
            continue;
        }
        if (ObsoleteWonders(traits, &def)) build_buildings[i] = -1;
        else if (build_buildings[i] != -1) continue;
        else build_buildings[i] = index;
        if (def.trait == -1) continue;
        build_buildings[i] = -1;
        // Only the configured leader is inspected here, without following inheritance.
        for (const auto& source : {traits.civilization, traits.leader}) {
            if (!source) continue;
            for (auto trait : *source) {
                if (trait != def.trait) continue;
                unique.push_back(index);
                build_buildings[i] = index;
                for (auto base : def.replaces) {
                    if (Valid(definitions, base)) build_buildings[base] = index;
                }
            }
        }
    }
    for (const auto& [base, replacement] : traits.overrides) {
        build_buildings.at(base) = replacement;
        for (auto index : unique) {
            const auto bases = definitions[index].replaces;
            if (std::ranges::find(bases, base) != bases.end()) build_buildings[index] = replacement;
        }
        build_buildings.at(replacement) = replacement;
    }
}

// Linux XP2 RVA 0x2167870
std::int32_t PlayerBuildingProduction::GetCityUrbanDefenses() const noexcept {
    return urban_defenses;
}

// Linux XP2 RVA 0x2a5a650
bool PlayerBuildingProduction::IsCityProductionBanned(std::int32_t index) const {
    return std::ranges::find(banned, index) != banned.end();
}

// Linux XP2 RVA 0x2a5a220
void PlayerBuildingProduction::SetCityProductionBanned(std::int32_t index, bool ban) {
    if (index == -1) return;
    if (!ban) {
        const auto it = std::ranges::find(banned, index);
        if (it != banned.end()) banned.erase(it);
        return;
    }
    banned.push_back(index);
    for (auto* queue : cities) {
        if (queue && queue->GetCurrentProductionBuilding() == index && queue->RemoveBuilding(index))
            queue->CheckActiveProduction();
    }
}

// Linux XP2 RVA 0x2a5a7e0
bool PlayerBuildingProduction::IsDistrictBuildingBanned(std::int32_t district) const {
    return std::ranges::find(district_bans, district) != district_bans.end();
}

// Linux XP2 RVA 0x2a5a740
void PlayerBuildingProduction::SetDistrictBuildingBanned(std::int32_t district, bool ban) {
    if (district == -1) return;
    if (ban) district_bans.push_back(district);
    else if (const auto it = std::ranges::find(district_bans, district); it != district_bans.end())
        district_bans.erase(it);
}

// Linux XP2 RVA 0x2a5b4b0
std::int32_t PlayerBuildingProduction::GetNumBuildings(std::int32_t index) const {
    std::int32_t count = 0;
    for (const auto* queue : cities) {
        const auto* catalog = queue ? queue->effects.buildings : nullptr;
        if (!catalog || !Valid(catalog->definitions, index)) continue;
        const auto* completion = catalog->definitions[index].completion;
        if (completion && completion->buildings.HasBuilding(index)) count = Add(count, 1);
    }
    return count;
}

// Linux XP2 RVA 0x28ba200
std::int32_t BuildingStats::GetNumBuildings(std::int32_t index) const {
    return GetNumBuildingsBuilt(index);
}

// Linux XP2 RVA 0x285c270
bool CityBuildQueue::RemoveBuilding(std::int32_t index) {
    const auto* catalog = effects.buildings;
    if (!catalog || !Valid(catalog->definitions, index)) return false;
    const auto* completion = catalog->definitions[index].completion;
    if (!completion || !completion->work || !JustRemoveBuilding(index, *completion->work)) return false;
    DoNewFrontCheck();
    return true;
}

// Linux XP2 RVA 0x2ae2660
std::int32_t PlayerDistrictProduction::GetBuildDistrict(std::int32_t type) const {
    const auto index = GetDistrictIndex(type);
    if (index < 0 || build_districts.empty()) return index;
    return Valid(build_districts, index) ? build_districts[index] : -1;
}

// Linux XP2 RVA 0x2872110
std::int32_t DistrictWork::GetLastTurnDamaged() const {
    return combat ? combat->last_turn_damaged : -100;
}

// Linux XP2 RVA 0x2871e30
std::int32_t OuterDefenseRepair::GetLastTurnAnyDistrictDamaged() const {
    std::int32_t latest = -100;
    for (const auto* district : districts) {
        if (district && district->state.complete)
            latest = std::max(latest, district->GetLastTurnDamaged());
    }
    return latest;
}

// Linux XP2 RVA 0x2861e60
std::int32_t BuildingTerrain::GetCoastalLowlandType(std::int32_t plot) const {
    return climate.GetCoastalLowlandType(plot);
}

// Linux XP2 RVA 0x2861e80
bool BuildingTerrain::IsSubmerged(std::int32_t plot) const {
    return climate.IsSubmerged(plot);
}

// Linux XP2 RVA 0x285fb80
bool BuildingTerrain::IsFlooded(std::int32_t plot) const {
    return climate.IsFlooded(plot);
}

// Linux XP2 RVA 0x2dee1e0
void BuildingTerrain::EnumerateCityCoastalLowlands(WorkerCityID city,
    const std::function<void(PlotCoord)>& visit) const {
    if (!world.FindCity(city.owner, city.id)) return;
    for (const auto& lowland : climate.lowlands) {
        const auto& plot = world.plots.at(lowland.plot);
        if (WorkerCityID{plot.owner, plot.city_id} == city) visit(world.map.GetPlotXY(lowland.plot));
    }
}

// Linux XP2 RVA 0x285e3e0
void CoastalBuildingSite::operator()(PlotCoord location) {
    const auto* plot = terrain.world.map.GetPlot(location);
    if (!plot) return;
    const auto& tile = terrain.world.plots.at(plot->index);
    if (WorkerCityID{tile.owner, tile.city_id} == city &&
        terrain.GetCoastalLowlandType(plot->index) != -1 && !terrain.IsSubmerged(plot->index)) found = true;
}

namespace {
std::int32_t BuildBuilding(const BuildingProduction& production, std::int32_t index) {
    if (production.player) return production.player->GetBuildBuilding(index);
    return production.build_building ? production.build_building(index) : index;
}
} // namespace

// Linux XP2 RVA 0x284e410
bool CityBuildQueue::CanConstruct(std::int32_t index, ConstructionResults& result, bool queued,
    ConstructionOptions options) const {
    result = {};
    if (effects.delayed_death) return false;
    const auto block = [&] { result.blocked = true; return false; };
    if (!effects.buildings) return block();
    const auto& production = *effects.buildings;
    const auto* player = production.player;
    if (options.use_replacement) index = BuildBuilding(production, index);
    if (!Valid(production.definitions, index)) return block();
    const auto& def = production.definitions[index];
    const auto district = def.rules.prerequisite_district;
    const auto* sites = production.wonders;
    if (!def.completion || !def.completion->work || def.internal ||
        (def.rules.wonder && (!sites || !sites->world.definitions.contains(index))) ||
        (player && !player->CanEverConstruct(index)) ||
        (production.can_ever_construct && !production.can_ever_construct(index)) ||
        (player && player->IsCityProductionBanned(index)) ||
        (production.banned && production.banned(index)) || def.capital ||
        (district != -1 && ((player && player->IsDistrictBuildingBanned(district)) ||
            (production.district_banned && production.district_banned(district))))) return block();

    const auto* city = sites ? &sites->city : production.city;
    const auto* game = sites ? &sites->world.builder.game : production.game;
    const initialization::GrantPlayer* owner = nullptr;
    if (city && game) {
        const auto& players = game->grants.players;
        if (auto it = players.find(city->key.owner); it != players.end()) owner = &it->second;
    }
    if (!options.ignore_tech && def.technology != -1 &&
        !(production.has_tech ? production.has_tech(def.technology) :
          owner && owner->techs.HasTech(game->grants.techs, def.technology))) result.technology = def.technology;
    if (!options.ignore_civic && def.civic != -1 &&
        !(production.has_civic ? production.has_civic(def.civic) :
          owner && owner->culture.HasCivic(game->grants.civics, def.civic))) result.civic = def.civic;

    const auto& buildings = def.completion->buildings;
    const auto& work = *def.completion->work;
    const auto* districts = effects.districts;
    const auto* climate = sites && sites->world.climate ? sites->world.climate : production.climate;
    const auto* world = sites ? &sites->world.builder.yields : districts ? &districts->world :
        climate ? climate->map : nullptr;
    const auto flooded = [&](auto plot) {
        if (production.flooded) return production.flooded(plot);
        if (world && climate) return BuildingTerrain{*world, *climate}.IsFlooded(plot);
        return districts && districts->flooded && districts->flooded(plot);
    };
    const auto resolve = [&](auto type) { return type == -1 ? -1 : BuildBuilding(production, type); };
    const auto check_prerequisites = [&] {
        std::size_t count = 0;
        bool any = false;
        for (auto type : def.prerequisites) {
            if (type == -1) continue;
            any = true;
            const auto other = resolve(type);
            if (other == -1) continue;
            if (count < result.prerequisites.size()) result.prerequisites[count++] = other;
            if (buildings.HasBuilding(other) && !buildings.IsPillaged(other)) {
                result.prerequisites.fill(-1);
                return true;
            }
        }
        result.missing_building = count != 0;
        // Repair fails even if every non-null reference resolves to NO_BUILDING.
        return !any;
    };
    const auto district_status = [&](auto type) {
        result.pillaged |= districts->AreAllPillaged(type);
        result.contaminated |= districts->IsContaminated(type);
        result.occupied |= districts->IsOccupiedByEnemy(type);
    };
    const auto satisfied = [&] {
        return result.technology == -1 && result.civic == -1 && !result.occupied &&
            !result.pillaged && !result.contaminated && !result.missing_building && !result.shortage;
    };
    for (auto type : def.prerequisites) {
        const auto other = resolve(type);
        if (!Valid(production.definitions, other) ||
            production.definitions[other].outer_defense_hp <= 0 || options.ignore_buildings) continue;
        if (!buildings.HasBuilding(other)) return block();
        const auto* defense = production.defense ? production.defense :
            effects.projects ? effects.projects->repair : nullptr;
        if (defense && defense->GetHighestOuterDefenseDamage() > 0) {
            result.prerequisites[0] = other;
            result.missing_building = true;
            return false;
        }
    }
    // Adjacent district absence is diagnostic only. Its condition still matters if present.
    const auto adjacent = def.rules.wonder ? sites->world.definitions.at(index).adjacent_district :
        def.adjacent_district;
    if (adjacent != -1) {
        auto& type = result.adjacent_district;
        type = adjacent;
        if (districts) {
            auto* record = districts->GetDistrict(type);
            if (!record) {
                type = districts->player.GetBuildDistrict(type);
                record = districts->GetDistrict(type);
            }
            if (record && record->state.complete && districts->player.CanEverZone(type)) {
                district_status(type);
                type = -1;
            }
        }
    }

    if (buildings.HasBuilding(index)) {
        const auto location = buildings.GetBuildingLocation(index);
        if ((location >= 0 && flooded(location)) || !buildings.IsPillaged(index)) {
            result.already_built = true;
            return block();
        }
        if (district != -1 && districts) {
            const auto replacement = districts->player.GetBuildDistrict(district);
            auto* record = DistrictAt(*districts, location);
            if (!record || (record->GetType() != district && record->GetType() != replacement)) {
                record = districts->GetDistrict(district);
                if (!record) record = districts->GetDistrict(replacement);
            }
            result.district = record && record->GetType() == replacement ? replacement : district;
            if (record && record->state.complete && districts->player.CanEverZone(result.district)) {
                result.district = -1;
                result.pillaged |= districts->IsPillaged(record);
                result.contaminated |= districts->IsContaminated(record);
                result.occupied |= districts->IsOccupiedByEnemy(record);
            }
        } else if (district != -1 && work.district_plots.empty()) result.district = district;
        // XP2 returns before folding the missing district into the success bit on repairs.
        return check_prerequisites() && satisfied();
    }

    const auto cities = player ? player->cities : production.cities;
    const auto at_limit = [&](bool global, auto limit, const auto& count) {
        if (limit < 0) return false;
        auto total = count ? count(index) : 0;
        if (!count && global) {
            const auto* registry = game ? game->grants.game.components : nullptr;
            const auto* live = registry ? stats::GameStats::Get(*registry) : nullptr;
            const auto* records = live ? &live->buildings : def.completion->stats;
            if (records) total = records->GetNumBuildings(index);
        }
        if (!count && !global && player) total = player->GetNumBuildings(index);
        for (const auto* other : cities) {
            if (other && other != this && (other->GetCurrentProductionBuilding() == index ||
                (global && other->GetConstructionPlot(index) != -1))) total = Add(total, 1);
        }
        return total >= limit;
    };
    if (at_limit(false, def.max_player, production.player_count) ||
        at_limit(true, def.max_world, production.world_count)) return block();
    for (auto other : work.exclusive) {
        if (buildings.HasBuilding(resolve(other))) return block();
    }
    const auto plot = GetConstructionPlot(index);
    if (plot != -1 && HasProductionProgress({ProductionKind::building, index})) {
        for (auto type : def.prerequisites) {
            const auto other = resolve(type);
            if (other != -1 && buildings.HasBuilding(other) && buildings.IsPillaged(other)) {
                result.prerequisites[0] = other;
                result.missing_building = true;
                return false;
            }
        }
        const auto* instance = districts ? DistrictAt(*districts, plot) : nullptr;
        const auto fallout = [&] {
            if (production.fallout) return production.fallout(plot);
            if (sites && sites->world.fallout) return sites->world.fallout->GetFalloutTurnsRemaining(plot) > 0;
            return districts && districts->fallout_turns && districts->fallout_turns(plot) > 0;
        };
        const auto occupied = [&] {
            if (production.enemy_present) return production.enemy_present(plot);
            return districts && districts->occupied_by_enemy && districts->occupied_by_enemy(plot, true);
        };
        if (flooded(plot) || (instance && instance->IsPillaged())) result.pillaged = true;
        else if (fallout()) result.contaminated = true;
        else if (occupied()) result.occupied = true;
        else {
            result.resumed = true;
            return true;
        }
    }

    if (def.requires_adjacent_river || def.city_adjacent_terrain != -1) {
        if (!world) return block();
        const auto* center = city ? world->map.GetPlot(city->identity.location) :
            world->map.GetPlot(districts ? districts->center : work.center);
        if (!center || (def.requires_adjacent_river && !world->plots.at(center->index).river)) return block();
        if (def.city_adjacent_terrain != -1) {
            bool found = false;
            for (int direction = 0; direction < 6; ++direction) {
                const auto* neighbor = world->map.GetAdjacentPlot(center->location, direction);
                if (neighbor && world->plots.at(neighbor->index).terrain == def.city_adjacent_terrain) found = true;
            }
            if (!found) return block();
        }
    }
    if (work.religious) {
        for (std::size_t i = 0; i < production.definitions.size(); ++i) {
            const auto* other = production.definitions[i].completion;
            if (buildings.HasBuilding(static_cast<std::int32_t>(i)) &&
                other && other->work && other->work->religious) return block();
        }
        const auto majority = city ? city->faith.GetMajorityReligion() : -1;
        if (majority == -1 || !game || !game->religions.IsEnabledByThisReligion(majority, index)) return block();
    }
    if (def.requires_religion && (!owner || !owner->religion.HasCreatedReligion(game->religions))) return block();
    if (def.outer_defense_strength > 0 && player && player->GetCityUrbanDefenses() > 0) return block();
    if (!options.ignore_buildings) check_prerequisites();

    if (district != -1) {
        if (districts) {
            const auto type = districts->player.GetBuildDistrict(district);
            const auto* record = districts->GetDistrict(type);
            if (record && record->state.complete) {
                district_status(type);
                if (record->plot >= 0 && flooded(record->plot)) result.pillaged = true;
            } else if (districts->player.CanEverZone(type)) result.district = type;
            else result.blocked = true;
        } else if (work.district_plots.empty()) result.district = district;
    }
    if (def.government_tier_sorting) {
        if (!owner || !Valid(game->grants.policies.governments, owner->policies.current)) return block();
        const auto tier = game->grants.policies.governments[owner->policies.current].tier;
        if (!Valid(production.government_tier_sorting, tier) ||
            production.government_tier_sorting[tier] < *def.government_tier_sorting) return block();
    }
    if (def.blocks_coastal_flooding) {
        if (!world || !climate || !city) return block();
        const BuildingTerrain terrain{*world, *climate};
        CoastalBuildingSite site{terrain, city->key};
        terrain.EnumerateCityCoastalLowlands(city->key, std::ref(site));
        if (!site.found) return block();
    }
    if (production.requirements && !production.requirements(index, queued)) return block();
    if (!queued) {
        ForBuildingCosts(work, index, [&](auto& stock, auto resource, auto amount) {
            if (stock.GetResourceAmount(resource, ResourceOwnership::Owned) < amount) result.shortage = true;
        });
    }
    return satisfied() && !result.blocked && result.district == -1;
}

// XP2 reads result fields instead of the inner return value, including on missing research.
// Linux XP2 RVA 0x2855e60
bool CityBuildQueue::CanConstruct(std::int32_t index, std::int32_t plot, bool preview,
    ConstructionOptions options, bool queued, ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death || !effects.buildings) return false;
    if (options.use_replacement) index = BuildBuilding(*effects.buildings, index);
    ConstructionResults result;
    (void)CanConstruct(index, result, queued, options);
    if (result.blocked) return false;
    if (preview || result.resumed) {
        return (result.technology == -1 || options.ignore_tech) && (result.civic == -1 || options.ignore_civic) &&
            result.district == -1;
    }
    if (result.district != -1) return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_DISTRICT", {result.district});
    if (result.pillaged) return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_PILLAGED");
    if (result.contaminated) return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_CONTAMINATED");
    if (diagnostics && result.adjacent_district != -1)
        diagnostics->AddString(ProductionDiagnostics::failure,
            {"LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT", {result.adjacent_district}});
    if (result.missing_building && !options.ignore_buildings) {
        const auto& required = result.prerequisites;
        if (required[2] != -1) return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_THREE_BUILDINGS",
            {required[0], required[1], required[2]});
        if (required[1] != -1) return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_TWO_BUILDINGS",
            {required[0], required[1]});
        const auto* buildings = effects.buildings;
        if (Valid(buildings->definitions, required[0]) && buildings->definitions[required[0]].outer_defense_hp > 0) {
            const auto* defense = buildings->defense ? buildings->defense : effects.projects ? effects.projects->repair : nullptr;
            if (diagnostics && defense && defense->GetHighestOuterDefenseDamage() > 0) {
                Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRE_WALL_REPAIR", {required[0]});
                const auto ready = Add(defense->GetLastTurnAnyDistrictDamaged(), defense->cooldown);
                if (defense->turn < ready)
                    Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_TURNS_UNTIL_CAN_BE_REPAIRED",
                        {required[0], Subtract(ready, defense->turn)});
            }
            return false;
        }
        return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_BUILDING", {required[0]});
    }
    // District and saved-site occupation write Results +0x29, checked after prerequisites.
    if (result.occupied) return Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_OCCUPIED_BY_ENEMY");
    if (result.shortage && !queued) {
        if (diagnostics) {
            const auto& work = *effects.buildings->definitions[index].completion->work;
            ForBuildingCosts(work, index, [&](auto& stock, auto resource, auto amount) {
                const auto owned = stock.GetResourceAmount(resource, ResourceOwnership::Owned);
                if (Subtract(amount, owned) > 0) Shortage(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_RESOURCE_AMOUNT_PARTIAL",
                    "LOC_BUILDING_CONSTRUCT_REQUIRES_RESOURCE_AMOUNT", resource, amount, owned);
            });
        }
        return false;
    }
    const auto* wonder = effects.buildings->wonders;
    if (!effects.buildings->definitions[index].requires_placement || HasBuildingBeenPlaced(index)) return true;
    if (!wonder) return false;
    const auto* completion = effects.buildings->definitions[index].completion;
    if (plot == -1 && completion->buildings.HasBuilding(index)) return true;
    return wonder->Allows(index, plot, diagnostics);
}

// Linux XP2 RVA 0x285ada0
bool CityBuildQueue::OnNewFrontBuilding() {
    const auto* production = effects.buildings;
    if (!production || !Front()) return false;
    const auto index = Front()->GetBuildingType();
    const auto plot = Front()->plot;
    bool accepted = false;
    if (Valid(production->definitions, index)) {
        ConstructionResults result;
        if (!CanConstruct(index, result, true)) {
            JustPopFront();
        } else {
            const auto& def = production->definitions[index];
            accepted = true;
            ForBuildingCosts(*def.completion->work, index, [&](auto& stock, auto resource, auto amount) {
                if (stock.GetResourceAmount(resource, ResourceOwnership::Owned) < amount) {
                    JustPopFront();
                    accepted = false;
                } else {
                    stock.ChangeReservedResourceAmount(resource, amount);
                }
            });
            auto site = plot;
            if (accepted && def.requires_placement) {
                auto* wonder = production->wonders;
                if (!wonder) accepted = false;
                else if (site == -1) {
                    const auto* best = wonder->GetBestWonderLocation(index);
                    if (best) site = best->index;
                    else accepted = false;
                } else {
                    accepted = wonder->Allows(index, site);
                }
                if (!accepted) JustPopFront();
            }
            if (accepted) accepted = PreCreateBuilding(index, site, def.rules, *def.completion);
        }
    }
    if (production->report_front) production->report_front(index);
    return accepted;
}

// Linux XP2 RVA 0x285b190
bool CityBuildQueue::OnNewFrontDistrict() {
    auto& work = *effects.districts;
    auto* order = Front();
    if (!order) return false;
    const auto index = order->GetDistrictType();
    bool changed = false;
    if (Valid(work.player.definitions, index)) {
        if (work.player.definitions[index].requires_placement && order->plot < 0 && HasDistrictBeenPlaced(index)) {
            order->plot = GetDistrictConstructionPlot(index);
            if (const auto* site = work.world.map.GetPlot(order->plot)) order->raw_location = site->location;
        }
        const auto plot = order->plot;
        if (!CanZoneFront(index, plot)) JustPopFront();
        else if (const auto* p = work.world.map.GetPlot(plot)) {
            // Even resumed districts repeat these terrain queries before zoning changes.
            if (work.sites) (void)work.sites->permissions(p, index);
            changed = PreCreateDistrict(index, p->index);
        }
    }
    if (work.report) work.report(DistrictEvent::front, index, -1, -1);
    return changed;
}

namespace {
void ReportDistrictSite(const CityBuildQueue& queue, const DistrictWork& district, DistrictEvent event,
    const Map::Plot* reveal_at) {
    const auto& work = *queue.effects.districts;
    const auto index = district.GetType();
    const auto percent = district.IsComplete() ? 100 : queue.GetPercentComplete(
        {ProductionKind::district, index}, queue.GetDistrictProductionCost(index));
    if (work.report) work.report(event, index, district.plot, percent);
    if (!work.visibility_disabled && work.revealed && reveal_at) {
        const auto state = work.revealed(reveal_at->index);
        if (state && work.report) work.report(DistrictEvent::revealed, index, district.plot, state);
    }
}
} // namespace

// Linux XP2 RVA 0x28bdc60
bool CityBuildQueue::SetDistrictPlacement(const DistrictWork& district, std::int32_t x, std::int32_t y) const {
    auto* work = effects.districts;
    if (!work || std::ranges::find(work->districts, &district) == work->districts.end()) return false;
    ReportDistrictSite(*this, district, DistrictEvent::placed, work->world.map.GetPlot(x, y));
    return true;
}

// Linux XP2 RVA 0x28607a0
bool CityBuildQueue::SetDistrictPlacement(const DistrictWork& district, PlotCoord location) const {
    return SetDistrictPlacement(district, location.x, location.y);
}

// Linux XP2 RVA 0x285b640
bool CityBuildQueue::PreCreateDistrict(std::int32_t index, std::int32_t plot) {
    auto& work = *effects.districts;
    const auto* p = work.world.map.GetPlot(plot);
    if (!p || !Valid(work.player.definitions, index)) return false;
    auto& tile = work.world.plots.at(plot);
    const auto original = tile.GetDistrictType();
    SetZoningPlot(index, plot);
    const auto conditions = work.sites ? work.sites->Probe(index, plot)
        : (work.placement ? work.placement(index, plot) : DistrictPlacement{});
    const auto placed = work.sites ? work.sites->world.SetDistrictType(p, index, work.sites->city.key.owner)
        : !work.set_district_type || work.set_district_type(index, plot);
    DistrictWork* district = nullptr;
    if (placed) district = work.sites ? work.sites->world.EditDistrictAt(p->location) : DistrictAt(work, plot);
    if (!district) {
        SetZoningPlot(index, -1);
        return false;
    }
    auto feature = -1;
    auto* harvest = work.sites ? work.sites->world.harvest : nullptr;
    if (!work.player.definitions[index].internal && conditions.allowed) {
        if (!conditions.without_feature_removal) {
            feature = tile.feature;
            if (work.report) work.report(DistrictEvent::feature_removed, index, plot, 0);
            if (harvest) harvest->ClearFeature(*p);
            else {
                tile.feature = -1;
                if (work.sites) work.sites->world.terrain.builder.game.plots.at(plot).feature = -1;
            }
        }
        if (!conditions.without_harvest) {
            if (harvest) harvest->SetResourceType(*p, -1, 0);
            else {
                tile.resource = -1;
                if (work.sites) work.sites->world.terrain.builder.tiles.at(plot).resource_count = 0;
            }
            if (work.sites) {
                auto& builder = work.sites->world.terrain.builder;
                if (tile.improvement != -1 &&
                    !builder.CanHaveImprovement(*p, tile.improvement, work.sites->city.key.owner, false))
                    builder.SetImprovementType(p, -1, -1, -1, false);
            } else if (!conditions.improvement_valid) tile.improvement = -1;
        }
    }
    district->SetCost(GetDistrictProductionCost(index, feature));
    work.player.RecomputeCost(index);
    if (work.started) work.started(index);
    if (original == index) {
        ReportDistrictSite(*this, *district, DistrictEvent::plot_progress, p);
    } else {
        if (!work.sites) tile.district = &district->state;
        SetDistrictPlacement(*district, district->GetLocation(work.world.map));
    }
    if (work.reallocate_citizens) work.reallocate_citizens();
    return true;
}

// Linux XP2 RVA 0x28504d0
void CityBuildQueue::UpdateDistrictProgress(const BuildQueueNode& node, const ProductionRules& rules,
    ProgressUpdateParameters& update) {
    if (node.item.kind != ProductionKind::district) return;
    const auto index = node.GetDistrictType();
    if (index == -1) {
        PopFront();
        return;
    }
    const auto plot = node.plot;
    auto* work = effects.districts;
    if (work && !Valid(work->player.definitions, index)) throw std::out_of_range("district definition");
    // At 0x2850575 the enemy branch pops and falls through, retaining the original index.
    if (work && work->occupied_by_enemy && work->occupied_by_enemy(plot, true)) PopFront();
    const auto modifiers = DistrictModifiers(*this, index, rules);
    auto multiplier = Multiply(update.multiplier_q8, modifiers.multiplier_q8);
    multiplier = Multiply(multiplier, FromPercent(Add(rules.government_percent, rules.district_percent), 1.0f));
    update.multiplier_q8 = ApplyPlotModifiers(multiplier, modifiers, true);
    update.amount_q8 = Multiply(update.amount_q8, update.multiplier_q8);
    districts_q8.at(index) = Add(districts_q8.at(index), update.amount_q8);
    if (work) {
        if (work->report) work->report(DistrictEvent::progress, index, -1, 0);
        const auto percent = GetPercentComplete({ProductionKind::district, index}, GetDistrictProductionCost(index));
        if (percent < 100 && DistrictAt(*work, plot) && work->report)
            work->report(DistrictEvent::plot_progress, index, plot, percent);
        update.type = work->player.definitions[index].type;
    }
    update.progress_q8 = districts_q8[index];
}

namespace {
void move_capital(CityBuildQueue& queue, const std::function<void()>& request) {
    if (request) return request();
    auto* sites = queue.effects.districts ? queue.effects.districts->sites : nullptr;
    if (!sites) return;
    auto* transfers = sites->world.terrain.builder.game.transfers;
    if (transfers) transfers->MoveCapital(sites->city.GetOwner(), &sites->city);
}
} // namespace

// Linux XP2 RVA 0x2859b00
bool CityBuildQueue::PostCreateDistrict(std::int32_t index, std::int32_t plot, bool report) {
    auto& work = *effects.districts;
    const auto* p = work.world.map.GetPlot(plot);
    if (!p) return false;
    if (work.sites ? !work.sites->world.SetDistrictType(p, index, work.sites->city.key.owner)
                   : work.set_district_type && !work.set_district_type(index, plot)) return true;
    auto* district = work.sites ? work.sites->world.EditDistrictAt(p->location) : DistrictAt(work, plot);
    if (!district) return true;
    if (work.sites) work.sites->world.SetComplete(district, true, true);
    else district->SetComplete(true, true, nullptr);
    if (work.completed) work.completed(*district);
    RemoveDistrictProgress(district);
    const auto& def = work.player.definitions[index];
    if (def.canal && work.enable_canal) work.enable_canal(plot);
    if (work.culture_bomb) work.culture_bomb(index, plot);
    if (work.move_capital_district == index) move_capital(*this, work.move_capital);
    if (work.report) work.report(DistrictEvent::plot_progress, index, plot, 100);
    if (work.update_appeal) work.update_appeal(plot);
    if (report && work.report) work.report(DistrictEvent::finished, index, -1, 0);
    work.player.RecomputeCost(index);
    const auto revealed = work.revealed ? work.revealed(plot) : 0;
    if (work.starting_buildings) work.starting_buildings(index, plot);
    if (revealed && !work.visibility_disabled && work.report)
        work.report(DistrictEvent::revealed, index, plot, revealed);
    return true;
}

void CityBuildQueue::RepairDistrict(DistrictWork& district) {
    effects.districts->SetPillaged(&district, false, -1, -1, *this);
}

// Linux XP2 RVA 0x2859020
bool CityBuildQueue::CheckIfDistrictFinished(const ProductionRules& rules, BuildProgressStatus& status) {
    status.finished = false;
    if (!Front() || Front()->item.kind != ProductionKind::district) return false;
    const auto index = Front()->GetDistrictType();
    auto* work = effects.districts;
    status.cost = OrderCost(*this, Front()->item, rules);
    if (!Valid(districts_q8, index) || (work && !Valid(work->player.definitions, index))) return false;
    status.progress_q8 = districts_q8[index];
    if (status.progress_q8 < FromWhole(status.cost)) return false;
    DistrictWork* target = nullptr;
    const auto plot = GetZoningPlot(index);
    if (work) {
        for (auto* district : work->districts) {
            if (district && district->state.type == index && district->state.pillaged) {
                target = district;
                break;
            }
        }
        if (target) RepairDistrict(*target);
        else PostCreateDistrict(index, plot, true);
    } else {
        districts_q8[index] = 0;
    }
    JustPopFront();
    previous_type_hash = work ? work->player.definitions[index].hash : rules.type_hash;
    if (work && work->report) work->report(DistrictEvent::finished, index, -1, 0);
    if (work && !target) {
        const auto unit = work->player.GetDistrictCreationUnit(index);
        if (unit != -1 && (!work->religious_strength || !work->religious_strength(unit) ||
                           work->majority_religion != -1)) {
            if (work->create_unit) work->create_unit(unit);
            else if (effects.units) (void)effects.units->CreateAtCity(unit, 0, work, true);
        }
        const auto& def = work->player.definitions[index];
        if (def.one_per_river) {
            if (work->remove_one_per_river) work->remove_one_per_river(index, plot);
            else if (auto* sites = work->sites; sites && sites->world.rivers) {
                const auto river = sites->world.rivers->GetRiverForFloodplain(plot);
                sites->world.RemoveOnePerRiverDistrictFromCities(index, river, sites->city.key);
            }
        }
        if (!def.one_per_city) SetZoningPlot(index, -1);
    }
    status.finished = true;
    return true;
}

// Local catalog binding. Synthetic rows may supply just the type string.
ProjectDefinitions::ProjectDefinitions(Rows input) : rows(input) {
    by_hash.reserve(rows.size());
    for (std::uint32_t i = 0; i < rows.size(); ++i) {
        const auto& row = rows[i];
        if (!row.present) continue;
        auto hash = row.GetTypeHash();
        if (!hash && !row.type.empty()) hash = initialization::MakeHash(row.GetTypeName());
        by_hash.emplace_back(hash, i);
    }
    std::ranges::sort(by_hash);
}

// Linux XP2 RVA 0x1ff8f30
std::uint32_t ProjectDefinitions::size() const {
    return static_cast<std::uint32_t>(rows.size());
}

// Linux XP2 RVA 0x1fe3e30
std::uint32_t ProjectDefinitions::GetCount() const { return size(); }

// Linux XP2 RVA 0x1fe4b10
const ProjectDefinition* ProjectDefinitions::At(Rows rows, std::uint32_t index) {
    return index < rows.size() && rows[index].present ? &rows[index] : nullptr;
}

// Linux XP2 RVA 0x1ffc3f0
const ProjectDefinition* ProjectDefinitions::Find(std::uint32_t key) const {
    if (key < rows.size()) return At(rows, key);
    const auto matches = std::ranges::equal_range(by_hash, key, {}, [](auto entry) { return entry.first; });
    return matches.empty() ? nullptr : &rows[matches.front().second];
}

// Linux XP2 RVA 0x29f2b70
std::int32_t ProjectDefinitions::FindIndex(std::uint32_t key) const {
    const auto* row = Find(key);
    return row ? static_cast<std::int32_t>(row - rows.data()) : -1;
}

// Linux XP2 RVA 0x29ecad0
std::int32_t ProjectDefinitions::FindIndex(const char* type) const {
    return FindIndex(initialization::MakeHash(type));
}

// Linux XP2 RVA 0x2b826f0
void ProjectStats::ProjectAdvanced(std::int32_t index) {
    IncrementNumProjectsAdvanced(index);
}

// Linux XP2 RVA 0x2b82700
void ProjectStats::IncrementNumProjectsAdvanced(std::int32_t index) {
    if (Valid(counts, index)) counts[index] = Add(counts[index], 1);
}

// Linux XP2 RVA 0x2b82740
std::int32_t ProjectStats::GetNumProjectsAdvanced(std::int32_t index) const noexcept {
    return Valid(counts, index) ? counts[index] : 0;
}

// Linux XP2 RVA 0x2871d60
std::int32_t OuterDefenseRepair::GetHighestOuterDefenseDamage() const {
    std::int32_t maximum = 0;
    for (const auto* district : districts) {
        if (district && district->state.complete && district->combat)
            maximum = std::max(maximum, district->combat->GetDamage(TurnDistrict::outer));
    }
    return maximum;
}

// Linux XP2 RVA 0x2871ef0
bool OuterDefenseRepair::ApplyOuterDefenseHealing(std::int32_t amount_q8) const {
    bool finished = true;
    for (auto* district : districts) {
        if (!district || !district->state.complete || !district->combat) continue;
        district->combat->ChangeDamage(TurnDistrict::outer, -(amount_q8 >> 8), -1, turn, effects);
        if (district->combat->GetDamage(TurnDistrict::outer) > 0) finished = false;
    }
    return finished;
}

// Linux XP2 RVA 0x26adb20
std::uint32_t ProjectProduction::GetProjectCostGroup(std::int32_t index) const {
    const auto& property = definitions[index].cost_group;
    return property ? initialization::MakeHash(property->c_str()) : 0;
}

namespace {
// Standalone queues can borrow a city from construction. An initialized
// queue always follows its own parent, even without building production.
const found_city::Record* project_city(const CityBuildQueue& queue) {
    if (queue.parent) return &queue.GetCity();
    if (const auto* buildings = queue.effects.buildings; buildings && buildings->city) return buildings->city;
    const auto* completion = queue.effects.projects->buildings;
    return completion ? completion->buildings.parent : nullptr;
}

initialization::Player* project_owner(const found_city::Record* city) {
    if (!city || !city->districts.world) return nullptr;
    return city->districts.world->grants.game.GameGetPlayer(city->GetOwner());
}

std::int32_t project_group_count(const initialization::Player* owner, const ProjectProduction& work,
                                 std::uint32_t group) {
    if (owner) {
        const auto& properties = owner->GetDynamicProperties();
        const auto it = properties.find(group);
        return it == properties.end() ? 0 : it->second.AsInt();
    }
    const auto it = work.stats.groups.find(group);
    return it == work.stats.groups.end() ? 0 : it->second;
}
} // namespace

// Linux XP2 RVA 0x2855620
std::int32_t CityBuildQueue::GetProjectProductionCost(std::int32_t index) const {
    const auto& work = *effects.projects;
    const auto* row = ProjectDefinitions::At(work.definitions, index);
    if (!row) return -1;
    const auto& def = *row;
    const auto& scaling = work.scaling;
    auto cost = def.GetCost();
    if (def.IsOuterDefenseRepair()) {
        if (!work.repair) throw std::invalid_argument("missing city defenses");
        cost = work.repair->GetHighestOuterDefenseDamage();
        if (work.repair->heal > 0) cost /= work.repair->heal;
    } else if (def.model == 1) {
        cost = scaling.ComputeCostEscalation(1, cost, def.GetCostProgressionParam1(),
            std::max(scaling.tech_percent, scaling.civic_percent));
    } else if (def.model == 8) {
        const auto group = work.GetProjectCostGroup(index);
        const auto count = group ? project_group_count(project_owner(project_city(*this)), work, group) : 0;
        if (count > 0) cost = scaling.ComputeCostEscalation(8, cost, def.GetCostProgressionParam1(), count);
    }
    return AdjustWholeForGameSpeed(scaling.economic, cost);
}

// Linux XP2 RVA 0x2854680
std::int32_t CityBuildQueue::GetProjectProductionMultiplier(std::int32_t index) const {
    auto value = project_multipliers_q8.at(index);
    const auto& work = *effects.projects;
    if (Valid(work.definitions, index)) {
        const auto building = work.definitions[index].create_building;
        if (building != -1 && !building_multipliers_q8.empty())
            value = Multiply(value, GetBuildingProductionMultiplier(building));
    }
    return value;
}

// Hero and product mode queries supplied.
// Linux XP2 RVA 0x2853600
bool CityBuildQueue::CanAdvance(std::int32_t index, bool queued, bool preview,
    ProductionDiagnostics* diagnostics) const {
    if (!effects.projects) return false;
    const auto& work = *effects.projects;
    if (effects.delayed_death) return false;
    const auto* definition = ProjectDefinitions::At(work.definitions, index);
    if (!definition) return false;
    const auto& def = *definition;
    if (work.banned) {
        if (work.banned({ProductionKind::project, index})) return false;
    } else if (parent) {
        const auto& city = GetCity();
        const auto* world = city.districts.world;
        if (world && world->transfers &&
            world->transfers->city_rules.at(city.GetOwner()).IsProjectProductionBanned(index)) return false;
    }
    // Base, XP1 and XP2 each query the same live permission independently.
    for (bool required : {def.IsUnlocksFromEffect(), def.xp1_unlocks_from_effect, def.xp2_unlocks_from_effect}) {
        if (required && (!work.allowed || !work.allowed(index))) return false;
    }
    const auto count_others = [&](std::int32_t total) {
        for (const auto* city : work.cities) {
            if (city != this && city->GetCurrentProduction(ProductionKind::project) == index) total = Add(total, 1);
        }
        return total;
    };
    if (def.simultaneous_limit && count_others(0) >= *def.simultaneous_limit) return false;
    const auto* owner = project_owner(project_city(*this));
    const auto completed = [&](std::int32_t project) {
        const auto* stats = owner ? owner->GetStats() : nullptr;
        return (stats ? stats->projects : work.stats).GetNumProjectsAdvanced(project);
    };
    if (const auto limit = def.GetMaxPlayerInstances(); limit && count_others(completed(index)) >= *limit) return false;
    if (def.hero && (!work.hero_requirements || !work.hero_requirements(index, preview, diagnostics))) return false;
    bool satisfied = true;
    const auto& prerequisites = def.GetPrereqProjectCollectionReference().m_Items;
    if (prerequisites.empty()) {
        for (const auto& row : def.prerequisites) {
            if (row.project != -1 && completed(row.project) < row.minimum) satisfied = false;
        }
    } else {
        for (const auto* row : prerequisites) {
            const auto* project = row ? row->GetPrereqProjectReference() : nullptr;
            if (project && completed(project->GetCollectionIndex()) < row->GetMinimumPlayerInstances())
                satisfied = false;
        }
    }
    if (!satisfied) return false;
    const auto technology = ReferenceIndex(def.GetPrereqTechReference(), def.technology);
    if (technology != -1 && (!work.has_tech || !work.has_tech(technology))) return false;
    const auto civic = ReferenceIndex(def.GetPrereqCivicReference(), def.civic);
    if (civic != -1 && (!work.has_civic || !work.has_civic(civic))) return false;
    auto district_type = ReferenceIndex(def.GetPrereqDistrictReference(), def.prerequisite_district);
    auto* districts = effects.districts;
    if (district_type != -1) {
        if (!districts) return false;
        const auto has_complete = [&](auto type) {
            return std::ranges::any_of(districts->districts, [=](const auto* district) {
                return district && district->state.type == type && district->state.complete;
            });
        };
        if (!has_complete(district_type)) {
            for (const auto replacement : def.replacements) {
                if (replacement != -1 && (work.can_ever_zone ? work.can_ever_zone(replacement)
                                                               : districts->player.CanEverZone(replacement))) {
                    district_type = replacement;
                    break;
                }
            }
            if (!has_complete(district_type)) return false;
        }
    }
    if (work.requirements && !work.requirements(index)) return false;
    const auto has_building = [&](auto building) {
        return work.buildings && work.buildings->buildings.HasBuilding(building);
    };
    if (!def.consumed_buildings.empty() && !std::ranges::any_of(def.consumed_buildings, has_building))
        return false;
    if (def.required_building != -1) {
        const auto type = effects.buildings ? BuildBuilding(*effects.buildings, def.required_building)
                                           : def.required_building;
        if (type != -1 && !has_building(type)) return false;
    }
    if (def.create_building != -1) {
        const auto* player = effects.buildings ? effects.buildings->player : nullptr;
        if (work.banned ? work.banned({ProductionKind::building, def.create_building})
                        : player && player->IsCityProductionBanned(def.create_building)) return false;
    }
    if (work.move_capital_project == index && (work.capital || !work.original_owner || !work.owns_original_capital))
        return false;
    if (def.IsOuterDefenseRepair()) {
        const auto* repair = work.repair;
        if (!repair || !repair->hit_points || !repair->GetHighestOuterDefenseDamage() ||
            repair->turn < Add(repair->GetLastTurnAnyDistrictDamaged(), repair->cooldown)) return false;
    }
    if (def.product_resource) {
        if (!work.products_allowed || !work.products_allowed()) return false;
        if (*def.product_resource != -1 && (!work.corporation ||
            !work.corporation(*def.product_resource, false, nullptr))) return false;
    }
    if (preview) return true;
    if (districts) {
        if (district_type == -1) {
            if (const auto* center = DistrictAt(*districts, districts->center)) district_type = center->state.type;
        }
        if (districts->AreAllPillaged(district_type)) return Reject(diagnostics, "LOC_PROJECT_ADVANCE_LOCATION_PILLAGED");
        if (districts->IsContaminated(district_type)) return Reject(diagnostics, "LOC_PROJECT_ADVANCE_LOCATION_CONTAMINATED");
    }
    if (!queued) {
        const auto resource = ReferenceIndex(def.GetPrereqResourceReference(), def.prerequisite_resource);
        if (resource != -1 && (!work.can_access_resource || !work.can_access_resource(resource)))
            return Reject(diagnostics, "LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT", {resource});
        for (const auto& row : work.costs) {
            if (row.project != index || row.resource < 0) continue;
            if (!work.resources) throw std::invalid_argument("project start cost requires resources");
            const auto amount = AdjustWholeForGameSpeed(work.scaling.economic, row.amount);
            const auto owned = work.resources->GetResourceAmount(row.resource, ResourceOwnership::Owned, true);
            if (Subtract(amount, owned) > 0) return Shortage(diagnostics, "LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT_PARTIAL",
                "LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT", row.resource, amount, owned);
        }
        const auto building = ReferenceIndex(def.GetRequiredBuildingReference(), def.prerequisite_building);
        if (building != -1) {
            const auto type = effects.buildings ? BuildBuilding(*effects.buildings, building) : building;
            if (type != -1) {
                if (!has_building(type)) return Reject(diagnostics, "LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT", {type});
                if (work.buildings->buildings.IsPillaged(type))
                    return Reject(diagnostics, "LOC_PROJECT_FAILED_PREREQ_PILLAGED", {type});
            }
        }
    }
    if (def.product_resource && work.products_allowed() && *def.product_resource != -1) {
        if (!work.can_create_product || !work.can_create_product(*def.product_resource))
            return Reject(diagnostics, "LOC_PROJECT_FAILURE_MAX_PRODUCTS_REACHED");
        if (!work.product_slot || !work.product_slot())
            return Reject(diagnostics, "LOC_PROJECT_FAILURE_NO_BUILDING_FOR_PRODUCT");
        return work.corporation(*def.product_resource, true, diagnostics);
    }
    return true;
}

// Linux XP2 RVA 0x285b3a0
bool CityBuildQueue::OnNewFrontProject() {
    if (!Front()) return false;
    const auto& work = *effects.projects;
    const auto index = Front()->GetProjectType();
    const auto plot = Front()->plot;
    bool changed = false;
    if (Valid(work.definitions, index)) {
        if (!CanAdvance(index)) {
            JustPopFront();
        } else {
            changed = true;
            ForProjectCosts(work, index, [&](auto& stock, auto resource, auto amount) {
                if (stock.GetResourceAmount(resource, ResourceOwnership::Owned) < amount) {
                    JustPopFront();
                    changed = false;
                } else {
                    stock.ChangeReservedResourceAmount(resource, amount);
                }
            });
            const auto visual = work.definitions[index].visual_building;
            if (changed && visual != -1)
                changed = work.buildings && PreCreateBuilding(visual, plot, work.visual_rules, *work.buildings);
        }
    }
    if (work.report) work.report(ProjectEvent::front, index, -1);
    return changed;
}

// Linux XP2 RVA 0x28507e0
void CityBuildQueue::UpdateProjectProgress(const BuildQueueNode& node, const ProductionRules& rules,
    ProgressUpdateParameters& update) {
    if (node.item.kind != ProductionKind::project) return;
    const auto index = node.GetProjectType();
    auto* work = effects.projects;
    if (index == -1 || (work && !CanAdvance(index))) {
        PopFront();
        return;
    }
    const auto started = projects_q8.at(index) > 0;
    const auto multiplier = work ? GetProjectProductionMultiplier(index) : rules.multiplier_q8;
    const auto government = FromPercent(rules.government_percent, 1.0f);
    update.multiplier_q8 = Multiply(update.multiplier_q8, Multiply(government, multiplier));
    if (work && !started && !CanIgnoreStrategicResourceRequirements()) {
        ForProjectCosts(*work, index, [&](auto& stock, auto resource, auto amount) {
            const auto delta = Subtract(0, amount);
            stock.ChangeReservedResourceAmount(resource, delta);
            stock.ChangeResourceAmount(resource, ResourceOwnership::Owned, delta, work->resource_effects);
            if (work->consume) work->consume(resource, amount);
        });
    }
    const auto cost = work ? GetProjectProductionCost(index) : rules.cost;
    const auto basis = std::min(FromWhole(cost), update.amount_q8);
    if (work && projects_q8[index] <= 0 && work->started) work->started(index);
    update.amount_q8 = Multiply(update.amount_q8, update.multiplier_q8);
    projects_q8[index] = Add(projects_q8[index], update.amount_q8);
    if (work) {
        const auto& def = work->definitions[index];
        bool converted = false;
        ForProjectConversions(def, [&](const ProjectConversion& row) {
            if (row.yield == -1) return;
            if (!work->yields) throw std::invalid_argument("missing city project yields");
            if (row.yield == work->yields->rules.defs.types.production) return;
            auto amount = Multiply(basis, PercentRatio(row.percent));
            amount = Add(amount, Multiply(amount, PercentRatio(work->conversion_bonus_percent)));
            auto& value = work->yields->effects.at(row.yield).project_q8;
            value = Add(value, std::max(0, amount));
            converted = true;
        });
        if (converted) work->yields->project = def.GetTypeHash();
        if (work->report) work->report(ProjectEvent::progress, index, -1);
        const auto visual = def.visual_building;
        if (visual != -1) {
            const auto percent = GetPercentComplete({ProductionKind::project, index}, GetProjectProductionCost(index));
            const auto plot = GetConstructionPlot(visual);
            if (percent < 100 && plot >= 0 && work->buildings && work->buildings->work) {
                const auto& building = *work->buildings->work;
                if (building.update) building.update(visual, plot, percent);
                if (building.report) building.report(BuildingEvent::plot_progress, visual, plot, percent);
            }
        }
        update.type = def.type;
    }
    update.progress_q8 = projects_q8[index];
}

// Linux XP2 RVA 0x28642c0
void CityBuildings::RemoveBuilding(std::int32_t index, const std::function<void(std::int32_t)>& remove,
    const CityBuildQueue* queue) {
    const auto plot = GetBuildingLocation(index);
    if (plot == -1) return;
    const auto* production = queue ? queue->effects.buildings : nullptr;
    const auto* def = production && Valid(production->definitions, index) ? &production->definitions[index] : nullptr;
    const auto* work = def && def->completion ? def->completion->work : nullptr;
    auto* city = parent ? &EditCity() : queue ? queue->parent : nullptr;
    if (!city && production) city = production->wonders ? &production->wonders->city : production->city;
    if (city && &city->buildings == this && city->districts.world)
        city->districts.world->grants.game.GetSignals().building_destroyed.Emit(city, index, plot, true);
    if (work && work->removing) work->removing(index, plot, true);
    if (remove) remove(index);
    if (production && production->great_works) production->great_works->RemoveGreatWorkSlots(index);
    if (plot >= 0 && def && def->nuclear_reactor) {
        const auto* sites = production->wonders;
        const auto* pillage = queue->effects.pillage;
        auto* fallout = sites && sites->world.fallout ? sites->world.fallout : pillage ? pillage->fallout : nullptr;
        if (fallout) fallout->RemoveNuclearReactor(plot);
    }
    if (production) production->OnBuildingRemoved(index, plot, true);
    SetBuildingLocation(index, -1, production);
    entries[index].pillaged = false;
    entries[index].era_created = -1;
    if (work && work->report) work->report(BuildingEvent::removed, index, plot, 0);
}

// Linux XP2 RVA 0x2859e60
bool CityBuildQueue::PostCreateProject(std::int32_t index) {
    if (!effects.projects || !ProjectDefinitions::At(effects.projects->definitions, index)) return false;
    auto& work = *effects.projects;
    const auto& def = work.definitions[index];
    const auto* city = project_city(*this);
    auto* owner = project_owner(city);
    auto* stats = owner ? owner->EditStats() : nullptr;
    (stats ? stats->projects : work.stats).ProjectAdvanced(index);
    if (const auto group = work.GetProjectCostGroup(index)) {
        const auto count = Add(project_group_count(owner, work, group), 1);
        if (owner) owner->EditDynamicProperties()[group].Set(count);
        else work.stats.groups[group] = count;
    }
    const auto visual = def.visual_building;
    if (work.buildings) {
        if (visual != -1 && GetConstructionPlot(visual) != -1)
            PostCreateBuilding(visual, GetConstructionPlot(visual), *work.buildings);
        for (const auto building : def.consumed_buildings) {
            if (building != -1 && work.buildings->buildings.HasBuilding(building))
                work.buildings->buildings.RemoveBuilding(building, work.remove_building, this);
        }
    }
    if (def.create_building != -1 && work.create_building) work.create_building(def.create_building);
    if (owner) {
        if (auto* events = owner->EditEvents()) events->local.project_advanced.Emit(index, city->GetID());
    }
    if (work.player_signal) work.player_signal(index);
    if (city && city->districts.world)
        city->districts.world->grants.game.GetSignals().project_completed.Emit(city, index);
    if (work.game_signal) work.game_signal(index);
    if (work.report) work.report(ProjectEvent::finished, index, visual);
    if (visual != -1 && work.buildings) work.buildings->buildings.RemoveBuilding(visual, work.remove_building, this);
    return true;
}

// Linux XP2 RVA 0x2859360
bool CityBuildQueue::CheckIfProjectFinished(const ProductionRules& rules, BuildProgressStatus& status) {
    status.finished = false;
    if (!Front() || Front()->item.kind != ProductionKind::project) return false;
    auto* work = effects.projects;
    const auto index = Front()->GetProjectType();
    status.cost = OrderCost(*this, Front()->item, rules);
    if (!Valid(projects_q8, index) || (work && !ProjectDefinitions::At(work->definitions, index))) return false;
    status.progress_q8 = projects_q8[index];
    status.finished = status.progress_q8 >= FromWhole(status.cost);
    if (work && work->definitions[index].IsOuterDefenseRepair()) {
        status.finished = false;
        const auto heal = Multiply(status.progress_q8, FromWhole(work->repair->heal));
        projects_q8[index] = 0;
        status.finished = work->repair->ApplyOuterDefenseHealing(heal);
    }
    if (!status.finished) return false;
    if (work && work->move_capital_project == index) move_capital(*this, work->move_capital);
    projects_q8[index] = 0;
    JustPopFront();
    previous_type_hash = work ? work->definitions[index].GetTypeHash() : rules.type_hash;
    if (work) PostCreateProject(index);
    return true;
}

// Linux XP2 RVA 0x2d57990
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

// Linux XP2 RVA 0x2d57aa0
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

// Linux XP2 RVA 0x285a4b0 (unit), 0x285a530 (building), 0x285a5b0 (district), 0x285a630 (project)
std::uint32_t CityBuildQueue::NumEntries(ProductionItem item) const noexcept {
    return static_cast<std::uint32_t>(std::ranges::count(entries, item, &BuildQueueNode::item));
}

// Linux XP2 RVA 0x285c210
bool CityBuildQueue::IsBuildingQueued(std::int32_t index) const noexcept {
    return NumEntries({ProductionKind::building, index}) != 0;
}

// Linux XP2 RVA 0x2854cd0 (unit), 0x284e3e0 (building), 0x2854ca0 (district), 0x2854d00 (project)
std::int32_t CityBuildQueue::GetCurrentProduction(ProductionKind kind) const noexcept {
    return !entries.empty() && entries.front().GetOrderType() == kind ? entries.front().item.index : -1;
}

// Linux XP2 RVA 0x2854d30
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

// Linux XP2 RVA 0x2854b20
std::uint32_t CityBuildQueue::GetPreviousProductionTypeHash() const noexcept {
    return previous_type_hash;
}

// Linux XP2 RVA 0x284f760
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
    case ProductionKind::building: return effects.buildings && effects.buildings->costs
        ? GetBuildingProductionCost(index) : costs.building(index, -1);
    case ProductionKind::district: return effects.districts ? GetDistrictProductionCost(index) : costs.district(index, -1);
    case ProductionKind::project: return effects.projects ? GetProjectProductionCost(index) : costs.project(index);
    }
    return 0;
}

// Linux XP2 RVA 0x2855c90 (unit), 0x2855c70 (building), 0x2855cb0 (district), 0x2855cd0 (project)
std::int32_t CityBuildQueue::GetProgress(ProductionItem item) const {
    return ProgressList(*this, item.kind).at(item.index) >> 8;
}

// Linux XP2 RVA 0x2858620 (unit), 0x2855db0 (building), 0x2858670 (district), 0x28586c0 (project)
bool CityBuildQueue::HasProductionProgress(ProductionItem item) const {
    const auto& list = ProgressList(*this, item.kind);
    return item.index >= 0 && static_cast<std::size_t>(item.index) < list.size()
        && list[item.index] > 0;
}

// Linux XP2 RVA 0x2855b20 (unit), 0x2853260 (building), 0x28535a0 (district), 0x2854730 (project)
std::int32_t CityBuildQueue::GetPercentComplete(ProductionItem item, std::int32_t cost) const {
    const auto stored = ProgressList(*this, item.kind).at(item.index);
    return Utilities::ComputePercentComplete(cost, Add(stored, overflow_q8));
}

// Linux XP2 RVA 0x28547f0
void CityBuildQueue::SetBuildingPercentComplete(
    std::int32_t index, std::int32_t cost, std::int32_t percent) {
    SetPercent(buildings_q8, index, cost, percent);
}

// Linux XP2 RVA 0x2854a60
void CityBuildQueue::SetDistrictPercentComplete(
    std::int32_t index, std::int32_t cost, std::int32_t percent) {
    SetPercent(districts_q8, index, cost, percent);
}

// Linux XP2 RVA 0x2855980
void CityBuildQueue::AddDistrictBuildingModifier(std::int32_t district, std::int32_t percent) {
    district_building_modifiers.push_back({district, percent});
}

// Linux XP2 RVA 0x28559a0
void CityBuildQueue::RemoveDistrictBuildingModifier(std::int32_t district, std::int32_t percent) {
    auto& list = district_building_modifiers;
    const auto match = std::ranges::find(list, DistrictBuildingModifier{district, percent});
    if (match != list.end()) {
        list.erase(match);
    }
}

// Linux XP2 RVA 0x28528c0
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
    std::int32_t yield_q8, std::int32_t adjustment_q8, std::int32_t feature) const {
    if (item.index < 0) {
        return 0;
    }
    const auto stored = ProgressList(*this, item.kind).at(item.index);
    auto rate = yield_q8;
    switch (item.kind) {
    case ProductionKind::unit:
        rate = Multiply(rate, Add(effects.units ? GetUnitProductionMultiplier(item.index)
                                               : rules.multiplier_q8, adjustment_q8));
        break;
    case ProductionKind::building: {
        const auto modifiers = BuildingModifiers(*this, item.index, rules);
        rate = Multiply(rate, Add(modifiers.multiplier_q8, adjustment_q8));
        rate = ApplyPrerequisiteDistrict(rate, modifiers, *this);
        rate = ApplyPlotModifiers(rate, modifiers, false);
        break;
    }
    case ProductionKind::district: {
        const auto modifiers = DistrictModifiers(*this, item.index, rules);
        rate = ApplyPlotModifiers(rate, modifiers, true);
        rate = Multiply(rate, modifiers.multiplier_q8);
        if (adjustment_q8 != 0) {
            rate = Multiply(rate, adjustment_q8);
        }
        break;
    }
    case ProductionKind::project:
        rate = Multiply(Multiply(rate, effects.projects ? GetProjectProductionMultiplier(item.index)
                                                         : rules.multiplier_q8), Add(one, adjustment_q8));
        break;
    }
    const auto cost = OrderCost(*this, item, rules, feature);
    return Utilities::ComputeTurnsLeft(cost, Add(stored, overflow_q8), rate);
}

// Linux XP2 RVA 0x2854d60
std::int32_t CityBuildQueue::GetTurnsLeft(const ProductionRules& rules, std::int32_t yield_q8) const {
    return HasOrdinaryFront(*this) ? GetTurnsLeft(entries.front().item, rules, yield_q8) : -1;
}

// Linux XP2 RVA 0x2863e90
std::int32_t CityBuildings::GetBuildingLocation(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < entries.size() ? entries[index].location : -1;
}

// Linux XP2 RVA 0x2863f50
void CityBuildings::SetBuildingLocation(std::int32_t index, std::int32_t plot,
    const BuildingProduction* production) {
    if (!Valid(entries, index)) return;
    const auto old = entries[index].location;
    const auto location = static_cast<std::int16_t>(plot);
    if (old == location) return;
    entries[index].location = location;
    if (!production || !Valid(production->definitions, index)) return;
    const auto& def = production->definitions[index];
    auto* sites = production->wonders;
    if (plot != -1) {
        if (def.capital) {
            auto* game = sites ? &sites->world.builder.game : production->game;
            auto* city = sites ? &sites->city : production->city;
            if (!game || !city) throw std::invalid_argument("missing capital placement context");
            game->SetAsCapital(*city, true);
        }
        if (production->great_works) {
            if (!production->slot_rules) throw std::invalid_argument("missing Great Work slot rules");
            production->great_works->AddGreatWorkSlots(index, *production->slot_rules);
        }
    }
    if (!def.requires_placement) return;
    if (!sites) throw std::invalid_argument("missing wonder placement context");
    auto& world = sites->world;
    const auto& rules = world.builder.yields;
    const auto owner = sites->city.key.owner;
    if (old != -1 && Valid(rules.plots, old) && rules.plots[old].wonder == index)
        world.SetWonderType(rules.map.GetPlot(old), -1, owner);
    if (plot != -1) world.SetWonderType(rules.map.GetPlot(plot), index, owner);
}

// Linux XP2 RVA 0x2864270
void CityBuildings::SetBuildingLocation(std::int32_t index, PlotCoord location, const Map& map,
    const BuildingProduction* production) {
    if (!location.IsValid()) return;
    if (const auto* plot = map.GetPlot(location)) SetBuildingLocation(index, plot->index, production);
}

// Linux XP2 RVA 0x28631a0
void CityBuildings::Reset(std::size_t count, std::span<const UnitBuildingPrerequisite> prerequisites,
    CityYields* yields, relics::Buildings* slots) {
    entries.assign(count, {});
    if (yields) {
        yields->modifiers.clear();
        yields->adjustments.clear();
        yields->city_states.clear();
        yields->wonder_changes.clear();
    }
    if (slots) {
        slots->works.clear(); // The extra-slot vector survives reset.
        slots->city.great_works = 0;
    }
    if (yields) yields->features.clear();
    names.clear();
    for (auto row : prerequisites) {
        const auto supported = static_cast<std::int16_t>(row.supported);
        if (supported != -1 && row.building != -1) entries.at(row.building).units_supported = supported;
    }
}

// Linux XP2 RVA 0x2863bf0
void CityBuildings::Initialize(found_city::Record& city, std::size_t count,
    std::span<const UnitBuildingPrerequisite> prerequisites, CityYields* yields, relics::Buildings* slots) {
    parent = &city;
    Reset(count, prerequisites, yields, slots);
}

// Linux XP2 RVA 0x2869290
found_city::Record& CityBuildings::EditCity() {
    if (!parent) throw std::logic_error("City buildings require a parent city");
    return *parent;
}

// Linux XP2 RVA 0x28692a0
const found_city::Record& CityBuildings::GetCity() const {
    if (!parent) throw std::logic_error("City buildings require a parent city");
    return *parent;
}

// Linux XP2 RVA 0x2863e60
void CityBuildings::DoFoundCity() {}

// Linux XP2 RVA 0x2863ed0
bool CityBuildings::HasAnyWonders(std::span<const BuildingDefinition> definitions) const {
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i)
        if (GetBuildingLocation(i) >= 0 && definitions[i].rules.wonder) return true;
    return false;
}

// Linux XP2 RVA 0x2864660
std::uint32_t CityBuildings::GetNumBuildings(std::span<const BuildingDefinition> definitions) const {
    std::uint32_t count = 0;
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i)
        if (!definitions[i].rules.wonder && HasBuilding(i)) ++count;
    return count;
}

// Linux XP2 RVA 0x2864760
std::int32_t CityBuildings::GetNumWonders(std::span<const BuildingDefinition> definitions) const {
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i)
        if (definitions[i].rules.wonder && HasBuilding(i)) ++count;
    return count;
}

// Linux XP2 RVA 0x2864880
void CityBuildings::CopyBuildings(city_transfer::BuildingEntry&& source, relics::Buildings& slots,
    CityYields* yields) {
    entries = std::move(source.buildings.entries);
    slots.works = std::move(source.works);
    slots.extra = std::move(source.extra);
    names = std::move(source.buildings.names);
    if (yields) {
        yields->modifiers = std::move(source.modifiers);
        yields->adjustments = std::move(source.adjustments);
    }
}

// Linux XP2 RVA 0x28bcf50
void CityBuildings::SetEraCreated(std::int32_t index, std::int32_t era) {
    entries.at(index).era_created = static_cast<std::int16_t>(era);
}

// Linux XP2 RVA 0x2863e70
bool CityBuildings::HasBuilding(std::int32_t index) const noexcept {
    return GetBuildingLocation(index) >= 0;
}

// Linux XP2 RVA 0x2864b60
bool CityBuildings::IsPillaged(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < entries.size() && entries[index].pillaged;
}

// Linux XP2 RVA 0x2864540
std::uint32_t CityBuildings::GetBuildingsAtLocation(std::int32_t plot, std::vector<std::int32_t>& result) const {
    result.clear();
    for (std::int32_t type = 0; type < std::ssize(entries); ++type)
        if (GetBuildingLocation(type) == plot) result.push_back(type);
    return static_cast<std::uint32_t>(result.size());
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
    return Type(ProductionKind::building);
}

// Linux XP2 RVA 0x284e3e0
std::int32_t CityBuildQueue::GetCurrentProductionBuilding() const noexcept {
    const auto* order = Front();
    return order && order->GetOrderType() == ProductionKind::building ? order->GetBuildingType() : -1;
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
        if (effects.buildings) effects.buildings->OnBuildingRemoved(index, plot, false);
        if (work.remove) work.remove(index, plot);
        if (!work.shutting_down && work.report) work.report(BuildingEvent::removed, index, plot, 0);
        if (auto* wonder = effects.buildings ? effects.buildings->wonders : nullptr) {
            auto& world = wonder->world;
            if (world.builder.yields.plots.at(plot).wonder == index)
                world.SetWonderType(world.builder.yields.map.GetPlot(plot), -1, wonder->city.key.owner);
        } else if (work.wonder && work.wonder(plot) == index && work.clear_wonder) {
            work.clear_wonder(plot);
        }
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

// Linux XP2 RVA 0x28853c0
std::int32_t DistrictProduction::GetPrereqDistrictPlotID(std::int32_t district) const {
    district = player.GetDistrictIndex(district);
    if (district == -1) return -1;
    for (const auto* record : districts) {
        if (record && record->state.complete &&
            world.defs.AreSameOrReplacement(record->state.type, district)) return record->plot;
    }
    return -1;
}

// Linux XP2 RVA 0x2886100
bool DistrictProduction::HasPrereqDistrict(std::int32_t district) const {
    return GetPrereqDistrictPlotID(district) != -1;
}

// Linux XP2 RVA 0x2886110
bool DistrictProduction::HasPrereqDistrictAt(std::int32_t district, std::int32_t plot) const {
    district = player.GetDistrictIndex(district);
    if (district == -1) return false;
    // The plot-specific query omits the completion test.
    for (const auto* record : districts) {
        if (record && world.defs.AreSameOrReplacement(record->state.type, district) &&
            record->plot == plot) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28861c0
bool DistrictProduction::HasPrereqDistrictAt(std::int32_t district, PlotCoord location) const {
    return HasPrereqDistrictAt(district, world.map.GetPlotIndex(location));
}

// Linux XP2 RVA 0x2852980
bool CityBuildQueue::PreCreateBuilding(std::int32_t index, std::int32_t requested_plot,
    const ProductionRules& rules, const BuildingCompletion& completion) {
    if (!completion.work) return false;
    const auto* production = effects.buildings;
    const bool bound = production && Valid(production->definitions, index);
    if (bound ? production->definitions[index].requires_placement : rules.wonder) {
        auto* wonder = production ? production->wonders : nullptr;
        return wonder && wonder->Start(index, requested_plot, *completion.work);
    }
    const auto& work = *completion.work;
    auto plot = work.center;
    if (bound && production->wonders) {
        const auto& sites = *production->wonders;
        plot = sites.world.builder.yields.map.GetPlotIndex(sites.city.identity.location);
    } else if (bound && production->city && production->game && production->game->grants.game.map) {
        plot = production->game->grants.game.map->GetPlotIndex(production->city->identity.location);
    }
    if (rules.prerequisite_district != -1) {
        const auto district = rules.prerequisite_district;
        if (const auto* live = effects.districts) {
            if (!live->HasPrereqDistrict(district)) return false;
            if (requested_plot >= 0 && !live->HasPrereqDistrictAt(district, requested_plot)) return false;
            plot = requested_plot < 0 ? live->GetPrereqDistrictPlotID(district) : requested_plot;
        } else {
            const auto plots = work.district_plots;
            if (plots.empty()) return false;
            if (requested_plot >= 0 && std::ranges::find(plots, requested_plot) == plots.end()) return false;
            plot = requested_plot < 0 ? plots.front() : requested_plot;
        }
    }
    if (plot < 0 || static_cast<std::size_t>(index) >= construction_plots.size()) return false;
    auto conflict = -1;
    for (auto other : work.exclusive) {
        if (GetConstructionPlot(other) == plot) {
            conflict = other;
            break;
        }
    }
    if (work.religious && bound && work.religious_buildings.empty()) {
        for (std::size_t i = 0; i < production->definitions.size(); ++i) {
            const auto* other = production->definitions[i].completion;
            const auto type = static_cast<std::int32_t>(i);
            if (type != index && other && other->work && other->work->religious &&
                GetConstructionPlot(type) == plot) {
                conflict = type;
                break;
            }
        }
    } else if (work.religious) {
        for (auto other : work.religious_buildings) {
            if (other != index && GetConstructionPlot(other) == plot) {
                conflict = other;
                break;
            }
        }
    }
    if (conflict != -1) {
        const auto* other = production && Valid(production->definitions, conflict)
            ? production->definitions[conflict].completion : nullptr;
        JustRemoveBuilding(conflict, other && other->work ? *other->work : work);
    }
    if (conflict != -1 || GetConstructionPlot(index) == -1) {
        const bool is_new = conflict != -1 || !completion.buildings.HasBuilding(index);
        SetConstructionPlot(index, plot);
        if (production) production->OnConstructionChanged(index, plot, 0, is_new);
        if (work.place) work.place(index, plot, is_new);
        if (work.report) {
            work.report(is_new ? BuildingEvent::started : BuildingEvent::plot_progress, index, plot, 0);
        }
    }
    if (!work.visibility_disabled && work.revealed) {
        const auto state = work.revealed(plot);
        if (state && work.report) work.report(BuildingEvent::revealed, index, plot, state);
    }
    return true;
}

// Linux XP2 RVA 0x2705c80
PurchaseYield PlayerUnitProduction::GetBannedProductionYield() const noexcept {
    return banned;
}

// Linux XP2 RVA 0x285f7c0
PurchaseYield PlayerUnitProduction::GetFavoredProductionYield() const noexcept {
    return favored;
}

// Linux XP2 RVA 0x285f7d0
std::int32_t PlayerUnitProduction::GetFavoredProductionYieldModifier() const noexcept {
    return favored_modifier_q8;
}

// Linux XP2 RVA 0x2ba5960
std::int32_t PlayerUnitProduction::GetCost(std::int32_t index) const {
    return entries.at(index).cost;
}

bool UnitTraining::SettlerConsumesPopulation() const {
    return population_source ? population_source->GetSettlerConsumePop() : settler_consume_pop;
}

// Linux XP2 RVA 0x2705c90
std::int32_t UnitTraining::GetPopulationUnitCreated(std::int32_t index) const noexcept {
    const auto values = population_source ? std::span<const std::int32_t>(population_source->population_unit_created)
                                          : population_unit_created;
    return Valid(values, index) ? values[index] : 0;
}

// Linux XP2 RVA 0x28557c0
std::int32_t CityBuildQueue::GetUnitCorpsProductionCost(std::int32_t index) const {
    if (!effects.units || !Valid(effects.units->definitions, index)) return -1;
    const auto base = effects.units->player.GetCost(index);
    const auto cost = Add(base, base);
    return Subtract(cost, Multiply(GetCorpsArmiesProductionDiscount(index), FromWhole(cost)) >> 8);
}

// Linux XP2 RVA 0x2855860
std::int32_t CityBuildQueue::GetUnitArmyProductionCost(std::int32_t index) const {
    if (!effects.units || !Valid(effects.units->definitions, index)) return -1;
    const auto base = effects.units->player.GetCost(index);
    const auto cost = Add(base, Add(base, base));
    return Subtract(cost, Multiply(GetCorpsArmiesProductionDiscount(index), FromWhole(cost)) >> 8);
}

// Linux XP2 RVA 0x28553d0
std::int32_t CityBuildQueue::GetUnitProductionCost(std::int32_t index, std::int32_t formation) const {
    if (!effects.units || !Valid(effects.units->definitions, index)) return 0;
    const auto& player = effects.units->player;
    std::int32_t cost;
    switch (formation) {
    case -1: case 0: cost = player.GetCost(index); break;
    case 1: cost = GetUnitCorpsProductionCost(index); break;
    case 2: cost = GetUnitArmyProductionCost(index); break;
    default: return 0;
    }
    if (cost > 0 && effects.units->definitions[index].formation_class != 2 &&
        player.GetFavoredProductionYield() == PurchaseYield::production) {
        cost = Subtract(cost, Multiply(player.GetFavoredProductionYieldModifier(), FromWhole(cost)) >> 8);
    }
    return cost;
}

// Linux XP2 RVA 0x285a170
void CityBuildQueue::CheckActiveProduction() {
    if (effects.delayed_death) return;
    DoNewFrontCheck();
    CheckProduction();
}

// Linux XP2 RVA 0x285bea0
bool CityBuildQueue::CreateBuilding(std::int32_t index, std::int32_t plot, std::int32_t percent,
    bool replace, bool salvage) {
    const auto* production = effects.buildings;
    if (!production) return false;
    if (replace) index = BuildBuilding(*production, index);
    if (!Valid(production->definitions, index)) return false;
    const auto& def = production->definitions[index];
    if (!def.completion || !def.completion->work) return false;
    const auto& work = *def.completion->work;
    bool recheck = false, completed = false;
    std::int32_t saved = 0;
    if (percent >= 100 && IsBuildingQueued(index)) {
        if (salvage) saved = buildings_q8.at(index);
        recheck = JustRemoveBuilding(index, work);
    }
    if (PreCreateBuilding(index, plot, def.rules, *def.completion)) {
        if (percent >= 100) {
            if (salvage) overflow_q8 = Add(overflow_q8, saved);
            completed = PostCreateBuilding(index, plot, *def.completion);
            const auto front = GetCurrentProductionBuilding();
            ConstructionResults result;
            if (completed && front != -1 && !CanConstruct(front, result)) {
                PopFront();
                recheck = true;
            }
        } else {
            percent = std::max(0, percent);
            SetBuildingPercentComplete(index, GetBuildingProductionCost(index), percent);
            const auto site = GetConstructionPlot(index);
            if (site >= 0) {
                production->OnConstructionChanged(index, site, percent, false);
                if (work.update) work.update(index, site, percent);
                if (work.report) work.report(BuildingEvent::plot_progress, index, site, percent);
            }
        }
    }
    if (recheck) CheckActiveProduction();
    return completed;
}

// Linux XP2 RVA 0x285c800
bool CityBuildQueue::CreateDistrict(std::int32_t index, std::int32_t plot, std::int32_t percent) {
    auto* work = effects.districts;
    if (!work || !Valid(work->player.definitions, index) || !PreCreateDistrict(index, plot)) return false;
    if (percent < 100) {
        if (!work->GetDistrict(index)) return false;
        const auto cost = GetDistrictProductionCost(index);
        // 0x285c971 divides cost * 100 by percent, unlike the building setter.
        const auto product = static_cast<std::int32_t>(std::int64_t{cost} * 100);
        districts_q8.at(index) = percent > 0 ? FromWhole(product / percent) : 0;
        if (work->report) work->report(DistrictEvent::plot_progress, index, plot, std::max(0, percent));
        return false;
    }
    if (!PostCreateDistrict(index, plot, false)) return false;
    districts_q8.at(index) = 0;
    const auto front = GetCurrentProduction(ProductionKind::district);
    if (front != -1 && !CanZoneFront(front, plot)) {
        PopFront();
        CheckProduction();
        if (work->report) work->report(DistrictEvent::front, -1, -1, -1);
    }
    return true;
}

// Linux XP2 RVA 0x2422f70
void PlayerUnitProduction::ChangeProductionModifier(std::int32_t index, std::int32_t percent) {
    auto& factor = entries.at(index).multiplier_q8;
    factor = Add(factor, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x21c1290
std::int32_t PlayerUnitProduction::GetUnitProductionMultiplier(std::int32_t index) const {
    return entries.at(index).multiplier_q8;
}

// Linux XP2 RVA 0x2d52630
TagRepository TagRepository::Construct(std::span<const TypeRow> types,
    std::span<const std::string> vocabularies, std::span<const TagRow> tags, std::span<const Link> links) {
    TagRepository result;
    result.type_names.reserve(types.size());
    result.type_kinds.reserve(types.size());
    result.hash_types.reserve(types.size());
    for (const auto& row : types) {
        result.hash_types.emplace_back(row.hash, static_cast<Id>(result.type_names.size()));
        result.type_names.push_back(row.name);
        result.type_kinds.push_back(row.kind);
    }
    std::ranges::sort(result.hash_types);
    result.vocabularies.assign(vocabularies.begin(), vocabularies.end());
    for (const auto& row : tags) {
        if (!row.name || !row.vocabulary) continue;
        const auto range = std::ranges::equal_range(vocabularies, row.vocabulary);
        if (range.empty()) continue;
        result.tag_names.emplace_back(row.name);
        result.tag_vocabularies.push_back(static_cast<Id>(range.begin() - vocabularies.begin()));
    }
    result.type_tags.reserve(links.size());
    result.tag_types.reserve(links.size());
    for (const auto& row : links) {
        if (!row.type || !row.tag) continue;
        Id type, tag;
        if (!result.GetTypeIndex(row.type, type) || !result.GetTagIndex(row.tag, tag)) continue;
        result.type_tags.emplace_back(type, tag);
        result.tag_types.emplace_back(tag, type);
    }
    std::ranges::sort(result.type_tags);
    std::ranges::sort(result.tag_types);
    return result;
}

// Linux XP2 RVA 0x2d52d40
bool TagRepository::GetTypeIndex(const char* name, Id& index) const {
    const auto range = std::ranges::equal_range(type_names, name);
    if (range.empty()) return false;
    index = static_cast<Id>(range.begin() - type_names.begin());
    return true;
}

// Linux XP2 RVA 0x2d52da0
bool TagRepository::GetTagIndex(const char* name, Id& index) const {
    const auto range = std::ranges::equal_range(tag_names, name);
    if (range.empty()) return false;
    index = static_cast<Id>(range.begin() - tag_names.begin());
    return true;
}

// Linux XP2 RVA 0x2d52f70
bool TagRepository::GetTagLookupId(const char* name, Id& index) const {
    return GetTagIndex(name, index);
}

// Linux XP2 RVA 0x2d531d0
bool TagRepository::GetTypeIndex(Id hash, Id& index) const {
    const auto range = std::ranges::equal_range(hash_types, hash, {}, &Pair::first);
    if (range.empty()) return false;
    index = range.begin()->second;
    return true;
}

// Linux XP2 RVA 0x2d53230
std::span<const TagRepository::Pair> TagRepository::GetTypeTagRange(Id index) const {
    return std::ranges::equal_range(type_tags, index, {}, &Pair::first);
}

// Linux XP2 RVA 0x2d53390
bool TagRepository::HasTag(Id hash, Id tag) const {
    Id type;
    if (!GetTypeIndex(hash, type)) return false;
    const auto range = GetTypeTagRange(type);
    return std::ranges::find(range, tag, &Pair::second) != range.end();
}

// Linux XP2 RVA 0x2d533e0
bool TagRepository::HasTag(Id hash, const char* tag) const {
    Id index = 0;
    return GetTagLookupId(tag, index) && HasTag(hash, index);
}

// Linux XP2 RVA 0x2d53420
bool TagRepository::HasTag(Id hash, const std::string& tag) const {
    Id index = 0;
    return GetTagLookupId(tag.c_str(), index) && HasTag(hash, index);
}

// Linux XP2 RVA 0x2d53470
bool TagRepository::HasTag(const char* type, Id tag) const {
    Id index;
    if (!GetTypeIndex(type, index)) return false;
    const auto range = GetTypeTagRange(index);
    return std::ranges::find(range, tag, &Pair::second) != range.end();
}

// Linux XP2 RVA 0x2d534c0
bool TagRepository::HasTag(const char* type, const char* tag) const {
    Id index = 0;
    return GetTagLookupId(tag, index) && HasTag(type, index);
}

// Linux XP2 RVA 0x2d53510
bool TagRepository::HasTag(const char* type, const std::string& tag) const {
    Id index = 0;
    return GetTagLookupId(tag.c_str(), index) && HasTag(type, index);
}

// Linux XP2 RVA 0x2421070
void PlayerUnitProduction::ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) {
    auto& copies = entries.at(index).extra_copies;
    copies = Add(copies, delta);
}

// Linux XP2 RVA 0x2ba60b0
void PlayerUnitProduction::ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta,
    std::span<const TrainingDefinition> definitions, const TagRepository& tags) {
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (!tags.HasTag(definitions[i].hash, tag)) continue;
        auto& copies = entries.at(i).extra_copies;
        copies = Add(copies, delta);
    }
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

// Linux XP2 RVA 0x241f940
void CityBuildQueue::ChangeBuildingProductionModifier(std::int32_t index, std::int32_t percent) {
    auto& factor = building_multipliers_q8.at(index);
    factor = Add(factor, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x241fa20
void CityBuildQueue::ChangeDistrictProductionModifier(std::int32_t index, std::int32_t percent) {
    auto& factor = district_multipliers_q8.at(index);
    factor = Add(factor, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x241fa80
void CityBuildQueue::ChangeProjectProductionModifier(std::int32_t index, std::int32_t percent) {
    if (index == -1) return;
    auto& factor = project_multipliers_q8.at(index);
    factor = Add(factor, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x241f9d0
void CityBuildQueue::ChangeDistrictProductionModifier(std::int32_t percent) noexcept {
    district_q8 = Add(district_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2422310
void CityBuildQueue::ChangeRiverDistrictProductionModifier(std::int32_t percent) noexcept {
    river_district_q8 = Add(river_district_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2422360
void CityBuildQueue::ChangeRiverWonderProductionModifier(std::int32_t percent) noexcept {
    river_wonder_q8 = Add(river_wonder_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x24232e0
void CityBuildQueue::ChangeWonderProductionModifier(std::int32_t percent) noexcept {
    wonder_q8 = Add(wonder_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2428300
void CityBuildQueue::ChangeBuildingProductionModifier(std::int32_t percent) noexcept {
    building_q8 = Add(building_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2428340
void CityBuildQueue::ChangeBuildingNonWonderProductionModifier(std::int32_t percent) noexcept {
    non_wonder_q8 = Add(non_wonder_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x24283a0
void CityBuildQueue::ChangeCityUnitProductionModifier(std::int32_t percent) noexcept {
    city_unit_q8 = Add(city_unit_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242ad80
void CityBuildQueue::ChangeAdjacentCityRiverBuildingProductionModifier(std::int32_t percent) noexcept {
    adjacent_city_river_building_q8 = Add(adjacent_city_river_building_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242add0
void CityBuildQueue::ChangeAdjacentCityRiverDistrictProductionModifier(std::int32_t percent) noexcept {
    adjacent_city_river_district_q8 = Add(adjacent_city_river_district_q8, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242b630
void CityBuildQueue::ChangeDistrictAdjacentNaturalWonderProductionModifier(std::int32_t percent, std::int32_t feature) {
    auto& factor = district_feature_multipliers_q8.at(feature);
    factor = Add(factor, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x285f600
std::int32_t CityBuildQueue::GetBuildingProductionMultiplier(std::int32_t index) const {
    return building_multipliers_q8.at(index);
}

// Linux XP2 RVA 0x285f5e0
std::int32_t CityBuildQueue::GetBuildingNonWonderProductionModifier() const noexcept {
    return non_wonder_q8;
}

// Linux XP2 RVA 0x285f880
std::int32_t CityBuildQueue::GetAdjacentCityRiverBuildingProductionMultiplier() const noexcept {
    return adjacent_city_river_building_q8;
}

// Linux XP2 RVA 0x289c270
std::int32_t CityBuildQueue::GetCityUnitProductionModifier() const noexcept {
    return city_unit_q8;
}

// Linux XP2 RVA 0x289c2a0
std::int32_t CityBuildQueue::GetDistrictProductionModifier() const noexcept {
    return district_q8;
}

// Linux XP2 RVA 0x289c2d0
std::int32_t CityBuildQueue::GetBuildingProductionModifier() const noexcept {
    return building_q8;
}

// Linux XP2 RVA 0x28527b0
std::int32_t CityBuildQueue::GetAdjacentCityRiverBuildingProductionMultiplierCalculated(std::int32_t index) const {
    const auto multiplier = GetAdjacentCityRiverBuildingProductionMultiplier();
    if (multiplier <= one || !effects.districts) return one;
    const auto& work = *effects.districts;
    const auto& map = work.world.map;
    const auto* plot = map.GetPlot(GetConstructionPlot(index));
    if (!plot || !map.GetPlot(work.center) || map.GetPlotDistance(work.center, plot->index) != 1) return one;
    const auto direction = map.GetDirectionToPlot(work.center, plot->index);
    return work.river_crossing && work.river_crossing(direction) ? multiplier : one;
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

// Linux XP2 RVA 0x28588f0
void CityBuildQueue::ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta) {
    const auto* training = effects.units;
    if (!training || !training->tags) throw std::invalid_argument("missing unit tag repository");
    for (std::size_t i = 0; i < training->definitions.size(); ++i) {
        if (!training->tags->HasTag(training->definitions[i].type.c_str(), tag)) continue;
        auto& copies = unit_modifiers.at(i).extra_copies;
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
        const auto discount = GetCorpsArmiesProductionDiscount(index);
        cost = Subtract(cost, Multiply(discount, FromWhole(cost)) >> 8);
    }
    const auto reduction = Multiply(strategic_resource_modifier_q8, FromWhole(cost));
    // FixedPointT::Round adds fraction bit 7 to the arithmetic whole part.
    return std::max(1, Subtract(cost, (reduction >> 8) + ((reduction >> 7) & 1)));
}

// Linux XP2 RVA 0x285a1a0
void CityBuildQueue::RemoveReservedResources(const BuildQueueNode* node) {
    if (!node) return;
    if (node->item.kind == ProductionKind::building && effects.buildings) {
        const auto index = node->GetBuildingType();
        const auto& production = *effects.buildings;
        if (!production.major || !Valid(production.definitions, index) || HasProductionProgress(node->item)) return;
        const auto* completion = production.definitions[index].completion;
        if (completion && completion->work) {
            ForBuildingCosts(*completion->work, index, [](auto& stock, auto resource, auto amount) {
                stock.ChangeReservedResourceAmount(resource, Subtract(0, amount));
            });
        }
        return;
    }
    if (node->item.kind == ProductionKind::project && effects.projects) {
        const auto index = node->GetProjectType();
        if (index != -1 && effects.projects->major && !HasProductionProgress(node->item)) {
            ForProjectCosts(*effects.projects, index, [](auto& stock, auto resource, auto amount) {
                stock.ChangeReservedResourceAmount(resource, Subtract(0, amount));
            });
        }
        return;
    }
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

namespace {
// Share the table with starting grants and placement when the player exists.
std::vector<std::int32_t>& BuildUnits(const UnitTraining& training) {
    const auto* live = training.creation;
    return live ? live->grants.players.at(live->owner).build_units : training.player.build_units;
}

bool KnowsTech(const UnitTraining& training, std::int32_t id) {
    if (training.has_tech) return training.has_tech(id);
    const auto* live = training.creation;
    return live && live->grants.players.at(live->owner).techs.HasTech(live->grants.techs, id);
}

bool KnowsCivic(const UnitTraining& training, std::int32_t id) {
    if (training.has_civic) return training.has_civic(id);
    const auto* live = training.creation;
    return live && live->grants.players.at(live->owner).culture.HasCivic(live->grants.civics, id);
}

std::uint32_t TrainingProperty(std::uint32_t level) {
    switch (level) {
    case initialization::major: return 0x029fc499;
    case initialization::barbarian: return 0x36816838;
    case initialization::free_cities: return 0xa536e7ce;
    case religion::minor_level: return 0xcfccbbbe;
    default: return 0;
    }
}
} // namespace

// Linux XP2 RVA 0x2ba5830
bool PlayerUnitProduction::FindFreePass(std::int32_t index) const {
    return std::ranges::find(free_passes, index) != free_passes.end();
}

// Linux XP2 RVA 0x2ba2a30
void UnitTraining::SetCanEverTrain(const TrainingTraits& traits) const {
    auto& table = BuildUnits(*this);
    table.assign(definitions.size(), -1);
    const auto property = TrainingProperty(traits.level);
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        const auto index = static_cast<std::int32_t>(i);
        if (player.FindFreePass(index)) {
            table[i] = index;
            continue;
        }
        if (table[i] != -1) continue;
        table[i] = index;
        const auto& def = definitions[i];
        if (const auto it = def.properties.find(property);
            property && it != def.properties.end() && !it->second) table[i] = -1;
        if (!def.can_train || (def.found_city && !traits.can_found_cities)) {
            table[i] = -1;
            continue;
        }
        if (def.trait == -1) continue;
        table[i] = -1;
        const auto has_trait = [&](const auto& ids) {
            return std::ranges::find(ids, def.trait) != ids.end();
        };
        if (!(traits.level == initialization::barbarian && def.allow_barbarians) &&
            !has_trait(traits.civilization) && !std::ranges::any_of(traits.leaders, has_trait)) continue;
        table[i] = index;
        for (const auto base : def.replaces) {
            if (base != -1) table.at(base) = index;
        }
    }
}

// Linux XP2 RVA 0x21c10a0
bool UnitTraining::CanEverTrain(std::int32_t index) const {
    if (!Valid(definitions, index)) return false;
    const auto& table = BuildUnits(*this);
    return table.empty() ? !creation : Valid(table, index) && table[index] == index;
}

// Linux XP2 RVA 0x285fa00
bool PlayerUnitProduction::IsBuildDisabled(std::int32_t index) const {
    return Valid(build_disabled, index) && build_disabled[index];
}

// Linux XP2 RVA 0x2bf4560
bool UnitTraining::IsUnitObsolete(std::int32_t index) const {
    if (!Valid(definitions, index)) return false;
    const auto& def = definitions[index];
    return (def.mandatory_obsolete_tech != -1 && KnowsTech(*this, def.mandatory_obsolete_tech)) ||
           (def.mandatory_obsolete_civic != -1 && KnowsCivic(*this, def.mandatory_obsolete_civic)) ||
           (def.obsolete_tech != -1 && KnowsTech(*this, def.obsolete_tech)) ||
           (def.obsolete_civic != -1 && KnowsCivic(*this, def.obsolete_civic));
}

// Linux XP2 RVA 0x2bf4650
std::int32_t UnitTraining::HasAvailableReplacementForUnit(std::int32_t index) const {
    if (!Valid(definitions, index)) return -1;
    for (const auto type : definitions[index].replaced_by) {
        if (type == -1 || !CanEverTrain(type)) continue;
        // Failure here ends the search, even when a later row is unlocked.
        return HasPrerequisites(definitions[type]) ? type : -1;
    }
    return -1;
}

namespace {
std::size_t UnlockSlot(bool land, bool corps) {
    return (land ? 0 : 2) + (corps ? 0 : 1);
}
} // namespace

// Linux XP2 RVA 0x2ba6950
std::int32_t PlayerUnitProduction::GetCorpsArmyUnlockCivic(bool land, bool corps) const {
    return unlock_civics[UnlockSlot(land, corps)];
}

// Linux XP2 RVA 0x2ba6990
void PlayerUnitProduction::SetCorpsArmyUnlockCivic(bool land, bool corps, std::int32_t civic) {
    unlock_civics[UnlockSlot(land, corps)] = civic;
}

// Linux XP2 RVA 0x2ba69d0
std::int32_t PlayerUnitProduction::GetCorpsArmyUnlockTech(bool land, bool corps) const {
    return unlock_techs[UnlockSlot(land, corps)];
}

// Linux XP2 RVA 0x2ba6a10
void PlayerUnitProduction::SetCorpsArmyUnlockTech(bool land, bool corps, std::int32_t tech) {
    unlock_techs[UnlockSlot(land, corps)] = tech;
}

// Linux XP2 RVA 0x2bf4770
bool UnitTraining::CanFormMilitaryFormation(std::int32_t domain, std::int32_t formation,
    const FormationUnit* unit) const {
    if (domain != 0 && domain != 2) return false;
    if (formation == 1 || formation == 2) {
        const auto civic = player.GetCorpsArmyUnlockCivic(domain == 2, formation == 1);
        const auto tech = player.GetCorpsArmyUnlockTech(domain == 2, formation == 1);
        if (civic != -1 && !KnowsCivic(*this, civic)) return false;
        if (tech != -1 && !KnowsTech(*this, tech)) return false;
    }
    if (!unit) return true;
    if (!unit->combat || unit->air_slots > 0 || unit->domain == 1) return false;
    const auto* def = Valid(definitions, unit->type) ? &definitions[unit->type] : nullptr;
    if (def && !def->can_form_military_formation) return false;
    if (formation == 1 && unit->formation == 1) return false;
    if ((formation == 1 || formation == 2) && unit->formation == 2) return false;
    if (def && def->use_max_melee_trained_strength) return false;
    return unit->can_move && !unit->levied;
}

// Linux XP2 RVA 0x285fb30
std::int32_t CityBuildQueue::GetCorpsArmiesProductionDiscount(std::int32_t index) const {
    return unit_modifiers.at(index).formation_discount_q8;
}

// Linux XP2 RVA 0x2855cf0
bool CityBuildQueue::IsValidDomainForUnit(std::int32_t index) const {
    const auto* training = effects.units;
    if (!training || !Valid(training->definitions, index)) return false;
    if (training->definitions[index].domain != 0) return true;
    if (training->creation)
        return training->creation->CanBuildUnitsOfDomain(effects.districts, 0, training->sea_domain_valid);
    return (effects.districts && effects.districts->HasDistrictOfMilitaryDomain(0)) ||
           training->sea_domain_valid;
}

// Linux XP2 RVA 0x24214e0
void CityBuildings::ChangeNumUnitsSupported(std::int32_t index, std::int32_t delta) {
    auto& count = entries.at(index).units_supported;
    count = static_cast<std::int16_t>(count + static_cast<std::int16_t>(delta));
}

// Linux XP2 RVA 0x1fe2700
std::int32_t CityBuildings::GetNumUnitsSupported(std::int32_t index) const {
    return entries.at(index).units_supported;
}

// Linux XP2 RVA 0x2ba6160
std::int32_t UnitTraining::GetNumUnitsFromCity(std::int32_t type, std::uint32_t home_city) const {
    if (!creation) return 0;
    std::int32_t count = 0;
    for (const auto& [id, unit] : creation->grants.players.at(creation->owner).units) {
        if (unit.type == type && unit.GetArchaeology().GetHomeCityID() == home_city) count = Add(count, 1);
    }
    return count;
}

// Linux XP2 RVA 0x21d6390
std::int32_t PlayerUnitProduction::GetSpyCapacity() const {
    return espionage ? espionage->capacity : spy_capacity;
}

// Linux XP2 RVA 0x28860b0
bool DistrictProduction::IsOccupiedByEnemy(const DistrictWork* district) const {
    if (!district) return false;
    if (district_occupied) return district_occupied(district->GetType());
    return occupied_by_enemy && occupied_by_enemy(district->plot, true);
}

// Linux XP2 RVA 0x2886040
bool DistrictProduction::IsOccupiedByEnemy(std::int32_t index) const {
    return IsOccupiedByEnemy(GetDistrict(index, false));
}

// Linux XP2 RVA 0x2bf4190
bool UnitTraining::HasPrerequisites(const TrainingDefinition& definition) const {
    return (definition.technology < 0 || KnowsTech(*this, definition.technology)) &&
           (definition.civic < 0 || KnowsCivic(*this, definition.civic));
}

// Linux XP2 RVA 0x2bf4100
std::int32_t UnitTraining::GetNextUpgrade(const TrainingDefinition& definition) const {
    for (const auto target : definition.upgrades) {
        if (target == -1) continue;
        const auto& table = BuildUnits(*this);
        const auto replacement = build_unit ? build_unit(target) : Valid(table, target) ? table[target] : -1;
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

namespace {
bool TrainingBuilding(const CityBuildQueue& queue, const UnitTraining& training,
                      std::int32_t index, const TrainingDefinition& def) {
    bool accepted = def.prerequisite_buildings.empty();
    for (const auto building : def.prerequisite_buildings) {
        if (building == -1) continue;
        const auto* buildings = training.buildings;
        if (!buildings && training.great_works) buildings = &training.great_works->buildings;
        const auto* catalog = queue.effects.buildings;
        if (!buildings && catalog && Valid(catalog->definitions, building)) {
            const auto* completion = catalog->definitions[building].completion;
            if (completion) buildings = &completion->buildings;
        }
        if (!buildings || !buildings->HasBuilding(building) || buildings->IsPillaged(building)) continue;
        const auto supported = buildings->GetNumUnitsSupported(building);
        if (supported != -1) {
            const auto city = training.creation ? training.creation->city : UINT32_MAX;
            if (supported <= training.GetNumUnitsFromCity(index, city)) continue;
            const auto* works = training.great_works;
            if (works && works->GetNumGreatWorkSlots(building) && works->GetFreeSlot(building) == -1) continue;
        }
        accepted = true;
    }
    return accepted;
}

bool TrainingReligion(const UnitTraining& training, std::int32_t index, const TrainingDefinition& def) {
    const auto* city = training.creation ? training.creation->city_religion : training.city_religion;
    if (def.enabled_by_religion) {
        if (!city || !training.enabled_by_religion) return false;
        if (training.player.gains_all_follower_beliefs) {
            bool enabled = false;
            for (const auto type : training.religions) {
                if (!training.enabled_by_religion(type, index)) continue;
                if (city->GetNumFollowers(type) <= 0) return false;
                enabled = true;
            }
            if (!enabled) return false;
        } else {
            const auto majority = city->GetMajorityReligion();
            if (majority == -1 || !training.enabled_by_religion(majority, index)) return false;
        }
    }
    if (def.religious_strength > 0 && (!city || city->GetMajorityReligion() == -1)) return false;
    return !def.requires_inquisition || training.player.launched_inquisition;
}

// Include newly created units even when the statistics view predates them.
// The queue being checked does not consume a second capacity slot.
std::int32_t OtherUnits(const CityBuildQueue& queue, const CityTraining* live, std::int32_t index) {
    if (!live) return 0;
    std::vector<stats::Unit> units;
    for (const auto& [id, unit] : live->grants.players.at(live->owner).units) {
        units.push_back({unit.health, unit.type, -1, 0, 0, 0, 0, unit.levied, unit.military_formation == -1});
    }
    const auto cities = live->stats.cities;
    const stats::Stats stats{live->stats.treasury, live->stats.congress, units, cities};
    const auto count = stats.GetNumUnitsOfType(index, 0, false, true);
    if (queue.GetCurrentProduction(ProductionKind::unit) == index &&
        std::ranges::any_of(cities, [&](const auto* c) { return &c->queue == &queue; })) return Subtract(count, 1);
    return count;
}

bool TrainingSite(const CityBuildQueue& queue, const UnitTraining& training, const TrainingDefinition& def,
    ProductionDiagnostics* diagnostics) {
    const auto* work = queue.effects.districts;
    const auto required = def.prerequisite_district;
    if (!work) return required == -1 || Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRES_DISTRICT", {required});
    bool pillaged = false, contaminated = false, occupied = false;
    const auto* live = training.creation;
    if (required != -1) {
        bool complete = false;
        for (const auto* district : work->districts) {
            if (!district) break;
            if (district->GetType() == required && district->state.complete) {
                complete = true;
                break;
            }
        }
        if (!complete) return Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRES_DISTRICT", {required});
        pillaged = work->AreAllPillaged(required);
        if (pillaged) Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED");
        contaminated = work->IsContaminated(required);
        if (contaminated) Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_CONTAMINATED");
        occupied = work->IsOccupiedByEnemy(required);
        if (occupied) Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_OCCUPIED_BY_ENEMY");
        if (!pillaged && !contaminated && !occupied && def.domain == 1) {
            const auto* district = work->GetDistrict(required);
            if (district) {
                if (!live || !live->district_map || !live->pairing) return false;
                const auto* airbase = live->district_map->GetDistrictAt(district->GetLocation(work->world.map));
                if (!airbase || airbase->GetAirSlots() <= live->pairing->GetNumChildren(airbase->key))
                    return Reject(diagnostics, "LOC_UNIT_TRAIN_NO_EMPTY_AIR_SLOTS");
            }
        }
    } else {
        const auto* center = DistrictAt(*work, work->center);
        const auto type = center ? center->GetType() : -1;
        const bool center_pillaged = center && work->AreAllPillaged(type);
        const bool center_contaminated = center && work->IsContaminated(type) && !training.train_when_contaminated;
        const bool center_occupied = center && work->IsOccupiedByEnemy(type);
        bool matched = false;
        if (def.combat > 0 || def.ranged > 0 || def.bombard > 0) {
            for (const auto* district : work->districts) {
                if (!district || !district->state.complete) continue;
                const auto id = district->GetType();
                const auto domain = district->GetMilitaryDomain(&work->player.definitions[id]);
                if (domain != def.domain) continue;
                matched = true;
                const bool damaged = work->AreAllPillaged(id);
                const bool fallout = work->IsContaminated(id);
                const bool enemy = work->IsOccupiedByEnemy(id);
                bool inland = domain == 0 && !training.sea_domain_valid;
                if (domain == 0 && live && live->territory) {
                    const auto& tile = live->territory->plots.at(live->grants.game.map->GetPlotIndex(live->center));
                    movement::Plot plot{};
                    plot.city_domains = tile.valid_domains;
                    inland = tile.city && !plot.IsDomainMaskValid(1);
                }
                if (damaged && (inland || center_pillaged)) {
                    pillaged = true;
                    Reject(diagnostics, inland ? "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED"
                                               : "LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_DESTROYED");
                }
                if (fallout && (inland || center_contaminated)) {
                    contaminated = true;
                    Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_CONTAMINATED");
                }
                if (enemy && (inland || center_occupied)) {
                    occupied = true;
                    Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICTS_OCCUPIED_BY_ENEMY");
                }
            }
        }
        if (!matched) {
            pillaged = center_pillaged;
            contaminated = center_contaminated;
            if (def.build_charges <= 0) {
                if (pillaged) Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_DESTROYED");
                if (contaminated) Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRED_DISTRICT_CONTAMINATED");
            }
        }
    }
    // XP2 tests damage only when fallout is clear. Charges bypass fallout.
    return !occupied && (contaminated ? def.build_charges > 0 : !pillaged);
}
} // namespace

// Hero and religion queries are supplied. Queued and purchase calls set the same stock bypass.
// Linux XP2 RVA 0x2851040
bool CityBuildQueue::CanTrain(std::int32_t index, std::int32_t formation, bool queued,
    bool skip_stock_check, bool preview, bool ignore_prerequisites, ProductionDiagnostics* diagnostics) const {
    const auto* training = effects.units;
    if (!training || effects.delayed_death || !training->CanEverTrain(index) ||
        training->player.IsBuildDisabled(index) || !IsValidDomainForUnit(index)) return false;
    const auto& def = training->definitions[index];
    if (def.major_only && !training->major) return false;
    if (!ignore_prerequisites && !training->HasPrerequisites(def)) return false;
    if (training->IsUnitObsolete(index) && !ignore_prerequisites) return false;
    for (const auto upgrade : def.upgrades) {
        if (!Valid(training->definitions, upgrade)) continue;
        const auto replacement = training->HasAvailableReplacementForUnit(upgrade);
        const auto target = replacement == -1 ? upgrade : replacement;
        const auto& next = training->definitions[target];
        const bool tech = next.technology == -1 || KnowsTech(*training, next.technology);
        const bool civic = next.civic == -1 || KnowsCivic(*training, next.civic);
        if (!training->CanEverTrain(target) || !tech || !civic || !training->major) continue;
        if (next.strategic_resource == -1 || CanIgnoreStrategicResourceRequirements()) return false;
        const auto owned = UnitResources(*training).GetResourceAmount(
            next.strategic_resource, ResourceOwnership::Owned, true);
        if (owned >= GetUnitResourceCost(target, formation)) return false;
    }
    if (!ignore_prerequisites && !TrainingBuilding(*this, *training, index, def)) return false;
    if (def.hero_class != -1 && (!training->hero_can_train || !training->hero_can_train(index, preview, diagnostics)))
        return false;
    if (!TrainingReligion(*training, index, def)) return false;
    const auto& player = training->player;
    if (def.spy) {
        const auto capacity = player.GetSpyCapacity();
        auto count = OtherUnits(*this, training->creation, index);
        if (player.espionage) count = Add(count, static_cast<std::int32_t>(player.espionage->GetNumSpiesOffMap()));
        if (capacity <= count) return false;
    }
    if (preview || ignore_prerequisites) return true;
    if (training->requirements && !training->requirements(index, formation, queued)) return false;
    if (def.trader && player.free_cities) return false;
    if (def.trader && (!player.trade || player.trade->capacity <= OtherUnits(*this, training->creation, index)))
        return Reject(diagnostics, "LOC_UNIT_TRAIN_FULL_TRADE_ROUTE_CAPACITY");
    if (!TrainingSite(*this, *training, def, diagnostics)) return false;
    auto minimum = def.prerequisite_population;
    if (def.population_cost && *def.population_cost >= minimum) minimum = Add(*def.population_cost, 1);
    if (training->city && training->city->GetPopulation() < minimum)
        return Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRES_POPULATION", {minimum});
    if (training->major && !CanIgnoreStrategicResourceRequirements() && def.strategic_resource >= 0 &&
        !queued && !skip_stock_check && !HasProductionProgress({ProductionKind::unit, index})) {
        const auto cost = GetUnitResourceCost(index, formation);
        const auto owned = UnitResources(*training).GetResourceAmount(
            def.strategic_resource, ResourceOwnership::Owned, true);
        if (Subtract(cost, owned) > 0) return Shortage(diagnostics,
            "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL", "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT",
            def.strategic_resource, cost, owned);
    }
    if (def.combat <= 0) return formation == -1 || formation == 0;
    const bool corps = def.can_form_military_formation && training->corps_command &&
        training->CanFormMilitaryFormation(def.domain, 1) && GetCorpsArmiesProductionDiscount(index) > 0;
    if (corps && diagnostics) diagnostics->values[ProductionDiagnostics::corps] = true;
    const bool army = def.can_form_military_formation && training->army_command &&
        training->CanFormMilitaryFormation(def.domain, 2) && GetCorpsArmiesProductionDiscount(index) > 0;
    if (army && diagnostics) diagnostics->values[ProductionDiagnostics::army] = true;
    return (formation != 1 || corps) && (formation != 2 || army);
}

// Linux XP2 RVA 0x285abd0
bool CityBuildQueue::OnNewFrontUnit() {
    const auto* training = effects.units;
    if (!training || !Front() || Front()->item.kind != ProductionKind::unit) return false;
    const auto item = Front()->item;
    const auto formation = Front()->formation;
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

// Linux XP2 RVA 0x1fe4b40
const BuildParameters* CityBuildOperation::GetParameters(const BuildOperation& request) {
    return request.parameters.get();
}

// Linux XP2 RVA 0x1fe57b0
BuildParameters* CityBuildOperation::EditParameters(BuildRequest& request) {
    return request.parameters.get();
}

// Linux XP2 RVA 0x1fe4b50
std::int32_t BuildQueueNode::GetUnitType() const noexcept {
    return Type(ProductionKind::unit);
}

// Linux XP2 RVA 0x2775510
std::int32_t BuildQueueNode::GetMilitaryFormationType() const noexcept {
    return formation;
}

// Linux XP2 RVA 0x2775520
std::int32_t BuildQueueNode::GetLocation() const noexcept {
    return plot;
}

// Linux XP2 RVA 0x28228c0
std::shared_ptr<BuildParameters> CityBuildOperation::MakeParameters() {
    return std::make_shared<BuildParameters>();
}

// Linux XP2 RVA 0x28215e0
void CityOperationHandler::Register(std::int32_t id) {
    type = id;
}

// Linux XP2 RVA 0x28216b0
std::int32_t CityOperationHandler::GetType() const {
    return type;
}

// Linux XP2 RVA 0x28216c0
std::uint32_t CityOperationHandler::GetHash() const {
    return hash;
}

// Linux XP2 RVA 0x28219a0
void CityBuildOperation::RegisterBase(CityOperationManager& manager) {
    manager.Register({hash, false});
}

// Linux XP2 RVA 0x2824300
void CityBuildOperation::RegisterXP2(CityOperationManager& manager) {
    manager.Register({hash, true});
}

// Local binding. XP2 InitializeComponents registers both handlers in order
// after the manager has initialized (0x2d77dae, 0x2d77db3).
CityOperationManager::CityOperationManager(const Processor& turns, std::int32_t owner, bool paused)
    : turns(&turns), owner(owner), paused(paused) {
    Initialize();
    CityBuildOperation::RegisterBase(*this);
    CityBuildOperation::RegisterXP2(*this);
}

const Processor& CityOperationManager::Turns() const {
    if (!turns) throw std::logic_error("unbound city operation manager");
    return *turns;
}

// Linux XP2 RVA 0x2823400
CityOperationManager::CityOperationManager() = default;

// Linux XP2 RVA 0x2822b30
const CityOperationManager* CityOperationManager::Get(const components::Game& game) {
    return dynamic_cast<const CityOperationManager*>(game.GetComponentByIndex(game.city_operations_index));
}

// Linux XP2 RVA 0x2822b50
CityOperationManager* CityOperationManager::Edit(components::Game& game) {
    return dynamic_cast<CityOperationManager*>(game.EditComponentByIndex(game.city_operations_index));
}

// Linux XP2 RVA 0x2822b70
void CityOperationManager::RegisterComponent(components::Game& game, const char* name, components::Factory factory) {
    game.city_operations_index = game.RegisterComponent(name, std::move(factory));
    game.city_operations_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x2822bf0
std::unique_ptr<CityOperationManager> CityOperationManager::CreateComponent() {
    return std::make_unique<CityOperationManager>();
}

// Linux XP2 RVA 0x2822d80
void CityOperationManager::Reset() {}

// Linux XP2 RVA 0x2822d90
void CityOperationManager::RegisterOperations() {}

// Linux XP2 RVA 0x2822da0
void CityOperationManager::UnregisterOperations() {}

// Linux XP2 RVA 0x2822cd0
void CityOperationManager::Initialize() {
    Uninitialize();
    handlers_.reserve(1);
    RegisterParameters();
    RegisterOperations();
}

// Linux XP2 RVA 0x2822d10
void CityOperationManager::Uninitialize() {
    UnregisterOperations();
    handlers_.clear();
    types_.clear();
}

// Linux XP2 RVA 0x2823110
void CityOperationManager::Register(CityOperationHandler handler) {
    for (auto& current : handlers_) {
        if (current.GetHash() != handler.GetHash()) continue;
        const auto id = static_cast<std::int32_t>(&current - handlers_.data());
        current = handler;
        current.Register(id);
        return;
    }
    const auto id = static_cast<std::int32_t>(handlers_.size());
    handler.Register(id);
    handlers_.push_back(handler);
    types_[handler.GetHash()] = id;
}

// Linux XP2 RVA 0x2822db0
CityOperationHandler* CityOperationManager::GetHandler(std::int32_t id) {
    return Valid(handlers_, id) ? &handlers_[id] : nullptr;
}

// Linux XP2 RVA 0x2822dc0
const CityOperationHandler* CityOperationManager::GetHandler(std::int32_t id) const {
    return Valid(handlers_, id) ? &handlers_[id] : nullptr;
}

// Linux XP2 RVA 0x2822dd0
CityOperationHandler* CityOperationManager::GetHandlerFromHash(std::uint32_t hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2822e00
const CityOperationHandler* CityOperationManager::GetHandlerFromHash(std::uint32_t hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2822e30
std::int32_t CityOperationManager::GetHandlerIDFromHash(std::uint32_t hash) const {
    const auto it = types_.find(hash);
    return it == types_.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2822e90
std::uint32_t CityOperationManager::GetHash(std::int32_t type) const {
    if (const auto* handler = GetHandler(type)) return handler->GetHash();
    const auto hash = static_cast<std::uint32_t>(type);
    return types_.contains(hash) ? hash : UINT32_MAX;
}

// Linux XP2 RVA 0x2821c80
std::int32_t CityBuildOperation::GetOperationType() const {
    if (!manager) return 0;
    const auto* handler = manager->GetHandlerFromHash(hash);
    return handler ? handler->GetType() : -1;
}

// Linux XP2 RVA 0x2823200
void CityOperationManager::RegisterParameters() {
    // RegisterAlias deduplicates without changing search order. This table
    // is local to the manager and includes the otherwise unused aliases.
    aliases_ = {
        {0xc65a8ea6, {0x353b9141}}, {0x97b20a17, {0xa5a7832f}},
        {0xb5361112, {0x1e69f64f}}, {0x5fae19ef, {0x532632cb}},
        {0x8ec26d13, {0x7293d51a}}, {0xa803a54b, {0x8a9f4b26}},
        {0x7ec3eadf, {0xa155e5a5}}, {0x053af4ae, {0xf89ea4e0}},
        {0x9d2d8804, {0x82cea4b3}}, {0xac2fdc09, {0x4d2ec9a8}},
        {0x2ebeeed3, {0x7da325d4}}, {0xd6587e0d, {0x54a00937}},
        {0xa03d9c9a, {0xf0f31c16}}, {0x7d835547, {0x4f96dc7f}},
        {0x53777b05, {0xea9d0af0, 0x484dc9b4, 0x7323e97c}},
        {0x4a6c4a44, {0xf3863bb1, 0x3f4af922, 0x0424d9ea}},
        {0x24704b93, {0x9d9a3a66}}, {0x3d6b7ad2, {0x84810b27}},
        {0xd6ee6f87, {0x112f164d, 0x2e1d11eb}}, {0x438a2440, {0x9c78a6ae, 0x71a007f4}},
        {0x1a446f19, {0x662826db}}, {0xfb364325, {0xeb7f9638}},
        {0x3fefdf17, {0x733ab34b, 0xe6a5c8b7}}, {0x7b21f796, {0xef69b40c, 0xbca42673}},
        {0xf345df89, {0x043d83dd}}, {0xc39d90f3, {0x986e849a}}
    };
}

// Linux XP2 RVA 0x2d57b70
std::optional<std::uint32_t> CityOperationManager::FindVariant(const BuildFields& fields, std::uint32_t key) const {
    if (const auto it = fields.find(key); it != fields.end()) return it->second;
    for (auto alias : GameCore::Utilities::GetAliasArray(aliases_, key)) {
        if (const auto it = fields.find(alias); it != fields.end()) return it->second;
    }
    return std::nullopt;
}

// Linux XP2 RVA 0x2821650
bool CityOperationHandler::MakeRequest(const CityOperationManager& manager, const BuildFields& fields,
    BuildRequest& request) const {
    request.operation = GetType();
    if (const auto flags = manager.FindVariant(fields, 0xc65a8ea6)) request.flags = *flags;
    return true;
}

// Linux XP2 RVA 0x2823070
bool CityOperationManager::MakeParameters(BuildRequest& request) const {
    if (request.operation == -1 || !GetHandler(request.operation)) return false;
    const auto subtype = request.parameters ? request.parameters->item.kind : static_cast<ProductionKind>(-1);
    request.parameters = build.MakeParameters();
    request.parameters->item.kind = subtype;
    return true;
}

// Linux XP2 RVA 0x28230f0
bool CityOperationManager::MakeParameters(std::int32_t type, BuildRequest* request) const {
    if (!request) return false;
    request->operation = type;
    return MakeParameters(*request);
}

// Linux XP2 RVA 0x2823020
bool CityOperationManager::MakeRequest(std::uint32_t hash, const CityBuildQueue& queue, const Map& map,
    const BuildFields& fields, BuildRequest& request) const {
    request.operation = GetHandlerIDFromHash(hash);
    if (request.operation == -1) return false;
    const auto* handler = GetHandler(request.operation);
    if (!handler) return false;
    if (handler->GetHash() == CityBuildOperation::hash) return build.MakeRequest(queue, map, fields, request);
    return handler->MakeRequest(*this, fields, request);
}

namespace {
// DefinitionCollectionWithTypeIndex::Find tries a direct unsigned index
// before looking up a type hash. The loaded spans are in collection order.
std::int32_t FindDefinition(const auto& rows, std::uint32_t key, auto hash) {
    if (key < rows.size()) return static_cast<std::int32_t>(key);
    const auto it = std::ranges::find(rows, key, hash);
    return it == rows.end() ? -1 : static_cast<std::int32_t>(it - rows.begin());
}

std::int32_t FindProduction(const CityBuildQueue& queue, ProductionKind kind, std::uint32_t key) {
    const auto& effects = queue.effects;
    switch (kind) {
    case ProductionKind::building:
        if (effects.buildings) return FindDefinition(effects.buildings->definitions, key,
            [](const BuildingDefinition& def) { return def.rules.type_hash; });
        break;
    case ProductionKind::unit:
        if (effects.units) return FindDefinition(effects.units->definitions, key, &TrainingDefinition::hash);
        break;
    case ProductionKind::district:
        if (effects.districts) return FindDefinition(effects.districts->player.definitions, key, &ZoningDefinition::hash);
        break;
    case ProductionKind::project:
        if (effects.projects) return ProjectDefinitions(effects.projects->definitions).FindIndex(key);
        break;
    }
    return -1;
}

bool DecodeMode(const CityOperationManager& manager, const BuildFields& fields, BuildRequest& request) {
    using Mode = BuildInsertMode;
    const auto value = manager.FindVariant(fields, 0xac2fdc09);
    if (!value) return true;
    std::uint32_t index_key = 0x2ebeeed3;
    switch (*value) {
    case 0x1609071a: request.mode = Mode::back; return true;
    case 0x39d9fbb1: request.mode = Mode::front; return true;
    case 0x97fea5c6: request.mode = Mode::replace_all; return true;
    case 0x53d9d24d: request.mode = Mode::remove_back; return true;
    case 0xa7792282: request.mode = Mode::remove_front; return true;
    case 0x6f471c0c: request.mode = static_cast<Mode>(8); return true;
    case 0xd3a03c77: request.mode = Mode::insert_at; break;
    case 0x2b00ae42: request.mode = Mode::remove_at; break;
    case 0xb9dd137c: request.mode = Mode::swap; index_key = 0xa03d9c9a; break;
    case 0xf65158f0: request.mode = Mode::move; index_key = 0xa03d9c9a; break;
    case 0xad93938e: request.mode = Mode::replace_at; index_key = 0xa03d9c9a; break;
    default: return false;
    }
    const auto index = manager.FindVariant(fields, index_key);
    if (!index) return false;
    request.index = static_cast<std::int32_t>(*index);
    if (request.mode == Mode::swap || request.mode == Mode::move) {
        const auto source = manager.FindVariant(fields, 0xd6587e0d);
        if (!source) return false;
        request.source = static_cast<std::int32_t>(*source);
    }
    return true;
}
} // namespace

// Linux XP2 RVA 0x2821cb0
bool CityBuildOperation::MakeRequest(const CityBuildQueue& queue, const Map& map,
    const BuildFields& fields, BuildRequest& request) const {
    if (!manager) return false;
    const auto* handler = manager->GetHandlerFromHash(hash);
    if (!handler) return false;
    handler->MakeRequest(*manager, fields, request);
    if (!manager->MakeParameters(request)) return false;
    auto& node = *EditParameters(request);
    const auto get = [&](auto key) { return manager->FindVariant(fields, key); };
    node.SetModifiers(get(0x97b20a17).value_or(0));
    if (!DecodeMode(*manager, fields, request)) return false;
    const auto mode = static_cast<std::int32_t>(request.mode);
    if (mode >= 5 && mode <= 7) {
        node.item.kind = static_cast<ProductionKind>(7);
    } else if (mode == 9 || mode == 10) {
        node.item.kind = static_cast<ProductionKind>(mode - 1);
    } else {
        constexpr auto any = static_cast<ProductionKind>(-1);
        constexpr std::pair<std::uint32_t, ProductionKind> keys[]{
            {0xb5361112, ProductionKind::building}, {0x8ec26d13, ProductionKind::unit},
            {0x5fae19ef, ProductionKind::district}, {0xa803a54b, ProductionKind::project},
            {0x053af4ae, any}
        };
        std::optional<std::uint32_t> value;
        for (auto [key, kind] : keys) {
            value = get(key);
            if (value) {
                node.item.kind = kind;
                break;
            }
        }
        if (!value) return false;
        if (node.item.kind == any) {
            // The generic path returns on a failed unit lookup (0x2821f9e).
            node.item.index = FindProduction(queue, ProductionKind::building, *value);
            if (node.item.index != -1) node.item.kind = ProductionKind::building;
            else {
                node.item.index = FindProduction(queue, ProductionKind::unit, *value);
                if (node.item.index != -1) node.item.kind = ProductionKind::unit;
            }
        } else {
            node.item.index = FindProduction(queue, node.item.kind, *value);
        }
        if (node.item.index == -1) return false;
        node.formation = node.item.kind == ProductionKind::unit
            ? static_cast<std::int32_t>(get(0x7ec3eadf).value_or(0)) : 0;
    }
    if (const auto x = get(0x53777b05)) {
        if (const auto y = get(0x4a6c4a44)) {
            node.SetLocation({static_cast<std::int32_t>(*x), static_cast<std::int32_t>(*y)}, map);
        }
    }
    return true;
}

static bool SetBuildParameters(const CityBuildOperation& build, BuildRequest& request, BuildQueueNode node) {
    const auto type = build.GetOperationType();
    if (type == -1) return false;
    request.operation = type;
    request.parameters = build.MakeParameters();
    BuildQueueNode& parameters = *build.EditParameters(request);
    parameters = node;
    return true;
}

// Linux XP2 RVA 0x2822180
bool CityBuildOperation::MakeBuilding(std::int32_t index, BuildRequest& request) const {
    return SetBuildParameters(*this, request, {{ProductionKind::building, index}});
}

// Linux XP2 RVA 0x2822230
bool CityBuildOperation::MakeBuilding(std::int32_t index, std::int32_t plot, BuildRequest& request) const {
    return SetBuildParameters(*this, request, {{ProductionKind::building, index}, 0, plot});
}

// Linux XP2 RVA 0x2822300
bool CityBuildOperation::MakeUnit(std::int32_t index, BuildRequest& request) const {
    return SetBuildParameters(*this, request, {{ProductionKind::unit, index}});
}

// Linux XP2 RVA 0x28223d0
bool CityBuildOperation::MakeUnit(std::int32_t index, std::int32_t formation, BuildRequest& request) const {
    return SetBuildParameters(*this, request, {{ProductionKind::unit, index}, formation});
}

// Linux XP2 RVA 0x28224a0
bool CityBuildOperation::MakeDistrict(std::int32_t index, std::int32_t plot, BuildRequest& request) const {
    return SetBuildParameters(*this, request, {{ProductionKind::district, index}, 0, plot});
}

// Linux XP2 RVA 0x2822570
bool CityBuildOperation::MakeProject(std::int32_t index, BuildRequest& request) const {
    return SetBuildParameters(*this, request, {{ProductionKind::project, index}});
}

// Build subtypes 7–9 pass both switches directly. The request's insertion
// mode, not the subtype, determines what happens to the queue.
static bool QueueEdit(const BuildQueueNode& node) {
    const auto type = static_cast<std::int32_t>(node.item.kind);
    return type >= 7 && type <= 9;
}

namespace {
bool CheckBuild(const CityBuildQueue& queue, const BuildRequest& request, bool preview,
    ProductionDiagnostics* diagnostics, bool xp2) {
    const auto* parameters = CityBuildOperation::GetParameters(request);
    if (!parameters) return false;
    const auto& node = *parameters;
    switch (node.item.kind) {
    case ProductionKind::unit: {
        const auto index = node.GetUnitType();
        const auto formation = xp2 ? node.GetMilitaryFormationType() : 0;
        if (!queue.CanTrain(index, formation, false, false, preview, false, diagnostics)) return false;
        if (!xp2 || preview || index == -1) return true;
        const auto& training = *queue.effects.units;
        if (!Valid(training.definitions, index) || training.definitions[index].formation_class == 2 ||
            training.player.GetBannedProductionYield() != PurchaseYield::production) return true;
        return Reject(diagnostics, "LOC_WORLD_CONGRESS_UNIT_ACCESS_BAN_PRODUCTION");
    }
    case ProductionKind::building:
        return queue.CanConstruct(node.GetBuildingType(), node.GetLocation(), preview, {}, false, diagnostics);
    case ProductionKind::district:
        return queue.CanZone(node.GetDistrictType(), node.GetLocation(), preview, diagnostics);
    case ProductionKind::project:
        return queue.CanAdvance(node.GetProjectType(), false, preview, diagnostics);
    }
    return QueueEdit(node);
}
} // namespace

// Linux XP2 RVA 0x2821b60
bool CityBuildOperation::CanStartBase(const CityBuildQueue& queue, const BuildRequest& request,
    bool preview, ProductionDiagnostics* diagnostics) const {
    return CheckBuild(queue, request, preview, diagnostics, false);
}

// Linux XP2 RVA 0x28244f0
bool CityBuildOperation::CanStart(const CityBuildQueue& queue, const BuildRequest& request,
    bool preview, ProductionDiagnostics* diagnostics) const {
    return CheckBuild(queue, request, preview, diagnostics, true);
}

// The two Start bodies revalidate with formation zero and without the
// XP2 yield ban, even though insertion retains the original formation.
// Linux XP2 RVA 0x2821a30
bool CityBuildOperation::StartBase(CityBuildQueue& queue, const BuildRequest& request) const {
    return CheckBuild(queue, request, false, nullptr, false) &&
        queue.AddOrder(request);
}

// Linux XP2 RVA 0x28243c0
bool CityBuildOperation::Start(CityBuildQueue& queue, const BuildRequest& request) const {
    return CheckBuild(queue, request, false, nullptr, false) &&
        queue.AddOrder(request);
}

// Linux XP2 RVA 0x2822f60
bool CityOperationManager::CanStart(const CityBuildQueue& queue, const BuildRequest& request,
    bool preview, ProductionDiagnostics* diagnostics) const {
    if (!turns || owner < 0) return false;
    const auto& player = turns->players.at(owner);
    if (!preview) {
        if (player.IsTurnActive() && !turns->IsAllowStrategicCommands(owner)) return false;
        if (player.human && paused) return false;
    }
    const auto* handler = GetHandler(request.operation);
    if (!handler || handler->GetHash() != CityBuildOperation::hash) return false;
    return handler->xp2 ? build.CanStart(queue, request, preview, diagnostics)
                        : build.CanStartBase(queue, request, preview, diagnostics);
}

// The separate mode argument is unused. Look the handler up again after
// validation as a bound query can change the registry.
// Linux XP2 RVA 0x2822f10
bool CityOperationManager::Add(CityBuildQueue& queue, const BuildRequest& request, BuildInsertMode) {
    if (!CanStart(queue, request)) return false;
    const auto* handler = GetHandler(request.operation);
    if (!handler || handler->GetHash() != CityBuildOperation::hash) return false;
    return handler->xp2 ? build.Start(queue, request) : build.StartBase(queue, request);
}

// Linux XP2 RVA 0x2955370
std::int32_t BuildingCosts::EraIndex(std::uint32_t type) const {
    const auto& eras = configuration.eras;
    if (type < eras.size()) return static_cast<std::int32_t>(type);
    if (!IsHash(type)) return -1;
    const auto match = std::ranges::find(eras, type, &initialization::Era::type);
    return match == eras.end() ? -1 : static_cast<std::int32_t>(match - eras.begin());
}

// Linux XP2 RVA 0x2b2bed0
std::int32_t BuildingCosts::GetProductionRate() const {
    const auto key = static_cast<std::uint32_t>(EraIndex(configuration.start_era));
    const auto index = FindDefinition(configuration.start_eras, key, &initialization::StartEra::type);
    if (index == -1) return 1;
    if (!Valid(production_rates, index)) throw std::invalid_argument("missing start era production rate");
    return production_rates[index];
}

// Linux XP2 RVA 0x296c5a0
CoastalBuildingCost::CoastalBuildingCost(const CoastalBuildingCost& other)
    : terrain(other.terrain), city(other.city), count(other.count) {}

// Linux XP2 RVA 0x2972c00
CoastalBuildingCost::CoastalBuildingCost(CoastalBuildingCost&& other) noexcept
    : terrain(other.terrain), city(std::move(other.city)), count(other.count) {}

// Linux XP2 RVA 0x2972c50
void CoastalBuildingCost::operator()(PlotCoord location) const {
    const auto* plot = terrain.world.map.GetPlot(location);
    if (!plot) return;
    const auto& tile = terrain.world.plots.at(plot->index);
    if (WorkerCityID{tile.owner, tile.city_id} == city && terrain.GetCoastalLowlandType(plot->index) != -1)
        count = Add(count, 1);
}

// Linux XP2 RVA 0x296c4c0
std::int32_t climate::Manager::GetFloodBarrierCostMultiplier(const plot_yield::Rules& world, WorkerCityID city,
    std::int32_t per_tile, std::int32_t per_sea_level) const {
    std::int32_t tiles = 0;
    if (per_tile > 0) {
        const BuildingTerrain terrain{world, *this};
        const CoastalBuildingCost visit{terrain, city, tiles};
        terrain.EnumerateCityCoastalLowlands(city, CoastalBuildingCost{visit});
        tiles = Product(tiles, per_tile);
    }
    return Product(Product(tiles, per_sea_level), Add(GetSeverityForLastSeaLevelEvent(), 1));
}

// Resolve the expansion columns used by the production and climate adapters.
void BuildingDefinition::BindXP2(const GrowthBuilding& row) noexcept {
    blocks_coastal_flooding = row.IsBlocksCoastalFlooding();
    cost_per_tile = row.GetCostMultiplierPerTile();
    cost_per_sea_level = row.GetCostMultiplierPerSeaLevel();
    nuclear_reactor = row.IsNuclearReactor();
}

// Linux XP2 RVA 0x2854870
std::int32_t CityBuildQueue::GetBuildingProductionCost(std::int32_t index, std::int32_t feature,
    std::int32_t /* resource */) const {
    const auto* production = effects.buildings;
    if (!production || !Valid(production->definitions, index)) return -1;
    const auto& def = production->definitions[index];
    const auto* costs = production->costs;
    if (!costs) return def.rules.cost;
    if (!def.completion) throw std::invalid_argument("missing building cost and game speed");
    const auto factor = PercentRatio(Subtract(100, costs->GetProductionRate()));
    auto cost = def.completion->definition_cost;
    if (def.cost_per_tile > 0 && def.cost_per_sea_level > 0) {
        const auto* sites = production->wonders;
        const auto* city = sites ? &sites->city : production->city;
        const auto* climate = sites && sites->world.climate ? sites->world.climate : production->climate;
        const auto* world = sites ? &sites->world.builder.yields : effects.districts ? &effects.districts->world :
            climate ? climate->map : nullptr;
        if (!city || !world || !climate) throw std::invalid_argument("missing flood barrier cost context");
        cost = Product(cost, climate->GetFloodBarrierCostMultiplier(*world, city->key,
            def.cost_per_tile, def.cost_per_sea_level));
    }
    cost = AdjustWholeForGameSpeed(def.completion->economic, cost);
    cost = Multiply(FromWhole(cost), factor) >> 8;
    if (feature != -1 && Valid(costs->feature_removal_counts, feature) && !costs->feature_removal_counts[feature]) {
        const auto builder = FindProduction(*this, ProductionKind::unit, initialization::MakeHash("UNIT_BUILDER"));
        if (builder != -1) cost = Add(cost, GetUnitProductionCost(builder, 0) / 2);
    }
    return cost;
}

// Linux XP2 RVA 0x285de50
bool CityBuildQueue::ProductionHashToOrderType(std::uint32_t key, ProductionKind* kind, std::int32_t* index) const {
    for (auto type : {ProductionKind::building, ProductionKind::unit, ProductionKind::district, ProductionKind::project}) {
        const auto match = FindProduction(*this, type, key);
        if (match == -1) continue;
        if (kind) *kind = type;
        if (index) *index = match;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x285a6b0
std::uint32_t CityBuildQueue::NumEntries(std::uint32_t key) const {
    ProductionItem item;
    if (!IsHash(key) || !ProductionHashToOrderType(key, &item.kind, &item.index)) return 0;
    return NumEntries(item);
}

// Linux XP2 RVA 0x2855b80
std::int32_t CityBuildQueue::GetProgress(std::uint32_t key) const {
    ProductionItem item;
    if (!ProductionHashToOrderType(key, &item.kind, &item.index)) return 0;
    return GetProgress(item);
}

// Linux XP2 RVA 0x285dd60
bool CityBuildQueue::HasProductionProgress(std::uint32_t key) const {
    ProductionItem item;
    return ProductionHashToOrderType(key, &item.kind, &item.index) && HasProductionProgress(item);
}

// Linux XP2 RVA 0x2855a10
std::int32_t CityBuildQueue::GetPercentComplete(std::uint32_t key) const {
    ProductionItem item;
    if (!IsHash(key) || !ProductionHashToOrderType(key, &item.kind, &item.index)) return 0;
    switch (item.kind) {
    case ProductionKind::building: return GetPercentComplete(item, GetBuildingProductionCost(item.index));
    case ProductionKind::unit: return GetPercentComplete(item, GetUnitProductionCost(item.index, 0));
    case ProductionKind::district: return GetPercentComplete(item, GetDistrictProductionCost(item.index));
    case ProductionKind::project: return GetPercentComplete(item, GetProjectProductionCost(item.index));
    }
    return 0;
}

// Linux XP2 RVA 0x285dc00
std::int32_t CityBuildQueue::GetTurnsLeft(std::uint32_t key, std::uint32_t formation,
    const CityYields& yields) const {
    ProductionItem item;
    if (!ProductionHashToOrderType(key, &item.kind, &item.index)) return -1;
    switch (item.kind) {
    case ProductionKind::building:
        return GetTurnsLeft(item, effects.buildings->definitions[item.index].rules,
            yields.GetProductionYield(0xd8a30267u));
    case ProductionKind::unit: {
        const auto rate = yields.GetProductionYield(0x15d11e18u);
        const auto cost = GetUnitProductionCost(item.index, static_cast<std::int32_t>(formation));
        return GetTurnsLeft(item, {.cost = cost}, rate);
    }
    case ProductionKind::district: return GetTurnsLeft(item, {}, yields.GetProductionYield(0x080d3734u));
    case ProductionKind::project: return GetTurnsLeft(item, {}, yields.GetProductionYield());
    }
    return -1;
}

// Linux XP2 RVA 0x285d8a0
bool CityBuildQueue::CanProduce(const CityOperationManager& manager, std::uint32_t hash, bool preview,
    std::int32_t plot, ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death) return false;
    ProductionItem item;
    if (!ProductionHashToOrderType(hash, &item.kind, &item.index)) return false;
    BuildRequest request;
    switch (item.kind) {
    case ProductionKind::building: manager.build.MakeBuilding(item.index, plot, request); break;
    case ProductionKind::unit: manager.build.MakeUnit(item.index, request); break;
    case ProductionKind::district: manager.build.MakeDistrict(item.index, plot, request); break;
    case ProductionKind::project: manager.build.MakeProject(item.index, request); break;
    }
    return manager.CanStart(*this, request, preview, diagnostics);
}

// Linux XP2 RVA 0x285dae0
bool CityBuildQueue::CanProduce(const CityOperationManager& manager, const BuildRequest& request,
    bool preview, ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death || !request.parameters) return false;
    const auto item = request.parameters->item;
    if (FindProduction(*this, item.kind, item.index) == -1) return false;
    return manager.CanStart(*this, request, preview, diagnostics);
}

// Linux XP2 RVA 0x28525e0
bool CityBuildQueue::AddOrder(const BuildRequest& request) {
    if (!request.parameters) return false;
    const auto mode = request.mode;
    if (mode >= BuildInsertMode::remove_front && mode <= BuildInsertMode::remove_at) {
        Remove(mode, request.index);
        return true;
    }
    // A clear callback can mutate the operation before the native copy at 0x285a818.
    if (mode == BuildInsertMode::replace_all) Clear();
    BuildQueueNode node;
    CopyFromOperationNode(node, request);
    return AddOrder(node, mode == BuildInsertMode::replace_all ? BuildInsertMode::back : mode,
        request.index, request.source);
}

// Linux XP2 RVA 0x284d880
void CityBuildQueue::RemoveAll() {
    if (GetSize()) Clear();
}

// Linux XP2 RVA 0x285aad0
void CityBuildQueue::Remove(BuildInsertMode mode, std::int32_t index) {
    const auto count = static_cast<std::int32_t>(GetSize());
    if (!count) return;
    if (count == 1) {
        RemoveAll();
    } else {
        if (mode == BuildInsertMode::remove_back) {
            index = count; // The removal report carries the old size.
            entries.pop_back();
        } else if (mode == BuildInsertMode::remove_front) {
            JustPopFront();
            index = 0;
        } else if (mode == BuildInsertMode::remove_at) {
            index = std::min(index, count - 1);
            if (index == 0) JustPopFront();
            else if (index > 0) entries.erase(entries.begin() + index);
        }
        if (effects.report_removed) effects.report_removed(index);
        DoNewFrontCheck();
    }
    CheckProduction();
}

// Linux XP2 RVA 0x285a7c0
bool CityBuildQueue::AddOrder(BuildQueueNode node, BuildInsertMode mode, std::int32_t index, std::int32_t source) {
    using Mode = BuildInsertMode;
    if (mode >= Mode::remove_front && mode <= Mode::remove_at) {
        Remove(mode, index);
        return true;
    }
    if (mode == Mode::replace_all) Clear();
    const auto count = static_cast<std::int32_t>(GetSize());
    bool check_front = IsEmpty();
    if (check_front) previous_type_hash = 0;
    if (mode == Mode::insert_at || mode == Mode::replace_at) {
        index = GameCore::Utilities::Range(index, 0, count);
        if (index == count) mode = Mode::back;
    }
    switch (mode) {
    case Mode::replace_all:
    case Mode::back:
        index = count;
        entries.push_back(node);
        break;
    case Mode::front:
    case Mode::insert_at:
        // Insertion at zero bypasses OnRemoveFrontEntry even when occupied.
        if (mode == Mode::front) index = 0;
        entries.insert(entries.begin() + index, node);
        check_front = index == 0;
        break;
    case Mode::swap:
    case Mode::move:
        if (index == source || !Valid(entries, source) || !Valid(entries, index)) return false;
        check_front = source == 0 || index == 0;
        if (check_front) OnRemoveFrontEntry();
        if (mode == Mode::swap) {
            std::swap(entries[index], entries[source]);
        } else {
            const auto moved = entries[source];
            entries.erase(entries.begin() + source);
            entries.insert(entries.begin() + index, moved);
        }
        break;
    case Mode::replace_at:
        check_front = index == 0;
        if (check_front) OnRemoveFrontEntry();
        entries[index] = node;
        break;
    default:
        // The native switch falls through to the common epilogue for 0 and 8.
        break;
    }
    if (!check_front) {
        if (effects.report_inserted) effects.report_inserted(index);
        return true;
    }
    pending_front = true;
    return DoNewFrontCheck();
}

// Linux XP2 RVA 0x284f8c0
void CityBuildQueue::UpdateUnitProgress(const BuildQueueNode& node, const ProductionRules& rules,
    ProgressUpdateParameters& update) {
    if (node.item.kind != ProductionKind::unit) return;
    const auto item = node.item;
    const auto formation = node.formation;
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
        AddOrder({{ProductionKind::unit, target}, formation}, BuildInsertMode::front);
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
            const auto id = training->CreateAtCity(index, formation, effects.districts);
            if (id && training->city) {
                if (training->game_signal) training->game_signal(*id);
                if (training->player_signal) training->player_signal(*id);
            }
        }
        if (auto* city = training->city) {
            if (definition.population_cost && training->SettlerConsumesPopulation()) {
                const auto cost = std::min(*definition.population_cost, Subtract(city->GetPopulation(), 1));
                city->ChangePopulation(Subtract(0, cost), training->population_effects);
            }
            const auto delta = training->GetPopulationUnitCreated(index);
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
    update.multiplier_q8 = BuildingProgressMultiplier(BuildingModifiers(*this, index, rules), *this,
        update.multiplier_q8);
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
        const ProductionItem item{ProductionKind::building, index};
        const auto percent = GetPercentComplete(item, OrderCost(*this, item, rules));
        if (work->report) work->report(BuildingEvent::progress, index, -1, 0);
        const auto plot = GetConstructionPlot(index);
        if (percent < 100 && plot >= 0) {
            if (effects.buildings) effects.buildings->OnConstructionChanged(index, plot, percent, false);
            if (work->update) work->update(index, plot, percent);
            if (work->report) work->report(BuildingEvent::plot_progress, index, plot, percent);
        }
        update.type = work->type;
    }
    update.progress_q8 = buildings_q8[index];
}

// Linux XP2 RVA 0x242d020
void CityBuildQueue::ChangeWonderAdjacentNaturalWonderProductionModifier(
    std::int32_t percent, std::int32_t feature) {
    auto& value = wonder_feature_multipliers_q8.at(feature);
    value = Add(value, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x285e5e0
void wonders::AdjacentFeature::operator()(const Plot* plot) {
    const auto feature = world.plots.at(plot->index).feature;
    if (feature == -1) return;
    const auto factor = multipliers_q8.at(feature);
    if (factor > one) result_q8 = Multiply(result_q8, factor);
}

// Linux XP2 RVA 0x28525f0
bool CityBuildQueue::IsConstructionPlotRiver(std::int32_t index) const {
    const auto* work = effects.buildings ? effects.buildings->wonders : nullptr;
    if (!work) return false;
    const auto& world = work->world.builder.yields;
    const auto plot = GetConstructionPlot(index);
    return world.map.GetPlot(plot) && world.plots.at(plot).river;
}

// Linux XP2 RVA 0x2852660
std::int32_t CityBuildQueue::IsConstructionPlotValidAdjacentNaturalWonder(std::int32_t index) const {
    if (!Valid(construction_plots, index)) return 0;
    const auto* work = effects.buildings ? effects.buildings->wonders : nullptr;
    if (!work) return one;
    const auto& world = work->world.builder.yields;
    const auto* plot = world.map.GetPlot(GetConstructionPlot(index));
    if (!plot) return one;
    wonders::AdjacentFeature visit{world, wonder_feature_multipliers_q8};
    world.map.IterateNeighbors(plot->location.x, plot->location.y, 1, std::ref(visit));
    return visit.result_q8;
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

// Linux XP2 RVA 0x2423b50
void CompletionYields::ChangeYieldPerBuildingComplete(std::int32_t yield, std::int32_t delta) {
    auto& value = Valid(buildings, yield) ? buildings[yield] : building_fallback;
    value = Add(value, delta);
}

// Linux XP2 RVA 0x2423bc0
void CompletionYields::ChangeYieldPerUnitComplete(std::int32_t yield, std::int32_t delta) {
    auto& value = Valid(units, yield) ? units[yield] : unit_fallback;
    value = Add(value, delta);
}

// Linux XP2 RVA 0x285fe40
std::int32_t UnitTraining::GetYieldPerUnitComplete(std::int32_t yield) const noexcept {
    const auto rates = CompletionRates(*this);
    if (Valid(rates, yield)) return rates[yield];
    return completion_yields ? completion_yields->unit_fallback : 0;
}

// Linux XP2 RVA 0x2860280
std::int32_t BuildingCompletion::GetYieldPerBuildingComplete(std::int32_t yield) const noexcept {
    const auto rates = CompletionRates(*this);
    if (Valid(rates, yield)) return rates[yield];
    return completion_yields ? completion_yields->building_fallback : yield_fallback;
}

// Linux XP2 RVA 0x2bd7250
void CoastalConstruction::Changed(std::int32_t lowland, std::int32_t percent, bool started) const {
    if (climate.IsSubmerged(lowland)) return;
    if (production.report_coastal) production.report_coastal(
        started ? BuildingEvent::coastal_started : BuildingEvent::coastal_progress, building, plot, lowland, percent);
}

// Linux XP2 RVA 0x2bd7510
void CoastalConstruction::Complete(std::int32_t lowland) const {
    if (climate.IsSubmerged(lowland)) return;
    climate.SetProtected(lowland, true);
    if (production.report_coastal)
        production.report_coastal(BuildingEvent::coastal_started, building, plot, lowland, 100);
}

// Linux XP2 RVA 0x2bd77e0
void CoastalConstruction::Removed(std::int32_t lowland) const {
    const auto* tile = climate.GetCoastalLowLand(lowland);
    if (tile && tile->protected_from_flooding) climate.SetProtected(lowland, false);
    const auto* completion = production.definitions[building].completion;
    if (completion && completion->work && completion->work->shutting_down) return;
    if (production.report_coastal)
        production.report_coastal(BuildingEvent::coastal_removed, building, plot, lowland, 0);
}

// Linux XP2 RVA 0x2bd51a0
void BuildingProduction::OnBuildingRemoved(std::int32_t index, std::int32_t plot, bool /* completed */) const {
    if (!Valid(definitions, index) || !definitions[index].blocks_coastal_flooding) return;
    const auto* record = wonders ? &wonders->city : city;
    auto* manager = wonders && wonders->world.climate ? wonders->world.climate : climate;
    if (!record || !manager || !manager->map) return;
    const CoastalConstruction coast{*this, *manager, index, plot};
    const BuildingTerrain terrain{*manager->map, *manager};
    terrain.EnumerateCityCoastalLowlands(record->key, [&](PlotCoord location) {
        coast.Removed(terrain.world.map.GetPlotIndex(location));
    });
}

// Linux XP2 RVA 0x2df1d10
void climate::Manager::ClearFlood(WorkerCityID city, std::int32_t lowland) {
    if (!map || !map->map.GetPlot(lowland)) return;
    const auto& tile = map->plots.at(lowland);
    if (WorkerCityID{tile.owner, tile.city_id} == city && IsFlooded(lowland))
        SetFlooded(lowland, false);
}

// Linux XP2 RVA 0x2defd80
void climate::Manager::ClearCoastalFlooding(const found_city::Record* record) {
    if (!record || !map) return;
    const auto city = record->key;
    const BuildingTerrain terrain{*map, *this};
    terrain.EnumerateCityCoastalLowlands(city, [&](PlotCoord location) {
        ClearFlood(city, terrain.world.map.GetPlotIndex(location));
    });
}

// Linux XP2 RVA 0x2bd4380
void BuildingProduction::OnConstructionChanged(std::int32_t index, std::int32_t plot,
    std::int32_t percent, bool started) const {
    if (!Valid(definitions, index) || !definitions[index].blocks_coastal_flooding) return;
    const auto* record = wonders ? &wonders->city : city;
    auto* manager = wonders && wonders->world.climate ? wonders->world.climate : climate;
    if (!record || !manager || !manager->map) return;
    const CoastalConstruction coast{*this, *manager, index, plot};
    const BuildingTerrain terrain{*manager->map, *manager};
    terrain.EnumerateCityCoastalLowlands(record->key, [&](PlotCoord location) {
        coast.Changed(terrain.world.map.GetPlotIndex(location), percent, started);
    });
}

// Linux XP2 RVA 0x2bd4580
void BuildingProduction::OnConstructionComplete(CityBuildQueue& queue, std::int32_t index,
    std::int32_t plot, bool transfer) const {
    if (!Valid(definitions, index)) return;
    const auto& def = definitions[index];
    const auto* record = wonders ? &wonders->city : city;
    const auto* pillage = queue.effects.pillage;
    auto* fallout_manager = wonders && wonders->world.fallout ? wonders->world.fallout :
        pillage ? pillage->fallout : nullptr;
    if (def.nuclear_reactor && def.completion && fallout_manager && record) {
        const auto site = def.completion->buildings.GetBuildingLocation(index);
        if (site >= 0) fallout_manager->AddNuclearReactor(site, record->key.owner);
    }
    if (culture_bomb_trigger) {
        const auto flag = culture_bomb_trigger(index);
        if (flag && culture_bomb) culture_bomb(plot, *flag);
    }
    auto* manager = wonders && wonders->world.climate ? wonders->world.climate : climate;
    if (def.blocks_coastal_flooding && record && manager && manager->map) {
        const CoastalConstruction coast{*this, *manager, index, plot};
        terrain::Manager local{*manager};
        auto* map = manager->effects.terrain
            ? manager->effects.terrain->world.build.game.grants.game.EditMap() : nullptr;
        auto* owner = map && map->terrain_manager ? map->terrain_manager : &local;
        owner->ClearCoastalFlooding(record);
        const BuildingTerrain terrain{*manager->map, *manager};
        terrain.EnumerateCityCoastalLowlands(record->key, [&](PlotCoord location) {
            coast.Complete(terrain.world.map.GetPlotIndex(location));
        });
    }
    if (wonders && wonders->world.definitions.contains(index)) {
        auto& world = wonders->world;
        const auto& special = world.definitions.at(index);
        auto& plots = world.builder.game.plots;
        const auto* site = world.builder.yields.map.GetPlot(plot);
        if (site && special.bridge) plots.at(plot).SetDomainValid(4, true);
        if (site && special.canal) {
            plots.at(plot).SetDomainValid(1, true);
            world.MarkAdjacentCitiesNavigable(*site);
            world.VisitCanalConnections(queue, *site, [&](DistrictProduction&, auto type, const Map::Plot& p) {
                queue.PostCreateDistrict(type, p.index, false);
            });
        }
    } else if (pillage && pillage->bridge && pillage->bridge(index) && Valid(pillage->plots, plot)) {
        pillage->plots[plot].SetDomainValid(4, true);
    }
    if (def.rules.wonder && wonders) wonders->WonderConstructionComplete(index, plot, transfer);
}

// Linux XP2 RVA 0x2bd49e0
void BuildingProduction::OnPostConstructionComplete(std::int32_t index, bool transfer) const {
    if (Valid(definitions, index) && definitions[index].rules.wonder && wonders)
        wonders->PostWonderConstructionComplete(index, transfer);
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
    const auto* wonder = WonderFor(*this, index);
    const auto* production = effects.buildings;
    auto* city = production && production->wonders ? &production->wonders->city :
        production ? production->city : nullptr;
    const auto* work = completion.work;
    ValidateCompletion(index, completion, wonder);
    if (wonder) {
        if (wonder->acquire_plots) wonder->acquire_plots(wonder->free_tiles, false);
        else if (auto& game = wonder->world.builder.game; game.buyable)
            game.AcquirePlots(wonder->city, wonder->free_tiles, false);
        GrantCompletionYields(completion.definition_cost,
            WonderGrants{completion.economic, wonder->yield_percent, completion.grant_yield});
    } else {
        GrantCompletionYields(completion.definition_cost, completion);
    }
    auto& buildings = completion.buildings;
    const auto* defenses = production ? production->defenses : nullptr;
    const auto* combat = city ? &city->turn.combat : production ? production->combat : nullptr;
    const auto* district = effects.districts ? DistrictAt(*effects.districts, plot) : nullptr;
    const bool walls = production && Valid(production->definitions, index) &&
        production->definitions[index].outer_defense_strength > 0;
    auto* attack = walls && district && district->combat && combat && defenses && defenses->find_district
        ? defenses->find_district(district->combat->id) : nullptr;
    const auto can_attack = [&] {
        return attack && attack->CanAttack(combat->GetOuterDefenseHitPoints(*defenses, buildings),
            defenses->max_ranged_strength_trained, *combat);
    };
    const bool could_attack = can_attack();
    const Map* map = nullptr;
    if (production) {
        if (production->wonders) map = &production->wonders->world.builder.yields.map;
        else if (production->game) map = production->game->grants.game.map;
        else if (effects.districts) map = &effects.districts->world.map;
        else if (production->climate && production->climate->map) map = &production->climate->map->map;
    }
    if (map) buildings.SetBuildingLocation(index, map->GetPlotXY(plot), *map, effects.buildings);
    else buildings.SetBuildingLocation(index, plot, effects.buildings);
    buildings.SetEraCreatedToGameEra(index, completion.game_era);
    SetConstructionPlot(index, -1);
    if (production) production->OnConstructionComplete(*this, index, plot, false);
    if (work && work->report) work->report(BuildingEvent::plot_progress, index, plot, 100);
    // Use the same city appeal callback as building damage and repair.
    if (effects.pillage && effects.pillage->update_appeal) effects.pillage->update_appeal(plot);
    else if (effects.districts && effects.districts->update_appeal) effects.districts->update_appeal(plot);
    if (!could_attack && can_attack())
        attack->Restore(combat->GetOuterDefenseHitPoints(*defenses, buildings),
            defenses->max_ranged_strength_trained, *combat);
    if (work) {
        if (!work->visibility_disabled && work->revealed) {
            const auto state = work->revealed(plot);
            if (state && work->report) work->report(BuildingEvent::revealed, index, plot, state);
        }
        if (work->report) work->report(BuildingEvent::finished, index, -1, 1);
    }
    const auto location = buildings.GetBuildingLocation(index);
    auto* game = city && city->districts.world ? &city->districts.world->grants.game : nullptr;
    const auto* live = game && game->components ? stats::GameStats::Get(*game->components) : nullptr;
    if (completion.stats && (!live || completion.stats != &live->buildings))
        completion.stats->OnBuildingConstructed(index, location, true);
    if (game) game->GetSignals().building_constructed.Emit(city, index, location, true);
    if (work && work->game_constructed) work->game_constructed(index, location, true);
    if (work && work->player_constructed)
        work->player_constructed(index, city ? city->key.id : production ? production->city_id : UINT32_MAX);
    if (production) production->OnPostConstructionComplete(index, false);
    return true;
}

// Linux XP2 RVA 0x2858e80
bool CityBuildQueue::CheckIfBuildingFinished(const ProductionRules& rules, BuildProgressStatus& status,
    const BuildingCompletion* completion) {
    return CheckIfBuildingFinished(Front(), rules, status, completion);
}

// Linux XP2 RVA 0x2858e80
bool CityBuildQueue::CheckIfBuildingFinished(const BuildQueueNode* node, const ProductionRules& rules,
    BuildProgressStatus& status, const BuildingCompletion* completion) {
    status.finished = false;
    if (!node || node->item.kind != ProductionKind::building) return false;
    status.cost = Front() ? OrderCost(*this, Front()->item, rules) : 0;
    const auto index = node->GetBuildingType();
    const auto* production = effects.buildings;
    if (production && !Valid(production->definitions, index)) return false;
    if (!Valid(buildings_q8, index)) return false;
    status.progress_q8 = buildings_q8[index];
    if (status.progress_q8 < FromWhole(status.cost)) return false;
    const auto* def = production ? &production->definitions[index] : nullptr;
    if (!completion && def) completion = def->completion;
    if (completion && !completion->buildings.IsPillaged(index) && GetConstructionPlot(index) != -1)
        ValidateCompletion(index, *completion, WonderFor(*this, index));
    JustPopFront();
    previous_type_hash = def ? def->rules.type_hash : rules.type_hash;
    if (completion) {
        auto& buildings = completion->buildings;
        if (buildings.IsPillaged(index)) {
            // SetBuildingPercentComplete re-queries the repaired type, even for a different front.
            const auto cost = def ? GetBuildingProductionCost(index) : status.cost;
            buildings.SetPillaged(index, false, false, -1, *this, cost);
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
    case ProductionKind::district: return CheckIfDistrictFinished(rules, status);
    case ProductionKind::project: return CheckIfProjectFinished(rules, status);
    }
    return false;
}

// Linux XP2 RVA 0x284e030
bool CityBuildQueue::AddProgress(const ProductionRules& supplied, std::int32_t amount_q8,
    std::int32_t base_q8, bool allow_overflow, const BuildingCompletion* completion) {
    auto rules = supplied;
    const auto building = GetCurrentProductionBuilding();
    if (effects.buildings && building != -1) {
        ConstructionResults result;
        if (!CanConstruct(building, result, true)) {
            PopFront();
            CheckProduction();
            completion = nullptr;
            if (Front()) {
                if (effects.rules_for) rules = effects.rules_for(*Front());
                else if (Front()->item.kind == ProductionKind::building &&
                         Valid(effects.buildings->definitions, Front()->item.index))
                    rules = effects.buildings->definitions[Front()->item.index].rules;
                else if (effects.units && effects.units->rules_for) rules = effects.units->rules_for(*Front());
                else if (!(effects.districts && Front()->item.kind == ProductionKind::district) &&
                         !(effects.projects && Front()->item.kind == ProductionKind::project))
                    throw std::invalid_argument("missing cost and hash after building rejection");
            }
        }
        const auto index = GetCurrentProductionBuilding();
        if (!completion && Valid(effects.buildings->definitions, index))
            completion = effects.buildings->definitions[index].completion;
    }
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
    const auto cost = FromWhole(OrderCost(*this, item, rules));
    const auto remaining = std::max(0, Subtract(cost, GetCurrentBuildProgress()));
    ProgressUpdateParameters update;
    update.amount_q8 = Add(amount_q8, overflow_q8);
    if (item.kind == ProductionKind::unit) {
        UpdateUnitProgress(front, rules, update);
    } else if (item.kind == ProductionKind::building) {
        UpdateBuildingProgress(front, rules, update, completion);
    } else if (item.kind == ProductionKind::district) {
        UpdateDistrictProgress(front, rules, update);
    } else {
        UpdateProjectProgress(front, rules, update);
    }
    ClearOverflow();
    BuildProgressStatus status;
    auto current = rules;
    if (Front() && *Front() != front) {
        if (effects.rules_for) current = effects.rules_for(*Front());
        else if (effects.units && effects.units->rules_for) current = effects.units->rules_for(*Front());
        else if (!(effects.districts && Front()->item.kind == ProductionKind::district) &&
                 !(effects.projects && Front()->item.kind == ProductionKind::project)) {
            throw std::invalid_argument("missing cost and hash for replacement order");
        }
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
    const auto cost = FromWhole(OrderCost(*this, Front()->item, rules));
    return AddProgress(rules, Subtract(cost, GetCurrentBuildProgress()), completion);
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

// Linux XP2 RVA 0x1fe6b80
const std::vector<BuildQueueNode>& CityBuildQueue::GetQueue() const noexcept {
    return entries;
}

// Linux XP2 RVA 0x1fe6ee0
std::vector<BuildQueueNode>& CityBuildQueue::GetQueue() noexcept {
    return entries;
}

// Linux XP2 RVA 0x1fe2420
bool CityBuildQueue::IsEmpty() const noexcept {
    return GetQueue().empty();
}

// Linux XP2 RVA 0x285fe90
bool CityBuildQueue::IsEmpty() noexcept {
    return GetQueue().empty();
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
    bool changed;
    if (effects.units && Front()->item.kind == ProductionKind::unit) changed = OnNewFrontUnit();
    else if (effects.buildings && Front()->item.kind == ProductionKind::building) changed = OnNewFrontBuilding();
    else if (effects.districts && Front()->item.kind == ProductionKind::district) changed = OnNewFrontDistrict();
    else if (effects.projects && Front()->item.kind == ProductionKind::project) changed = OnNewFrontProject();
    else changed = kind < effects.new_front.size() && effects.new_front[kind] && effects.new_front[kind]();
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
    return IsEmpty() ? nullptr : &GetQueue().front();
}

// Linux XP2 RVA 0x1fe48a0
BuildQueueNode* CityBuildQueue::Front() noexcept {
    return IsEmpty() ? nullptr : &GetQueue().front();
}

// Linux XP2 RVA 0x2850fc0
void CityBuildQueue::ClearOverflow() noexcept {
    overflow_q8 = 0;
}

}  // namespace c6

namespace c6 {

// Linux XP2 RVA 0x2822ab0
BuildParameters* CityBuildOperation::EditParameters(BuildQueueNode* parameters) {
    return static_cast<BuildParameters*>(parameters);
}

// Linux XP2 RVA 0x2822ac0
const BuildParameters* CityBuildOperation::GetParameters(const BuildQueueNode* parameters) {
    return static_cast<const BuildParameters*>(parameters);
}

}  // namespace c6

#if 0 // XP2 scaffold
// GameCore::City::BuildQueue
// XP2 pending 0x285ce10
void c6::CityBuildQueue::RestoreVisualState() {
    /* XP2 assembly
    0x285ce10: ret
    */
    throw "TODO: reconstruct 0x285ce10";
}
// XP2 pending 0x285ce20
void c6::CityBuildQueue::RestoreVisibility() {
    /* XP2 assembly
    0x285ce20: ret
    */
    throw "TODO: reconstruct 0x285ce20";
}
// XP2 pending 0x285ce30
AutoVariableString c6::CityBuildQueue::toString() const {
    /* XP2 assembly
    0x285ce30: push   rbp
    0x285ce31: push   r15
    0x285ce33: push   r14
    0x285ce35: push   r13
    0x285ce37: push   r12
    0x285ce39: push   rbx
    0x285ce3a: sub    rsp,0x28
    0x285ce3e: mov    r14,rsi
    0x285ce41: mov    rbx,rdi
    0x285ce44: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x285ce49: mov    esi,0x200
    0x285ce4e: mov    rdi,rbx
    0x285ce51: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x285ce56: mov    r15d,DWORD PTR [r14+0x1f0]
    0x285ce5d: lea    rdi,[r14+0x310]
    0x285ce64: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ce69: mov    r12d,eax
    0x285ce6c: lea    rdi,[r14+0x30c]
    0x285ce73: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ce78: mov    r13d,eax
    0x285ce7b: lea    rdi,[r14+0x1f4]
    0x285ce82: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ce87: mov    ebp,eax
    0x285ce89: lea    rsi,[rip+0x6c3eb3]        # 2f20d43 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x7d3>
    0x285ce90: xor    eax,eax
    0x285ce92: mov    rdi,rbx
    0x285ce95: mov    edx,r15d
    0x285ce98: mov    ecx,r12d
    0x285ce9b: mov    r8d,r13d
    0x285ce9e: mov    r9d,ebp
    0x285cea1: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x285cea6: lea    rsi,[rip+0x6c3f0c]        # 2f20db9 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x849>
    0x285cead: mov    rdi,rbx
    0x285ceb0: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285ceb5: lea    rdi,[r14+0x314]
    0x285cebc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cec1: mov    DWORD PTR [rsp+0x8],eax
    0x285cec5: lea    rsi,[rsp+0x8]
    0x285ceca: mov    rdi,rbx
    0x285cecd: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285ced2: lea    rsi,[rip+0x6c3f02]        # 2f20ddb <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x86b>
    0x285ced9: mov    rdi,rbx
    0x285cedc: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cee1: lea    rdi,[r14+0x318]
    0x285cee8: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285ceed: mov    DWORD PTR [rsp+0x8],eax
    0x285cef1: lea    rsi,[rsp+0x8]
    0x285cef6: mov    rdi,rbx
    0x285cef9: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cefe: lea    rsi,[rip+0x6c3f00]        # 2f20e05 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x895>
    0x285cf05: mov    rdi,rbx
    0x285cf08: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf0d: lea    rdi,[r14+0x31c]
    0x285cf14: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf19: mov    DWORD PTR [rsp+0x8],eax
    0x285cf1d: lea    rsi,[rsp+0x8]
    0x285cf22: mov    rdi,rbx
    0x285cf25: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cf2a: lea    rsi,[rip+0x6c3ef7]        # 2f20e28 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x8b8>
    0x285cf31: mov    rdi,rbx
    0x285cf34: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf39: lea    rdi,[r14+0x320]
    0x285cf40: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf45: mov    DWORD PTR [rsp+0x8],eax
    0x285cf49: lea    rsi,[rsp+0x8]
    0x285cf4e: mov    rdi,rbx
    0x285cf51: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cf56: lea    rsi,[rip+0x6c3eec]        # 2f20e49 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x8d9>
    0x285cf5d: mov    rdi,rbx
    0x285cf60: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf65: lea    rdi,[r14+0x324]
    0x285cf6c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf71: mov    DWORD PTR [rsp+0x8],eax
    0x285cf75: lea    rsi,[rsp+0x8]
    0x285cf7a: mov    rdi,rbx
    0x285cf7d: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cf82: lea    rsi,[rip+0x6c3ef4]        # 2f20e7d <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x90d>
    0x285cf89: mov    rdi,rbx
    0x285cf8c: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cf91: lea    rdi,[r14+0x328]
    0x285cf98: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285cf9d: mov    DWORD PTR [rsp+0x8],eax
    0x285cfa1: lea    rsi,[rsp+0x8]
    0x285cfa6: mov    rdi,rbx
    0x285cfa9: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285cfae: lea    rsi,[rip+0x6c3efc]        # 2f20eb1 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x941>
    0x285cfb5: mov    rdi,rbx
    0x285cfb8: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cfbd: lea    rsi,[r14+0x390]
    0x285cfc4: mov    rdi,rbx
    0x285cfc7: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285cfcc: lea    rsi,[rip+0x6c3ef5]        # 2f20ec8 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x958>
    0x285cfd3: mov    rdi,rbx
    0x285cfd6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cfdb: lea    rsi,[r14+0x3ad]
    0x285cfe2: mov    rdi,rbx
    0x285cfe5: call   1f8c1b0 <operator<<(AutoVariableString&, bool const&)@plt>
    0x285cfea: lea    rsi,[rip+0x6c3f00]        # 2f20ef1 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x981>
    0x285cff1: mov    rdi,rbx
    0x285cff4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285cff9: lea    rdi,[r14+0x3b0]
    0x285d000: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x285d005: mov    DWORD PTR [rsp+0x8],eax
    0x285d009: lea    rsi,[rsp+0x8]
    0x285d00e: mov    rdi,rbx
    0x285d011: call   1ef3e00 <operator<<(AutoVariableString&, int const&)@plt>
    0x285d016: lea    rsi,[rip+0x6c3efe]        # 2f20f1b <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9ab>
    0x285d01d: mov    rdi,rbx
    0x285d020: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d025: lea    rsi,[r14+0x308]
    0x285d02c: mov    rdi,rbx
    0x285d02f: call   1e51ec0 <operator<<(AutoVariableString&, FixedPointT<8u> const&)@plt>
    0x285d034: lea    rsi,[rip+0x6c3f01]        # 2f20f3c <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9cc>
    0x285d03b: mov    rdi,rbx
    0x285d03e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d043: lea    rsi,[r14+0x218]
    0x285d04a: mov    rdi,rbx
    0x285d04d: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d052: lea    rsi,[rip+0x6c3efb]        # 2f20f54 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9e4>
    0x285d059: mov    rdi,rbx
    0x285d05c: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d061: lea    rsi,[r14+0x290]
    0x285d068: mov    rdi,rbx
    0x285d06b: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d070: lea    rsi,[rip+0x6c3ef5]        # 2f20f6c <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0x9fc>
    0x285d077: mov    rdi,rbx
    0x285d07a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d07f: lea    rsi,[r14+0x230]
    0x285d086: mov    rdi,rbx
    0x285d089: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d08e: lea    rsi,[rip+0x6c3eeb]        # 2f20f80 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa10>
    0x285d095: mov    rdi,rbx
    0x285d098: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d09d: lea    rsi,[r14+0x248]
    0x285d0a4: mov    rdi,rbx
    0x285d0a7: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d0ac: lea    rsi,[rip+0x6c3ee5]        # 2f20f98 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa28>
    0x285d0b3: mov    rdi,rbx
    0x285d0b6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d0bb: lea    rsi,[r14+0x260]
    0x285d0c2: mov    rdi,rbx
    0x285d0c5: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d0ca: lea    rsi,[rip+0x6c3ede]        # 2f20faf <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa3f>
    0x285d0d1: mov    rdi,rbx
    0x285d0d4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d0d9: lea    rsi,[r14+0x278]
    0x285d0e0: mov    rdi,rbx
    0x285d0e3: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d0e8: lea    rsi,[rip+0x6c3ed2]        # 2f20fc1 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa51>
    0x285d0ef: mov    rdi,rbx
    0x285d0f2: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d0f7: lea    rsi,[r14+0x2a8]
    0x285d0fe: mov    rdi,rbx
    0x285d101: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d106: lea    rsi,[rip+0x6c3ed8]        # 2f20fe5 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa75>
    0x285d10d: mov    rdi,rbx
    0x285d110: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d115: lea    rsi,[r14+0x2c0]
    0x285d11c: mov    rdi,rbx
    0x285d11f: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d124: lea    rsi,[rip+0x6c3eda]        # 2f21005 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa95>
    0x285d12b: mov    rdi,rbx
    0x285d12e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d133: lea    rsi,[r14+0x2d8]
    0x285d13a: mov    rdi,rbx
    0x285d13d: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d142: lea    rsi,[rip+0x6c3ee0]        # 2f21029 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xab9>
    0x285d149: mov    rdi,rbx
    0x285d14c: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d151: lea    rsi,[r14+0x2f0]
    0x285d158: mov    rdi,rbx
    0x285d15b: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d160: lea    rsi,[rip+0x6c3ee5]        # 2f2104c <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xadc>
    0x285d167: mov    rdi,rbx
    0x285d16a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d16f: lea    rsi,[r14+0x360]
    0x285d176: mov    rdi,rbx
    0x285d179: call   1e26ee0 <AutoVariableString& operator<< <int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d17e: lea    rsi,[rip+0x6c3edc]        # 2f21061 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xaf1>
    0x285d185: mov    rdi,rbx
    0x285d188: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d18d: lea    rsi,[r14+0x330]
    0x285d194: mov    rdi,rbx
    0x285d197: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d19c: lea    rsi,[rip+0x6c3ef5]        # 2f21098 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb28>
    0x285d1a3: mov    rdi,rbx
    0x285d1a6: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d1ab: lea    rsi,[r14+0x348]
    0x285d1b2: mov    rdi,rbx
    0x285d1b5: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d1ba: lea    rsi,[rip+0x6c3f0c]        # 2f210cd <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb5d>
    0x285d1c1: mov    rdi,rbx
    0x285d1c4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d1c9: lea    rsi,[r14+0x200]
    0x285d1d0: mov    rdi,rbx
    0x285d1d3: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d1d8: lea    rsi,[rip+0x6c3f0a]        # 2f210e9 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb79>
    0x285d1df: mov    rdi,rbx
    0x285d1e2: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d1e7: lea    rsi,[r14+0x378]
    0x285d1ee: mov    rdi,rbx
    0x285d1f1: call   1e439f0 <AutoVariableString& operator<< <GameCore::City::FeatureOverride, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::FeatureOverride, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x285d1f6: lea    rsi,[rip+0x6c3f03]        # 2f21100 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xb90>
    0x285d1fd: mov    rdi,rbx
    0x285d200: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d205: lea    rsi,[r14+0x3a8]
    0x285d20c: mov    rdi,rbx
    0x285d20f: call   1e40710 <operator<<(AutoVariableString&, unsigned int const&)@plt>
    0x285d214: lea    rsi,[rip+0x6c3f06]        # 2f21121 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xbb1>
    0x285d21b: mov    rdi,rbx
    0x285d21e: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x285d223: lea    rdi,[rsp+0x8]
    0x285d228: mov    rsi,r14
    0x285d22b: call   1f352f0 <GameCore::City::BuildQueueType::toString() const@plt>
    0x285d230: lea    rsi,[rsp+0x8]
    0x285d235: mov    rdi,rbx
    0x285d238: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x285d23d: lea    rdi,[rsp+0x8]
    0x285d242: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x285d247: mov    rax,rbx
    0x285d24a: add    rsp,0x28
    0x285d24e: pop    rbx
    0x285d24f: pop    r12
    0x285d251: pop    r13
    0x285d253: pop    r14
    0x285d255: pop    r15
    0x285d257: pop    rbp
    0x285d258: ret
    0x285d259: mov    r14,rax
    0x285d25c: lea    rdi,[rsp+0x8]
    0x285d261: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x285d266: jmp    285d27b
    0x285d268: jmp    285d278
    0x285d26a: jmp    285d278
    0x285d26c: jmp    285d278
    0x285d26e: jmp    285d278
    0x285d270: jmp    285d278
    0x285d272: jmp    285d278
    0x285d274: jmp    285d278
    0x285d276: jmp    285d278
    0x285d278: mov    r14,rax
    0x285d27b: mov    rdi,rbx
    0x285d27e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x285d283: mov    rdi,r14
    0x285d286: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x285ce30";
}
// XP2 pending 0x285d290
uint c6::CityBuildQueue::GetConstructionLocationListSize() const {
    /* XP2 assembly
    0x285d290: add    rdi,0x290
    0x285d297: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x285d290";
}
// XP2 pending 0x285d2a0
uint c6::CityBuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d2a0: push   rbp
    0x285d2a1: push   r14
    0x285d2a3: push   rbx
    0x285d2a4: mov    ebp,edx
    0x285d2a6: mov    r14,rsi
    0x285d2a9: mov    rbx,rdi
    0x285d2ac: add    rbx,0x290
    0x285d2b3: mov    rdi,rbx
    0x285d2b6: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d2bb: test   r14,r14
    0x285d2be: je     285d2ec
    0x285d2c0: cmp    eax,ebp
    0x285d2c2: ja     285d2ce
    0x285d2c4: mov    rdi,rbx
    0x285d2c7: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d2cc: mov    ebp,eax
    0x285d2ce: test   ebp,ebp
    0x285d2d0: je     285d2f0
    0x285d2d2: mov    rdi,rbx
    0x285d2d5: call   1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x285d2da: mov    edx,ebp
    0x285d2dc: add    rdx,rdx
    0x285d2df: mov    rdi,r14
    0x285d2e2: mov    rsi,rax
    0x285d2e5: call   1e25e30 <memcpy@plt>
    0x285d2ea: jmp    285d2f2
    0x285d2ec: mov    ebp,eax
    0x285d2ee: jmp    285d2f2
    0x285d2f0: xor    ebp,ebp
    0x285d2f2: mov    eax,ebp
    0x285d2f4: pop    rbx
    0x285d2f5: pop    r14
    0x285d2f7: pop    rbp
    0x285d2f8: ret
    */
    throw "TODO: reconstruct 0x285d2a0";
}
// XP2 pending 0x285d300
uint c6::CityBuildQueue::GetUnitListSize() const {
    /* XP2 assembly
    0x285d300: add    rdi,0x230
    0x285d307: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x285d300";
}
// XP2 pending 0x285d310
void c6::CityBuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d310: push   rbp
    0x285d311: push   r15
    0x285d313: push   r14
    0x285d315: push   r12
    0x285d317: push   rbx
    0x285d318: mov    r14d,edx
    0x285d31b: mov    rbx,rsi
    0x285d31e: mov    r15,rdi
    0x285d321: test   rbx,rbx
    0x285d324: je     285d362
    0x285d326: test   r14d,r14d
    0x285d329: je     285d362
    0x285d32b: lea    r12,[r15+0x230]
    0x285d332: xor    ebp,ebp
    0x285d334: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d340: mov    rdi,r12
    0x285d343: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d348: cmp    ebp,eax
    0x285d34a: jae    285d362
    0x285d34c: mov    rdi,r15
    0x285d34f: mov    esi,ebp
    0x285d351: call   1e98480 <GameCore::City::BuildQueue::GetProgress(GameCore::UnitTypes) const@plt>
    0x285d356: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d359: add    rbp,0x1
    0x285d35d: cmp    ebp,r14d
    0x285d360: jb     285d340
    0x285d362: pop    rbx
    0x285d363: pop    r12
    0x285d365: pop    r14
    0x285d367: pop    r15
    0x285d369: pop    rbp
    0x285d36a: ret
    */
    throw "TODO: reconstruct 0x285d310";
}
// XP2 pending 0x285d370
void c6::CityBuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d370: push   rbp
    0x285d371: push   r15
    0x285d373: push   r14
    0x285d375: push   r12
    0x285d377: push   rbx
    0x285d378: mov    r14d,edx
    0x285d37b: mov    rbx,rsi
    0x285d37e: mov    r15,rdi
    0x285d381: test   rbx,rbx
    0x285d384: je     285d3c4
    0x285d386: test   r14d,r14d
    0x285d389: je     285d3c4
    0x285d38b: lea    r12,[r15+0x230]
    0x285d392: xor    ebp,ebp
    0x285d394: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d3a0: mov    rdi,r12
    0x285d3a3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d3a8: cmp    ebp,eax
    0x285d3aa: jae    285d3c4
    0x285d3ac: xor    edx,edx
    0x285d3ae: mov    rdi,r15
    0x285d3b1: mov    esi,ebp
    0x285d3b3: call   1f8f450 <GameCore::City::BuildQueue::GetUnitProductionCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d3b8: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d3bb: add    rbp,0x1
    0x285d3bf: cmp    ebp,r14d
    0x285d3c2: jb     285d3a0
    0x285d3c4: pop    rbx
    0x285d3c5: pop    r12
    0x285d3c7: pop    r14
    0x285d3c9: pop    r15
    0x285d3cb: pop    rbp
    0x285d3cc: ret
    */
    throw "TODO: reconstruct 0x285d370";
}
// XP2 pending 0x285d3d0
void c6::CityBuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d3d0: push   rbp
    0x285d3d1: push   r15
    0x285d3d3: push   r14
    0x285d3d5: push   r12
    0x285d3d7: push   rbx
    0x285d3d8: mov    r14d,edx
    0x285d3db: mov    rbx,rsi
    0x285d3de: mov    r15,rdi
    0x285d3e1: test   rbx,rbx
    0x285d3e4: je     285d422
    0x285d3e6: test   r14d,r14d
    0x285d3e9: je     285d422
    0x285d3eb: lea    r12,[r15+0x230]
    0x285d3f2: xor    ebp,ebp
    0x285d3f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d400: mov    rdi,r12
    0x285d403: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d408: cmp    ebp,eax
    0x285d40a: jae    285d422
    0x285d40c: mov    rdi,r15
    0x285d40f: mov    esi,ebp
    0x285d411: call   1f2c2b0 <GameCore::City::BuildQueue::GetUnitCorpsProductionCost(GameCore::UnitTypes) const@plt>
    0x285d416: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d419: add    rbp,0x1
    0x285d41d: cmp    ebp,r14d
    0x285d420: jb     285d400
    0x285d422: pop    rbx
    0x285d423: pop    r12
    0x285d425: pop    r14
    0x285d427: pop    r15
    0x285d429: pop    rbp
    0x285d42a: ret
    */
    throw "TODO: reconstruct 0x285d3d0";
}
// XP2 pending 0x285d430
void c6::CityBuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d430: push   rbp
    0x285d431: push   r15
    0x285d433: push   r14
    0x285d435: push   r12
    0x285d437: push   rbx
    0x285d438: mov    r14d,edx
    0x285d43b: mov    rbx,rsi
    0x285d43e: mov    r15,rdi
    0x285d441: test   rbx,rbx
    0x285d444: je     285d482
    0x285d446: test   r14d,r14d
    0x285d449: je     285d482
    0x285d44b: lea    r12,[r15+0x230]
    0x285d452: xor    ebp,ebp
    0x285d454: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d460: mov    rdi,r12
    0x285d463: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d468: cmp    ebp,eax
    0x285d46a: jae    285d482
    0x285d46c: mov    rdi,r15
    0x285d46f: mov    esi,ebp
    0x285d471: call   1f4bd80 <GameCore::City::BuildQueue::GetUnitArmyProductionCost(GameCore::UnitTypes) const@plt>
    0x285d476: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d479: add    rbp,0x1
    0x285d47d: cmp    ebp,r14d
    0x285d480: jb     285d460
    0x285d482: pop    rbx
    0x285d483: pop    r12
    0x285d485: pop    r14
    0x285d487: pop    r15
    0x285d489: pop    rbp
    0x285d48a: ret
    */
    throw "TODO: reconstruct 0x285d430";
}
// XP2 pending 0x285d490
void c6::CityBuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d490: push   rbp
    0x285d491: push   r15
    0x285d493: push   r14
    0x285d495: push   r12
    0x285d497: push   rbx
    0x285d498: mov    r14d,edx
    0x285d49b: mov    r15,rsi
    0x285d49e: mov    r12,rdi
    0x285d4a1: test   r15,r15
    0x285d4a4: je     285d505
    0x285d4a6: mov    rdi,r12
    0x285d4a9: call   1e0ee10 <GameCore::City::BuildQueue::GetCity() const@plt>
    0x285d4ae: mov    rdi,rax
    0x285d4b1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x285d4b6: mov    edi,eax
    0x285d4b8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x285d4bd: mov    rdi,rax
    0x285d4c0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x285d4c5: test   r14d,r14d
    0x285d4c8: je     285d505
    0x285d4ca: lea    rbx,[r12+0x230]
    0x285d4d2: xor    ebp,ebp
    0x285d4d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d4e0: mov    rdi,rbx
    0x285d4e3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d4e8: cmp    ebp,eax
    0x285d4ea: jae    285d505
    0x285d4ec: xor    edx,edx
    0x285d4ee: mov    rdi,r12
    0x285d4f1: mov    esi,ebp
    0x285d4f3: call   1e09480 <GameCore::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d4f8: mov    DWORD PTR [r15+rbp*4],eax
    0x285d4fc: add    rbp,0x1
    0x285d500: cmp    ebp,r14d
    0x285d503: jb     285d4e0
    0x285d505: pop    rbx
    0x285d506: pop    r12
    0x285d508: pop    r14
    0x285d50a: pop    r15
    0x285d50c: pop    rbp
    0x285d50d: ret
    */
    throw "TODO: reconstruct 0x285d490";
}
// XP2 pending 0x285d510
void c6::CityBuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d510: push   rbp
    0x285d511: push   r15
    0x285d513: push   r14
    0x285d515: push   r12
    0x285d517: push   rbx
    0x285d518: mov    r14d,edx
    0x285d51b: mov    r15,rsi
    0x285d51e: mov    r12,rdi
    0x285d521: test   r15,r15
    0x285d524: je     285d588
    0x285d526: mov    rdi,r12
    0x285d529: call   1e0ee10 <GameCore::City::BuildQueue::GetCity() const@plt>
    0x285d52e: mov    rdi,rax
    0x285d531: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x285d536: mov    edi,eax
    0x285d538: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x285d53d: mov    rdi,rax
    0x285d540: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x285d545: test   r14d,r14d
    0x285d548: je     285d588
    0x285d54a: lea    rbx,[r12+0x230]
    0x285d552: xor    ebp,ebp
    0x285d554: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d560: mov    rdi,rbx
    0x285d563: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d568: cmp    ebp,eax
    0x285d56a: jae    285d588
    0x285d56c: mov    edx,0x1
    0x285d571: mov    rdi,r12
    0x285d574: mov    esi,ebp
    0x285d576: call   1e09480 <GameCore::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d57b: mov    DWORD PTR [r15+rbp*4],eax
    0x285d57f: add    rbp,0x1
    0x285d583: cmp    ebp,r14d
    0x285d586: jb     285d560
    0x285d588: pop    rbx
    0x285d589: pop    r12
    0x285d58b: pop    r14
    0x285d58d: pop    r15
    0x285d58f: pop    rbp
    0x285d590: ret
    */
    throw "TODO: reconstruct 0x285d510";
}
// XP2 pending 0x285d5a0
void c6::CityBuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d5a0: push   rbp
    0x285d5a1: push   r15
    0x285d5a3: push   r14
    0x285d5a5: push   r12
    0x285d5a7: push   rbx
    0x285d5a8: mov    r14d,edx
    0x285d5ab: mov    r15,rsi
    0x285d5ae: mov    r12,rdi
    0x285d5b1: test   r15,r15
    0x285d5b4: je     285d618
    0x285d5b6: mov    rdi,r12
    0x285d5b9: call   1e0ee10 <GameCore::City::BuildQueue::GetCity() const@plt>
    0x285d5be: mov    rdi,rax
    0x285d5c1: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x285d5c6: mov    edi,eax
    0x285d5c8: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x285d5cd: mov    rdi,rax
    0x285d5d0: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x285d5d5: test   r14d,r14d
    0x285d5d8: je     285d618
    0x285d5da: lea    rbx,[r12+0x230]
    0x285d5e2: xor    ebp,ebp
    0x285d5e4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d5f0: mov    rdi,rbx
    0x285d5f3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d5f8: cmp    ebp,eax
    0x285d5fa: jae    285d618
    0x285d5fc: mov    edx,0x2
    0x285d601: mov    rdi,r12
    0x285d604: mov    esi,ebp
    0x285d606: call   1e09480 <GameCore::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x285d60b: mov    DWORD PTR [r15+rbp*4],eax
    0x285d60f: add    rbp,0x1
    0x285d613: cmp    ebp,r14d
    0x285d616: jb     285d5f0
    0x285d618: pop    rbx
    0x285d619: pop    r12
    0x285d61b: pop    r14
    0x285d61d: pop    r15
    0x285d61f: pop    rbp
    0x285d620: ret
    */
    throw "TODO: reconstruct 0x285d5a0";
}
// XP2 pending 0x285d630
uint c6::CityBuildQueue::GetBuildingListSize() const {
    /* XP2 assembly
    0x285d630: add    rdi,0x218
    0x285d637: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x285d630";
}
// XP2 pending 0x285d640
void c6::CityBuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d640: push   rbp
    0x285d641: push   r15
    0x285d643: push   r14
    0x285d645: push   r12
    0x285d647: push   rbx
    0x285d648: mov    r14d,edx
    0x285d64b: mov    rbx,rsi
    0x285d64e: mov    r15,rdi
    0x285d651: test   rbx,rbx
    0x285d654: je     285d692
    0x285d656: test   r14d,r14d
    0x285d659: je     285d692
    0x285d65b: lea    r12,[r15+0x218]
    0x285d662: xor    ebp,ebp
    0x285d664: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d670: mov    rdi,r12
    0x285d673: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d678: cmp    ebp,eax
    0x285d67a: jae    285d692
    0x285d67c: mov    rdi,r15
    0x285d67f: mov    esi,ebp
    0x285d681: call   1ec2b10 <GameCore::City::BuildQueue::GetProgress(GameCore::BuildingTypes) const@plt>
    0x285d686: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d689: add    rbp,0x1
    0x285d68d: cmp    ebp,r14d
    0x285d690: jb     285d670
    0x285d692: pop    rbx
    0x285d693: pop    r12
    0x285d695: pop    r14
    0x285d697: pop    r15
    0x285d699: pop    rbp
    0x285d69a: ret
    */
    throw "TODO: reconstruct 0x285d640";
}
// XP2 pending 0x285d6a0
void c6::CityBuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d6a0: push   rbp
    0x285d6a1: push   r15
    0x285d6a3: push   r14
    0x285d6a5: push   r12
    0x285d6a7: push   rbx
    0x285d6a8: mov    r14d,edx
    0x285d6ab: mov    rbx,rsi
    0x285d6ae: mov    r15,rdi
    0x285d6b1: test   rbx,rbx
    0x285d6b4: je     285d6f7
    0x285d6b6: test   r14d,r14d
    0x285d6b9: je     285d6f7
    0x285d6bb: lea    r12,[r15+0x218]
    0x285d6c2: xor    ebp,ebp
    0x285d6c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d6d0: mov    rdi,r12
    0x285d6d3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d6d8: cmp    ebp,eax
    0x285d6da: jae    285d6f7
    0x285d6dc: mov    edx,0xffffffff
    0x285d6e1: mov    rdi,r15
    0x285d6e4: mov    esi,ebp
    0x285d6e6: call   1f0c740 <GameCore::City::BuildQueue::GetBuildingProductionCost(GameCore::BuildingTypes, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x285d6eb: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d6ee: add    rbp,0x1
    0x285d6f2: cmp    ebp,r14d
    0x285d6f5: jb     285d6d0
    0x285d6f7: pop    rbx
    0x285d6f8: pop    r12
    0x285d6fa: pop    r14
    0x285d6fc: pop    r15
    0x285d6fe: pop    rbp
    0x285d6ff: ret
    */
    throw "TODO: reconstruct 0x285d6a0";
}
// XP2 pending 0x285d700
uint c6::CityBuildQueue::GetDistrictListSize() const {
    /* XP2 assembly
    0x285d700: add    rdi,0x248
    0x285d707: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x285d700";
}
// XP2 pending 0x285d710
void c6::CityBuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d710: push   rbp
    0x285d711: push   r15
    0x285d713: push   r14
    0x285d715: push   r12
    0x285d717: push   rbx
    0x285d718: mov    r14d,edx
    0x285d71b: mov    rbx,rsi
    0x285d71e: mov    r15,rdi
    0x285d721: test   rbx,rbx
    0x285d724: je     285d762
    0x285d726: test   r14d,r14d
    0x285d729: je     285d762
    0x285d72b: lea    r12,[r15+0x248]
    0x285d732: xor    ebp,ebp
    0x285d734: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d740: mov    rdi,r12
    0x285d743: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d748: cmp    ebp,eax
    0x285d74a: jae    285d762
    0x285d74c: mov    rdi,r15
    0x285d74f: mov    esi,ebp
    0x285d751: call   1e80870 <GameCore::City::BuildQueue::GetProgress(GameCore::DistrictTypes) const@plt>
    0x285d756: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d759: add    rbp,0x1
    0x285d75d: cmp    ebp,r14d
    0x285d760: jb     285d740
    0x285d762: pop    rbx
    0x285d763: pop    r12
    0x285d765: pop    r14
    0x285d767: pop    r15
    0x285d769: pop    rbp
    0x285d76a: ret
    */
    throw "TODO: reconstruct 0x285d710";
}
// XP2 pending 0x285d770
void c6::CityBuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d770: push   rbp
    0x285d771: push   r15
    0x285d773: push   r14
    0x285d775: push   r12
    0x285d777: push   rbx
    0x285d778: mov    r14d,edx
    0x285d77b: mov    rbx,rsi
    0x285d77e: mov    r15,rdi
    0x285d781: test   rbx,rbx
    0x285d784: je     285d7c7
    0x285d786: test   r14d,r14d
    0x285d789: je     285d7c7
    0x285d78b: lea    r12,[r15+0x248]
    0x285d792: xor    ebp,ebp
    0x285d794: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d7a0: mov    rdi,r12
    0x285d7a3: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d7a8: cmp    ebp,eax
    0x285d7aa: jae    285d7c7
    0x285d7ac: mov    edx,0xffffffff
    0x285d7b1: mov    rdi,r15
    0x285d7b4: mov    esi,ebp
    0x285d7b6: call   1e84030 <GameCore::City::BuildQueue::GetDistrictProductionCost(GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes) const@plt>
    0x285d7bb: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d7be: add    rbp,0x1
    0x285d7c2: cmp    ebp,r14d
    0x285d7c5: jb     285d7a0
    0x285d7c7: pop    rbx
    0x285d7c8: pop    r12
    0x285d7ca: pop    r14
    0x285d7cc: pop    r15
    0x285d7ce: pop    rbp
    0x285d7cf: ret
    */
    throw "TODO: reconstruct 0x285d770";
}
// XP2 pending 0x285d7d0
uint c6::CityBuildQueue::GetProjectListSize() const {
    /* XP2 assembly
    0x285d7d0: add    rdi,0x260
    0x285d7d7: jmp    1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x285d7d0";
}
// XP2 pending 0x285d7e0
void c6::CityBuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d7e0: push   rbp
    0x285d7e1: push   r15
    0x285d7e3: push   r14
    0x285d7e5: push   r12
    0x285d7e7: push   rbx
    0x285d7e8: mov    r14d,edx
    0x285d7eb: mov    rbx,rsi
    0x285d7ee: mov    r15,rdi
    0x285d7f1: test   rbx,rbx
    0x285d7f4: je     285d832
    0x285d7f6: test   r14d,r14d
    0x285d7f9: je     285d832
    0x285d7fb: lea    r12,[r15+0x260]
    0x285d802: xor    ebp,ebp
    0x285d804: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d810: mov    rdi,r12
    0x285d813: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d818: cmp    ebp,eax
    0x285d81a: jae    285d832
    0x285d81c: mov    rdi,r15
    0x285d81f: mov    esi,ebp
    0x285d821: call   1f1b860 <GameCore::City::BuildQueue::GetProgress(GameCore::ProjectTypes) const@plt>
    0x285d826: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d829: add    rbp,0x1
    0x285d82d: cmp    ebp,r14d
    0x285d830: jb     285d810
    0x285d832: pop    rbx
    0x285d833: pop    r12
    0x285d835: pop    r14
    0x285d837: pop    r15
    0x285d839: pop    rbp
    0x285d83a: ret
    */
    throw "TODO: reconstruct 0x285d7e0";
}
// XP2 pending 0x285d840
void c6::CityBuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x285d840: push   rbp
    0x285d841: push   r15
    0x285d843: push   r14
    0x285d845: push   r12
    0x285d847: push   rbx
    0x285d848: mov    r14d,edx
    0x285d84b: mov    rbx,rsi
    0x285d84e: mov    r15,rdi
    0x285d851: test   rbx,rbx
    0x285d854: je     285d892
    0x285d856: test   r14d,r14d
    0x285d859: je     285d892
    0x285d85b: lea    r12,[r15+0x260]
    0x285d862: xor    ebp,ebp
    0x285d864: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x285d870: mov    rdi,r12
    0x285d873: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x285d878: cmp    ebp,eax
    0x285d87a: jae    285d892
    0x285d87c: mov    rdi,r15
    0x285d87f: mov    esi,ebp
    0x285d881: call   1e8bcb0 <GameCore::City::BuildQueue::GetProjectProductionCost(GameCore::ProjectTypes) const@plt>
    0x285d886: mov    DWORD PTR [rbx+rbp*4],eax
    0x285d889: add    rbp,0x1
    0x285d88d: cmp    ebp,r14d
    0x285d890: jb     285d870
    0x285d892: pop    rbx
    0x285d893: pop    r12
    0x285d895: pop    r14
    0x285d897: pop    r15
    0x285d899: pop    rbp
    0x285d89a: ret
    */
    throw "TODO: reconstruct 0x285d840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::BuildQueue::ProgressUpdateParameters
// XP2 pending 0x285f5d0
c6::ProgressUpdateParameters::~ProgressUpdateParameters() {
    /* XP2 assembly
    0x285f5d0: add    rdi,0x10
    0x285f5d4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x285f5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::BuildQueueNode
// XP2 pending 0x28608a0
c6::BuildQueueNode::~BuildQueueNode() {
    /* XP2 assembly
    0x28608a0: push   rbx
    0x28608a1: mov    rbx,rdi
    0x28608a4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28608a9: mov    rdi,rbx
    0x28608ac: pop    rbx
    0x28608ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28608a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Buildings
// XP2 pending 0x2863730
c6::CityBuildings::~CityBuildings() {
    /* XP2 assembly
    0x2863730: push   r14
    0x2863732: push   rbx
    0x2863733: push   rax
    0x2863734: mov    rbx,rdi
    0x2863737: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x286373c: mov    rdi,rax
    0x286373f: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2863744: test   al,al
    0x2863746: je     286375c
    0x2863748: mov    rdi,rbx
    0x286374b: call   1f05e80 <GameCore::ParentPtr<GameCore::City::Instance>::IsNULL() const@plt>
    0x2863750: test   al,al
    0x2863752: jne    286375c
    0x2863754: mov    rdi,rbx
    0x2863757: call   1ec1db0 <GameCore::City::Buildings::RemoveAllBuildings()@plt>
    0x286375c: lea    rdi,[rbx+0x110]
    0x2863763: call   1f4c1a0 <eastl::vector<GameCore::City::BuildingName, eastl::allocator>::~vector()@plt>
    0x2863768: lea    rdi,[rbx+0xf8]
    0x286376f: call   1e70e80 <Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863774: lea    rdi,[rbx+0xe0]
    0x286377b: call   1e0e690 <Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863780: lea    rdi,[rbx+0xc8]
    0x2863787: call   1f5d0c0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286378c: lea    rdi,[rbx+0xb0]
    0x2863793: call   1ec6160 <Types::Vector<GameCore::City::WonderYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863798: lea    rdi,[rbx+0x98]
    0x286379f: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637a4: mov    rdi,rbx
    0x28637a7: sub    rdi,0xffffffffffffff80
    0x28637ab: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637b0: lea    rdi,[rbx+0x68]
    0x28637b4: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637b9: lea    rdi,[rbx+0x50]
    0x28637bd: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637c2: lea    rdi,[rbx+0x38]
    0x28637c6: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637cb: lea    rdi,[rbx+0x20]
    0x28637cf: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637d4: lea    rdi,[rbx+0x8]
    0x28637d8: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x28637dd: mov    rdi,rbx
    0x28637e0: add    rsp,0x8
    0x28637e4: pop    rbx
    0x28637e5: pop    r14
    0x28637e7: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x28637ec: mov    r14,rax
    0x28637ef: lea    rdi,[rbx+0x110]
    0x28637f6: call   1f4c1a0 <eastl::vector<GameCore::City::BuildingName, eastl::allocator>::~vector()@plt>
    0x28637fb: lea    rdi,[rbx+0xf8]
    0x2863802: call   1e70e80 <Types::Vector<GameCore::City::YieldChangeFromFeatures, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863807: lea    rdi,[rbx+0xe0]
    0x286380e: call   1e0e690 <Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863813: lea    rdi,[rbx+0xc8]
    0x286381a: call   1f5d0c0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286381f: lea    rdi,[rbx+0xb0]
    0x2863826: call   1ec6160 <Types::Vector<GameCore::City::WonderYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286382b: lea    rdi,[rbx+0x98]
    0x2863832: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863837: mov    rdi,rbx
    0x286383a: sub    rdi,0xffffffffffffff80
    0x286383e: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863843: lea    rdi,[rbx+0x68]
    0x2863847: call   1e06cd0 <Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286384c: lea    rdi,[rbx+0x50]
    0x2863850: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863855: lea    rdi,[rbx+0x38]
    0x2863859: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x286385e: lea    rdi,[rbx+0x20]
    0x2863862: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863867: lea    rdi,[rbx+0x8]
    0x286386b: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2863870: mov    rdi,rbx
    0x2863873: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2863878: mov    rdi,r14
    0x286387b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2863730";
}
// XP2 pending 0x2863c30
GameCore::City::Buildings & c6::CityBuildings::operator=(const GameCore::City::Buildings & source) {
    /* XP2 assembly
    0x2863c30: push   rbp
    0x2863c31: push   r15
    0x2863c33: push   r14
    0x2863c35: push   r13
    0x2863c37: push   r12
    0x2863c39: push   rbx
    0x2863c3a: sub    rsp,0x48
    0x2863c3e: mov    rbx,rdi
    0x2863c41: mov    QWORD PTR [rsp+0x8],rsi
    0x2863c46: mov    rdi,rsi
    0x2863c49: call   1e8da00 <GameCore::ParentPtr<GameCore::City::Instance>::get() const@plt>
    0x2863c4e: mov    QWORD PTR [rsp+0x10],rbx
    0x2863c53: mov    rdi,rbx
    0x2863c56: mov    rsi,rax
    0x2863c59: call   1f0cb60 <GameCore::City::Buildings::Initialize(GameCore::City::Instance*)@plt>
    0x2863c5e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2863c63: mov    QWORD PTR [rsp+0x40],rax
    0x2863c68: mov    rdi,rax
    0x2863c6b: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2863c70: test   eax,eax
    0x2863c72: jle    2863d54
    0x2863c78: mov    rcx,QWORD PTR [rsp+0x8]
    0x2863c7d: lea    rax,[rcx+0x8]
    0x2863c81: mov    QWORD PTR [rsp+0x38],rax
    0x2863c86: mov    rax,QWORD PTR [rsp+0x10]
    0x2863c8b: lea    rdx,[rax+0x8]
    0x2863c8f: mov    QWORD PTR [rsp+0x30],rdx
    0x2863c94: lea    rdx,[rcx+0x20]
    0x2863c98: mov    QWORD PTR [rsp+0x28],rdx
    0x2863c9d: lea    rdx,[rax+0x20]
    0x2863ca1: mov    QWORD PTR [rsp+0x20],rdx
    0x2863ca6: lea    rdx,[rcx+0x38]
    0x2863caa: mov    QWORD PTR [rsp+0x18],rdx
    0x2863caf: lea    r12,[rax+0x38]
    0x2863cb3: lea    r13,[rcx+0x50]
    0x2863cb7: lea    r15,[rax+0x50]
    0x2863cbb: xor    ebp,ebp
    0x2863cbd: nop    DWORD PTR [rax]
    0x2863cc0: mov    rdi,QWORD PTR [rsp+0x38]
    0x2863cc5: mov    rsi,rbp
    0x2863cc8: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863ccd: movzx  r14d,WORD PTR [rax]
    0x2863cd1: mov    rdi,QWORD PTR [rsp+0x30]
    0x2863cd6: mov    rsi,rbp
    0x2863cd9: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863cde: mov    WORD PTR [rax],r14w
    0x2863ce2: mov    rdi,QWORD PTR [rsp+0x28]
    0x2863ce7: mov    rsi,rbp
    0x2863cea: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863cef: movzx  ebx,BYTE PTR [rax]
    0x2863cf2: mov    rdi,QWORD PTR [rsp+0x20]
    0x2863cf7: mov    rsi,rbp
    0x2863cfa: call   1ef4180 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863cff: mov    BYTE PTR [rax],bl
    0x2863d01: mov    rdi,QWORD PTR [rsp+0x18]
    0x2863d06: mov    rsi,rbp
    0x2863d09: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863d0e: movzx  ebx,WORD PTR [rax]
    0x2863d11: mov    rdi,r12
    0x2863d14: mov    rsi,rbp
    0x2863d17: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863d1c: mov    WORD PTR [rax],bx
    0x2863d1f: mov    rdi,r13
    0x2863d22: mov    rsi,rbp
    0x2863d25: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2863d2a: movzx  ebx,WORD PTR [rax]
    0x2863d2d: mov    rdi,r15
    0x2863d30: mov    rsi,rbp
    0x2863d33: call   1e14e90 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2863d38: mov    WORD PTR [rax],bx
    0x2863d3b: add    rbp,0x1
    0x2863d3f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2863d44: call   1ec2240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::GetCount() const@plt>
    0x2863d49: cdqe
    0x2863d4b: cmp    rbp,rax
    0x2863d4e: jl     2863cc0
    0x2863d54: mov    rbp,QWORD PTR [rsp+0x8]
    0x2863d59: lea    rsi,[rbp+0xc8]
    0x2863d60: mov    rbx,QWORD PTR [rsp+0x10]
    0x2863d65: lea    rdi,[rbx+0xc8]
    0x2863d6c: call   1eea860 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863d71: lea    rsi,[rbp+0xe0]
    0x2863d78: lea    rdi,[rbx+0xe0]
    0x2863d7f: call   1e7fa90 <Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::ExtraGreatWorkSlots, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863d84: add    rbp,0x110
    0x2863d8b: lea    rdi,[rbx+0x110]
    0x2863d92: mov    rsi,rbp
    0x2863d95: call   1f08af0 <eastl::vector<GameCore::City::BuildingName, eastl::allocator>::operator=(eastl::vector<GameCore::City::BuildingName, eastl::allocator> const&)@plt>
    0x2863d9a: mov    rax,rbx
    0x2863d9d: add    rsp,0x48
    0x2863da1: pop    rbx
    0x2863da2: pop    r12
    0x2863da4: pop    r13
    0x2863da6: pop    r14
    0x2863da8: pop    r15
    0x2863daa: pop    rbp
    0x2863dab: ret
    */
    throw "TODO: reconstruct 0x2863c30";
}
// XP2 pending 0x2864f30
void c6::CityBuildings::RestoreVisualState() {
    /* XP2 assembly
    0x2864f30: push   rbp
    0x2864f31: push   r15
    0x2864f33: push   r14
    0x2864f35: push   r13
    0x2864f37: push   r12
    0x2864f39: push   rbx
    0x2864f3a: sub    rsp,0x48
    0x2864f3e: mov    QWORD PTR [rsp+0x10],rdi
    0x2864f43: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x2864f48: mov    rdi,rax
    0x2864f4b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2864f50: mov    QWORD PTR [rsp+0x20],rax
    0x2864f55: lea    rdi,[rip+0x139ebd4]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2864f5c: call   1dfe620 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::capacity() const@plt>
    0x2864f61: cmp    eax,0xe
    0x2864f64: ja     2864f77
    0x2864f66: lea    rdi,[rip+0x139ebc3]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2864f6d: mov    esi,0xf
    0x2864f72: call   1fae1f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::reserve(unsigned int)@plt>
    0x2864f77: mov    rdi,QWORD PTR [rsp+0x10]
    0x2864f7c: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x2864f81: mov    rdi,rax
    0x2864f84: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x2864f89: mov    r14,rax
    0x2864f8c: mov    rdi,r14
    0x2864f8f: call   1e04420 <GameCore::City::Districts::Begin() const@plt>
    0x2864f94: mov    rbx,rax
    0x2864f97: mov    rdi,r14
    0x2864f9a: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x2864f9f: cmp    rbx,rax
    0x2864fa2: je     2865249
    0x2864fa8: mov    rax,QWORD PTR [rsp+0x10]
    0x2864fad: lea    rax,[rax+0x8]
    0x2864fb1: mov    QWORD PTR [rsp+0x18],rax
    0x2864fb6: lea    r15,[rip+0x139eb73]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2864fbd: mov    QWORD PTR [rsp+0x28],r14
    0x2864fc2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2864fd0: mov    QWORD PTR [rsp+0x38],rbx
    0x2864fd5: mov    esi,DWORD PTR [rbx]
    0x2864fd7: mov    rdi,r14
    0x2864fda: call   1f03be0 <GameCore::City::Districts::GetDistrictByID(unsigned int) const@plt>
    0x2864fdf: mov    rbp,rax
    0x2864fe2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2864fe7: mov    rbx,rax
    0x2864fea: mov    QWORD PTR [rsp+0x30],rbp
    0x2864fef: mov    rdi,rbp
    0x2864ff2: call   1f9b530 <GameCore::District::Instance::GetLocation() const@plt>
    0x2864ff7: mov    rdi,rbx
    0x2864ffa: mov    rsi,rax
    0x2864ffd: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x2865002: mov    ebp,eax
    0x2865004: mov    rdi,r15
    0x2865007: call   1f4ad20 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::clear()@plt>
    0x286500c: mov    rbx,QWORD PTR [rsp+0x18]
    0x2865011: mov    rdi,rbx
    0x2865014: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2865019: mov    r12,rax
    0x286501c: mov    rdi,rbx
    0x286501f: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2865024: cmp    r12,rax
    0x2865027: je     2865177
    0x286502d: xor    r14d,r14d
    0x2865030: movsx  ebx,WORD PTR [r12]
    0x2865035: mov    rdi,QWORD PTR [rsp+0x20]
    0x286503a: mov    esi,r14d
    0x286503d: call   1e40a10 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x2865042: mov    DWORD PTR [rsp+0xc],eax
    0x2865046: cmp    ebp,ebx
    0x2865048: je     2865054
    0x286504a: cmp    DWORD PTR [rsp+0xc],ebp
    0x286504e: jne    286515c
    0x2865054: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2865059: mov    rdi,rax
    0x286505c: mov    esi,r14d
    0x286505f: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2865064: mov    rdi,rax
    0x2865067: call   1eaa200 <GameCore::Definition::Building::GetMutuallyExclusiveBuildingReference() const@plt>
    0x286506c: mov    r15d,ebp
    0x286506f: mov    rbp,rax
    0x2865072: mov    rdi,rbp
    0x2865075: call   1ee9330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::begin() const@plt>
    0x286507a: mov    rbx,rax
    0x286507d: mov    rdi,rbp
    0x2865080: mov    ebp,r15d
    0x2865083: call   1e7ae10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::end() const@plt>
    0x2865088: cmp    rbx,rax
    0x286508b: je     2865100
    0x286508d: nop    DWORD PTR [rax]
    0x2865090: mov    rdi,QWORD PTR [rbx]
    0x2865093: test   rdi,rdi
    0x2865096: jne    28650a3
    0x2865098: add    rbx,0x8
    0x286509c: cmp    rax,rbx
    0x286509f: jne    2865090
    0x28650a1: jmp    2865100
    0x28650a3: call   1f5ae70 <GameCore::Definition::MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const@plt>
    0x28650a8: mov    rdi,rax
    0x28650ab: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x28650b0: mov    r13d,eax
    0x28650b3: lea    rbp,[rip+0x139ea76]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x28650ba: mov    rdi,rbp
    0x28650bd: call   1f788c0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::begin()@plt>
    0x28650c2: mov    rbx,rax
    0x28650c5: mov    rdi,rbp
    0x28650c8: mov    ebp,r15d
    0x28650cb: call   1fa2bd0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::end()@plt>
    0x28650d0: cmp    rbx,rax
    0x28650d3: je     2865100
    0x28650d5: add    rbx,0x10
    0x28650d9: xor    ecx,ecx
    0x28650db: nop    DWORD PTR [rax+rax*1+0x0]
    0x28650e0: lea    rsi,[rbx+0x10]
    0x28650e4: cmp    DWORD PTR [rbx-0x10],r13d
    0x28650e8: mov    dl,0x1
    0x28650ea: je     28650ee
    0x28650ec: mov    edx,ecx
    0x28650ee: je     28650fa
    0x28650f0: cmp    rax,rbx
    0x28650f3: mov    rbx,rsi
    0x28650f6: mov    ecx,edx
    0x28650f8: jne    28650e0
    0x28650fa: test   dl,0x1
    0x28650fd: jne    286515c
    0x28650ff: nop
    0x2865100: lea    rbx,[rip+0x139ea29]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x2865107: mov    rdi,rbx
    0x286510a: call   1f44810 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::push_back_uninitialized()@plt>
    0x286510f: mov    rdi,rbx
    0x2865112: call   1ecf7f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::back()@plt>
    0x2865117: mov    rbx,rax
    0x286511a: mov    DWORD PTR [rbx],r14d
    0x286511d: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x2865122: je     2865133
    0x2865124: mov    rdi,QWORD PTR [rsp+0x20]
    0x2865129: mov    esi,r14d
    0x286512c: call   1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x2865131: jmp    2865138
    0x2865133: mov    eax,0x64
    0x2865138: mov    DWORD PTR [rbx+0x8],eax
    0x286513b: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2865140: mov    rdi,rax
    0x2865143: mov    esi,ebp
    0x2865145: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x286514a: mov    DWORD PTR [rbx+0x4],eax
    0x286514d: mov    esi,DWORD PTR [rbx]
    0x286514f: mov    rdi,QWORD PTR [rsp+0x10]
    0x2865154: call   1fb8f40 <GameCore::City::Buildings::IsPillaged(GameCore::BuildingTypes) const@plt>
    0x2865159: mov    BYTE PTR [rbx+0xc],al
    0x286515c: add    r12,0x2
    0x2865160: add    r14d,0x1
    0x2865164: mov    rdi,QWORD PTR [rsp+0x18]
    0x2865169: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x286516e: cmp    r12,rax
    0x2865171: jne    2865030
    0x2865177: lea    r15,[rip+0x139e9b2]        # 3c03b30 <GameCore::City::ms_VisualStateArray>
    0x286517e: mov    rdi,r15
    0x2865181: call   1fb42f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::size() const@plt>
    0x2865186: test   eax,eax
    0x2865188: je     286522a
    0x286518e: lea    rbx,[rsp+0x40]
    0x2865193: mov    rdi,rbx
    0x2865196: mov    rsi,QWORD PTR [rsp+0x30]
    0x286519b: call   1eb1070 <GameCore::District::Instance::GetComponentID() const@plt>
    0x28651a0: mov    esi,0xf343dc5a
    0x28651a5: mov    ecx,0x400
    0x28651aa: mov    r8d,0x1000000
    0x28651b0: lea    r14,[rip+0x139e999]        # 3c03b50 <GameCore::City::ms_VisualStateRestore>
    0x28651b7: mov    rdi,r14
    0x28651ba: mov    rdx,rbx
    0x28651bd: call   1e1f6d0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Player::DistrictID>(unsigned int, GameCore::Player::DistrictID const&, Data::VariantValueType, unsigned int)@plt>
    0x28651c2: mov    rdi,QWORD PTR [rsp+0x10]
    0x28651c7: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x28651cc: mov    rdi,rbx
    0x28651cf: mov    rsi,rax
    0x28651d2: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28651d7: mov    esi,0x23739f42
    0x28651dc: mov    ecx,0x400
    0x28651e1: mov    r8d,0x1000000
    0x28651e7: mov    rdi,r14
    0x28651ea: mov    rdx,rbx
    0x28651ed: call   1f8eab0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Player::CityID>(unsigned int, GameCore::Player::CityID const&, Data::VariantValueType, unsigned int)@plt>
    0x28651f2: mov    rdi,r15
    0x28651f5: call   1e75010 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::data()@plt>
    0x28651fa: mov    rbx,rax
    0x28651fd: mov    rdi,r15
    0x2865200: call   1fb42f0 <eastl::vector<GameCore::Events::BuildingEvent::BuildingVisState1, eastl::allocator>::size() const@plt>
    0x2865205: mov    esi,0xc1641d80
    0x286520a: xor    r8d,r8d
    0x286520d: xor    r9d,r9d
    0x2865210: mov    rdi,r14
    0x2865213: mov    rdx,rbx
    0x2865216: mov    ecx,eax
    0x2865218: call   1e172c0 <Data::TypedVariant* Data::TypedVariantMap::SetVariant<GameCore::Events::BuildingEvent::BuildingVisState1>(unsigned int, GameCore::Events::BuildingEvent::BuildingVisState1 const*, unsigned int, Data::VariantValueType, unsigned int)@plt>
    0x286521d: mov    edi,0xd4d926b0
    0x2865222: mov    rsi,r14
    0x2865225: call   1ec7440 <GameCore::Reporting::Event::Send(unsigned int, Data::TypedVariantMap const&)@plt>
    0x286522a: mov    rbx,QWORD PTR [rsp+0x38]
    0x286522f: add    rbx,0x4
    0x2865233: mov    r14,QWORD PTR [rsp+0x28]
    0x2865238: mov    rdi,r14
    0x286523b: call   1efbd10 <GameCore::City::Districts::End() const@plt>
    0x2865240: cmp    rbx,rax
    0x2865243: jne    2864fd0
    0x2865249: add    rsp,0x48
    0x286524d: pop    rbx
    0x286524e: pop    r12
    0x2865250: pop    r13
    0x2865252: pop    r14
    0x2865254: pop    r15
    0x2865256: pop    rbp
    0x2865257: ret
    */
    throw "TODO: reconstruct 0x2864f30";
}
// XP2 pending 0x2865260
void c6::CityBuildings::RestoreVisibility() {
    /* XP2 assembly
    0x2865260: push   rbp
    0x2865261: push   r15
    0x2865263: push   r14
    0x2865265: push   r13
    0x2865267: push   r12
    0x2865269: push   rbx
    0x286526a: sub    rsp,0x18
    0x286526e: mov    r15,rdi
    0x2865271: call   1f2f930 <GameCore::City::Buildings::GetCity() const@plt>
    0x2865276: mov    rdi,rax
    0x2865279: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x286527e: mov    r14,rax
    0x2865281: add    r15,0x8
    0x2865285: mov    rdi,r15
    0x2865288: call   1eef630 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x286528d: mov    rbx,rax
    0x2865290: mov    rdi,r15
    0x2865293: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2865298: cmp    rbx,rax
    0x286529b: je     286533d
    0x28652a1: xor    ebp,ebp
    0x28652a3: lea    r12,[rsp+0x10]
    0x28652a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x28652b0: mov    rdi,r14
    0x28652b3: mov    esi,ebp
    0x28652b5: call   1e40a10 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x28652ba: mov    r13d,eax
    0x28652bd: cmp    r13d,0xffffffff
    0x28652c1: jne    28652cd
    0x28652c3: movsx  r13d,WORD PTR [rbx]
    0x28652c7: cmp    r13d,0xffffffff
    0x28652cb: je     2865325
    0x28652cd: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28652d2: mov    rdi,r12
    0x28652d5: mov    rsi,rax
    0x28652d8: mov    edx,r13d
    0x28652db: call   1e36b60 <GameCore::Map::IInstance::GetPlotXY(int) const@plt>
    0x28652e0: mov    rdi,r12
    0x28652e3: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x28652e8: test   al,al
    0x28652ea: je     2865325
    0x28652ec: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x28652f1: mov    rdi,rax
    0x28652f4: mov    rsi,r12
    0x28652f7: call   1e1bc70 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(GameCore::PlotCoord const&) const@plt>
    0x28652fc: mov    r13d,eax
    0x28652ff: test   r13d,r13d
    0x2865302: je     2865325
    0x2865304: mov    esi,0x37a1bee
    0x2865309: lea    rdi,[rsp+0x8]
    0x286530e: mov    edx,ebp
    0x2865310: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2865315: mov    rdi,QWORD PTR [rsp+0x8]
    0x286531a: mov    rsi,r12
    0x286531d: mov    edx,r13d
    0x2865320: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2865325: add    rbx,0x2
    0x2865329: add    ebp,0x1
    0x286532c: mov    rdi,r15
    0x286532f: call   1f1fb40 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2865334: cmp    rbx,rax
    0x2865337: jne    28652b0
    0x286533d: add    rsp,0x18
    0x2865341: pop    rbx
    0x2865342: pop    r12
    0x2865344: pop    r13
    0x2865346: pop    r14
    0x2865348: pop    r15
    0x286534a: pop    rbp
    0x286534b: ret
    */
    throw "TODO: reconstruct 0x2865260";
}
// XP2 pending 0x2865ee0
bool c6::CityBuildings::CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const {
    /* XP2 assembly
    0x2865ee0: push   rbp
    0x2865ee1: push   r15
    0x2865ee3: push   r14
    0x2865ee5: push   r13
    0x2865ee7: push   r12
    0x2865ee9: push   rbx
    0x2865eea: sub    rsp,0x18
    0x2865eee: mov    DWORD PTR [rsp+0x4],edx
    0x2865ef2: mov    ebp,esi
    0x2865ef4: mov    rbx,rdi
    0x2865ef7: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x2865efc: mov    QWORD PTR [rsp+0x10],rax
    0x2865f01: add    rbx,0xc8
    0x2865f08: mov    rdi,rbx
    0x2865f0b: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2865f10: mov    r13,rax
    0x2865f13: mov    rdi,rbx
    0x2865f16: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2865f1b: mov    QWORD PTR [rsp+0x8],rax
    0x2865f20: cmp    r13,rax
    0x2865f23: je     2865fbe
    0x2865f29: nop    DWORD PTR [rax+0x0]
    0x2865f30: lea    r14,[r13+0x8]
    0x2865f34: mov    rdi,r14
    0x2865f37: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2865f3c: mov    rbx,rax
    0x2865f3f: mov    rdi,r14
    0x2865f42: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2865f47: mov    r12,rax
    0x2865f4a: cmp    rbx,r12
    0x2865f4d: je     2865faf
    0x2865f4f: nop
    0x2865f50: cmp    DWORD PTR [rbx+0x4],ebp
    0x2865f53: jne    2865fa6
    0x2865f55: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x2865f5a: mov    r14,rax
    0x2865f5d: mov    rdi,r14
    0x2865f60: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x2865f65: mov    rdi,rax
    0x2865f68: mov    esi,DWORD PTR [rsp+0x4]
    0x2865f6c: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x2865f71: mov    esi,DWORD PTR [rax]
    0x2865f73: cmp    esi,0xffffffff
    0x2865f76: je     2865fa6
    0x2865f78: mov    r15d,DWORD PTR [rbx]
    0x2865f7b: mov    rdi,QWORD PTR [rsp+0x10]
    0x2865f80: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2865f85: mov    rdi,rax
    0x2865f88: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x2865f8d: mov    rdi,rax
    0x2865f90: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x2865f95: mov    rdi,r14
    0x2865f98: mov    esi,r15d
    0x2865f9b: mov    edx,eax
    0x2865f9d: call   1e904b0 <GameCore::Game::Culture::IsValidObjectForSlot(GameCore::GreatWorkSlotTypes, GameCore::GreatWorkObjectTypes) const@plt>
    0x2865fa2: test   al,al
    0x2865fa4: jne    2865fc2
    0x2865fa6: add    rbx,0x8
    0x2865faa: cmp    r12,rbx
    0x2865fad: jne    2865f50
    0x2865faf: add    r13,0x20
    0x2865fb3: cmp    r13,QWORD PTR [rsp+0x8]
    0x2865fb8: jne    2865f30
    0x2865fbe: xor    eax,eax
    0x2865fc0: jmp    2865fc4
    0x2865fc2: mov    al,0x1
    0x2865fc4: add    rsp,0x18
    0x2865fc8: pop    rbx
    0x2865fc9: pop    r12
    0x2865fcb: pop    r13
    0x2865fcd: pop    r14
    0x2865fcf: pop    r15
    0x2865fd1: pop    rbp
    0x2865fd2: ret
    */
    throw "TODO: reconstruct 0x2865ee0";
}
// XP2 pending 0x28682c0
AutoVariableString c6::CityBuildings::toString() const {
    /* XP2 assembly
    0x28682c0: push   r14
    0x28682c2: push   rbx
    0x28682c3: push   rax
    0x28682c4: mov    r14,rsi
    0x28682c7: mov    rbx,rdi
    0x28682ca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28682cf: lea    rsi,[rip+0x6b9001]        # 2f212d7 <Serialization::CurrentVersion+0xe7>
    0x28682d6: mov    rdi,rbx
    0x28682d9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x28682de: lea    rsi,[r14+0x8]
    0x28682e2: mov    rdi,rbx
    0x28682e5: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28682ea: lea    rsi,[rip+0x6b8ff7]        # 2f212e8 <Serialization::CurrentVersion+0xf8>
    0x28682f1: mov    rdi,rbx
    0x28682f4: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x28682f9: lea    rsi,[r14+0x20]
    0x28682fd: mov    rdi,rbx
    0x2868300: call   1e039b0 <AutoVariableString& operator<< <bool, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2868305: lea    rsi,[rip+0x6b8fec]        # 2f212f8 <Serialization::CurrentVersion+0x108>
    0x286830c: mov    rdi,rbx
    0x286830f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2868314: lea    rsi,[r14+0x38]
    0x2868318: mov    rdi,rbx
    0x286831b: call   1e38c30 <AutoVariableString& operator<< <short, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2868320: lea    rsi,[rip+0x6b8fe3]        # 2f2130a <Serialization::CurrentVersion+0x11a>
    0x2868327: mov    rdi,rbx
    0x286832a: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286832f: lea    rsi,[r14+0x68]
    0x2868333: mov    rdi,rbx
    0x2868336: call   1ec85e0 <AutoVariableString& operator<< <GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286833b: lea    rsi,[rip+0x6b8fdd]        # 2f2131f <Serialization::CurrentVersion+0x12f>
    0x2868342: mov    rdi,rbx
    0x2868345: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x286834a: mov    rsi,r14
    0x286834d: sub    rsi,0xffffffffffffff80
    0x2868351: mov    rdi,rbx
    0x2868354: call   1ec85e0 <AutoVariableString& operator<< <GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2868359: lea    rsi,[rip+0x6b8fd2]        # 2f21332 <Serialization::CurrentVersion+0x142>
    0x2868360: mov    rdi,rbx
    0x2868363: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2868368: add    r14,0x98
    0x286836f: mov    rdi,rbx
    0x2868372: mov    rsi,r14
    0x2868375: call   1ec85e0 <AutoVariableString& operator<< <GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::City::BuildingYieldModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x286837a: mov    rax,rbx
    0x286837d: add    rsp,0x8
    0x2868381: pop    rbx
    0x2868382: pop    r14
    0x2868384: ret
    0x2868385: mov    r14,rax
    0x2868388: mov    rdi,rbx
    0x286838b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2868390: mov    rdi,r14
    0x2868393: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28682c0";
}
// XP2 pending 0x28683a0
bool c6::CityBuildings::HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const {
    /* XP2 assembly
    0x28683a0: push   rbp
    0x28683a1: push   r15
    0x28683a3: push   r14
    0x28683a5: push   r13
    0x28683a7: push   r12
    0x28683a9: push   rbx
    0x28683aa: sub    rsp,0x28
    0x28683ae: mov    r14,rdx
    0x28683b1: mov    ebx,esi
    0x28683b3: mov    r15,rdi
    0x28683b6: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x28683bb: mov    QWORD PTR [rsp+0x20],rax
    0x28683c0: call   1f2fa30 <GameCore::Definitions::GetGreatPersonIndividualDefinitions()@plt>
    0x28683c5: mov    QWORD PTR [rsp+0x18],rax
    0x28683ca: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x28683cf: mov    rbp,rax
    0x28683d2: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28683d7: mov    rdi,rax
    0x28683da: mov    rsi,r14
    0x28683dd: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x28683e2: mov    DWORD PTR [rsp+0x4],eax
    0x28683e6: mov    QWORD PTR [rsp+0x10],r15
    0x28683eb: lea    r15,[r15+0xc8]
    0x28683f2: mov    rdi,r15
    0x28683f5: call   1f5e8f0 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28683fa: mov    r14,rax
    0x28683fd: mov    rdi,r15
    0x2868400: call   1f81130 <Types::Vector<GameCore::City::GreatWorkBuilding, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2868405: mov    QWORD PTR [rsp+0x8],rax
    0x286840a: cmp    r14,rax
    0x286840d: je     28684e8
    0x2868413: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2868420: mov    esi,DWORD PTR [r14]
    0x2868423: mov    rdi,QWORD PTR [rsp+0x10]
    0x2868428: call   1fb93c8 <GameCore::City::Buildings::GetBuildingLocation(GameCore::BuildingTypes) const@plt>
    0x286842d: cmp    eax,DWORD PTR [rsp+0x4]
    0x2868431: jne    28684d9
    0x2868437: mov    r12d,ebx
    0x286843a: lea    rbx,[r14+0x8]
    0x286843e: mov    rdi,rbx
    0x2868441: call   1e65700 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2868446: mov    r15,rax
    0x2868449: mov    rdi,rbx
    0x286844c: mov    ebx,r12d
    0x286844f: call   1e87de0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2868454: mov    r13,rax
    0x2868457: cmp    r15,r13
    0x286845a: je     28684d9
    0x2868460: cmp    DWORD PTR [r15+0x4],0xffffffff
    0x2868465: je     28684d0
    0x2868467: mov    rdi,rbp
    0x286846a: call   1f70f10 <GameCore::Game::Culture::GetGreatWorks() const@plt>
    0x286846f: mov    esi,DWORD PTR [r15+0x4]
    0x2868473: mov    rdi,rax
    0x2868476: call   1f3e2e0 <eastl::vector<GameCore::Game::GreatWork, eastl::allocator>::operator[](unsigned int) const@plt>
    0x286847b: mov    esi,DWORD PTR [rax]
    0x286847d: mov    rdi,QWORD PTR [rsp+0x20]
    0x2868482: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2868487: mov    r12,rax
    0x286848a: test   r12,r12
    0x286848d: je     28684d0
    0x286848f: mov    rdi,r12
    0x2868492: call   1e02270 <GameCore::Definition::GreatWork::GetGreatPersonIndividualType() const@plt>
    0x2868497: test   rax,rax
    0x286849a: je     28684d0
    0x286849c: mov    rdi,r12
    0x286849f: call   1e02270 <GameCore::Definition::GreatWork::GetGreatPersonIndividualType() const@plt>
    0x28684a4: mov    rdi,rax
    0x28684a7: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x28684ac: mov    rdi,QWORD PTR [rsp+0x18]
    0x28684b1: mov    esi,eax
    0x28684b3: call   1f75080 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonIndividual>::Find(unsigned int) const@plt>
    0x28684b8: test   rax,rax
    0x28684bb: je     28684d0
    0x28684bd: mov    rdi,rax
    0x28684c0: call   1e26a80 <GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const@plt>
    0x28684c5: cmp    eax,ebx
    0x28684c7: je     28684ec
    0x28684c9: nop    DWORD PTR [rax+0x0]
    0x28684d0: add    r15,0x8
    0x28684d4: cmp    r13,r15
    0x28684d7: jne    2868460
    0x28684d9: add    r14,0x20
    0x28684dd: cmp    r14,QWORD PTR [rsp+0x8]
    0x28684e2: jne    2868420
    0x28684e8: xor    eax,eax
    0x28684ea: jmp    28684ee
    0x28684ec: mov    al,0x1
    0x28684ee: add    rsp,0x28
    0x28684f2: pop    rbx
    0x28684f3: pop    r12
    0x28684f5: pop    r13
    0x28684f7: pop    r14
    0x28684f9: pop    r15
    0x28684fb: pop    rbp
    0x28684fc: ret
    */
    throw "TODO: reconstruct 0x28683a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Districts
// XP2 pending 0x2884c70
c6::DistrictProduction::DistrictProduction() {
    /* XP2 assembly
    0x2884c70: push   r14
    0x2884c72: push   rbx
    0x2884c73: push   rax
    0x2884c74: mov    rbx,rdi
    0x2884c77: xor    esi,esi
    0x2884c79: call   1ed0e80 <GameCore::ParentPtr<GameCore::City::Instance>::ParentPtr(GameCore::City::Instance*)@plt>
    0x2884c7e: lea    rdi,[rbx+0x8]
    0x2884c82: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2884c87: add    rsp,0x8
    0x2884c8b: pop    rbx
    0x2884c8c: pop    r14
    0x2884c8e: ret
    0x2884c8f: mov    r14,rax
    0x2884c92: mov    rdi,rbx
    0x2884c95: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884c9a: mov    rdi,r14
    0x2884c9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2884c70";
}
// XP2 pending 0x2884cb0
c6::DistrictProduction::~DistrictProduction() {
    /* XP2 assembly
    0x2884cb0: push   r14
    0x2884cb2: push   rbx
    0x2884cb3: push   rax
    0x2884cb4: mov    rbx,rdi
    0x2884cb7: call   1fa37e0 <GameCore::City::Districts::DestroyAll()@plt>
    0x2884cbc: lea    rdi,[rbx+0x8]
    0x2884cc0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2884cc5: mov    rdi,rbx
    0x2884cc8: add    rsp,0x8
    0x2884ccc: pop    rbx
    0x2884ccd: pop    r14
    0x2884ccf: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884cd4: mov    r14,rax
    0x2884cd7: lea    rdi,[rbx+0x8]
    0x2884cdb: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2884ce0: mov    rdi,rbx
    0x2884ce3: call   1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    0x2884ce8: mov    rdi,r14
    0x2884ceb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2884cb0";
}
// XP2 pending 0x28b0180
GameCore::City::Districts & c6::DistrictProduction::operator=(GameCore::City::Districts && other) {
    /* XP2 assembly
    0x28b0180: push   r14
    0x28b0182: push   rbx
    0x28b0183: push   rax
    0x28b0184: mov    r14,rsi
    0x28b0187: mov    rbx,rdi
    0x28b018a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28b018f: lea    rdi,[rbx+0x8]
    0x28b0193: lea    rsi,[r14+0x8]
    0x28b0197: call   1e97d60 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x28b019c: mov    eax,DWORD PTR [r14+0x20]
    0x28b01a0: mov    DWORD PTR [rbx+0x20],eax
    0x28b01a3: mov    rax,rbx
    0x28b01a6: add    rsp,0x8
    0x28b01aa: pop    rbx
    0x28b01ab: pop    r14
    0x28b01ad: ret
    */
    throw "TODO: reconstruct 0x28b0180";
}
// XP2 pending 0x2429840
uint c6::DistrictProduction::size() const {
    /* XP2 assembly
    0x2429840: add    rdi,0x8
    0x2429844: jmp    1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2429840";
}
// XP2 pending 0x28869f0
c6::DistrictProduction::MatchNextFunction c6::DistrictProduction::GetMatchContaminated() const {
    /* XP2 assembly
    0x28869f0: push   rbx
    0x28869f1: mov    rbx,rdi
    0x28869f4: call   2886a00 <std::__1::function<bool (GameCore::District::Instance const*)>::function<GameCore::City::Districts::GetMatchContaminated() const::$_1, void>(GameCore::City::Districts::GetMatchContaminated() const::$_1)>
    0x28869f9: mov    rax,rbx
    0x28869fc: pop    rbx
    0x28869fd: ret
    */
    throw "TODO: reconstruct 0x28869f0";
}
// XP2 pending 0x2886a20
c6::DistrictProduction::MatchNextFunction c6::DistrictProduction::GetMatchOccupiedByEnemy() const {
    /* XP2 assembly
    0x2886a20: push   rbx
    0x2886a21: mov    rbx,rdi
    0x2886a24: call   2886a30 <std::__1::function<bool (GameCore::District::Instance const*)>::function<GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2, void>(GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2)>
    0x2886a29: mov    rax,rbx
    0x2886a2c: pop    rbx
    0x2886a2d: ret
    */
    throw "TODO: reconstruct 0x2886a20";
}
// XP2 pending 0x2886660
const GameCore::District::Instance * c6::DistrictProduction::GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const {
    /* XP2 assembly
    0x2886660: push   rbp
    0x2886661: push   r15
    0x2886663: push   r14
    0x2886665: push   r13
    0x2886667: push   r12
    0x2886669: push   rbx
    0x288666a: push   rax
    0x288666b: mov    DWORD PTR [rsp+0x4],edx
    0x288666f: mov    r15d,esi
    0x2886672: mov    r13,rdi
    0x2886675: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x288667a: mov    rbx,rax
    0x288667d: mov    rdi,r13
    0x2886680: call   1f70e10 <GameCore::City::Districts::GetCity() const@plt>
    0x2886685: mov    rdi,rax
    0x2886688: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x288668d: mov    rdi,rbx
    0x2886690: mov    esi,eax
    0x2886692: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2886697: mov    rdi,rax
    0x288669a: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x288669f: mov    r12,rax
    0x28866a2: add    r13,0x8
    0x28866a6: mov    rdi,r13
    0x28866a9: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28866ae: mov    rbp,rax
    0x28866b1: mov    rdi,r13
    0x28866b4: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28866b9: cmp    rbp,rax
    0x28866bc: je     2886717
    0x28866be: xor    r14d,r14d
    0x28866c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28866d0: mov    esi,DWORD PTR [rbp+0x0]
    0x28866d3: mov    rdi,r12
    0x28866d6: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x28866db: mov    rbx,rax
    0x28866de: test   rbx,rbx
    0x28866e1: je     2886706
    0x28866e3: mov    rdi,rbx
    0x28866e6: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x28866eb: cmp    eax,r15d
    0x28866ee: jne    2886706
    0x28866f0: xor    eax,eax
    0x28866f2: mov    edx,DWORD PTR [rsp+0x4]
    0x28866f6: cmp    r14d,edx
    0x28866f9: setne  cl
    0x28866fc: cmp    r14d,edx
    0x28866ff: je     2886719
    0x2886701: mov    al,cl
    0x2886703: add    r14d,eax
    0x2886706: add    rbp,0x4
    0x288670a: mov    rdi,r13
    0x288670d: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2886712: cmp    rbp,rax
    0x2886715: jne    28866d0
    0x2886717: xor    ebx,ebx
    0x2886719: mov    rax,rbx
    0x288671c: add    rsp,0x8
    0x2886720: pop    rbx
    0x2886721: pop    r12
    0x2886723: pop    r13
    0x2886725: pop    r14
    0x2886727: pop    r15
    0x2886729: pop    rbp
    0x288672a: ret
    */
    throw "TODO: reconstruct 0x2886660";
}
// XP2 pending 0x28864a0
const GameCore::District::Instance * c6::DistrictProduction::GetNext(c6::DistrictProduction::MatchNextFunction kFunc, uint uiWantIndex) const {
    /* XP2 assembly
    0x28864a0: push   rbp
    0x28864a1: push   r15
    0x28864a3: push   r14
    0x28864a5: push   r13
    0x28864a7: push   r12
    0x28864a9: push   rbx
    0x28864aa: push   rax
    0x28864ab: mov    DWORD PTR [rsp+0x4],edx
    0x28864af: mov    r15,rsi
    0x28864b2: mov    r13,rdi
    0x28864b5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28864ba: mov    rbx,rax
    0x28864bd: mov    rdi,r13
    0x28864c0: call   1f70e10 <GameCore::City::Districts::GetCity() const@plt>
    0x28864c5: mov    rdi,rax
    0x28864c8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x28864cd: mov    rdi,rbx
    0x28864d0: mov    esi,eax
    0x28864d2: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28864d7: mov    rdi,rax
    0x28864da: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x28864df: mov    r12,rax
    0x28864e2: add    r13,0x8
    0x28864e6: mov    rdi,r13
    0x28864e9: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28864ee: mov    rbx,rax
    0x28864f1: mov    rdi,r13
    0x28864f4: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x28864f9: cmp    rbx,rax
    0x28864fc: je     2886558
    0x28864fe: xor    r14d,r14d
    0x2886501: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2886510: mov    esi,DWORD PTR [rbx]
    0x2886512: mov    rdi,r12
    0x2886515: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x288651a: mov    rbp,rax
    0x288651d: test   rbp,rbp
    0x2886520: je     2886547
    0x2886522: mov    rdi,r15
    0x2886525: mov    rsi,rbp
    0x2886528: call   1eec090 <std::__1::function<bool (GameCore::District::Instance const*)>::operator()(GameCore::District::Instance const*) const@plt>
    0x288652d: test   al,al
    0x288652f: je     2886547
    0x2886531: xor    eax,eax
    0x2886533: mov    edx,DWORD PTR [rsp+0x4]
    0x2886537: cmp    r14d,edx
    0x288653a: setne  cl
    0x288653d: cmp    r14d,edx
    0x2886540: je     288655a
    0x2886542: mov    al,cl
    0x2886544: add    r14d,eax
    0x2886547: add    rbx,0x4
    0x288654b: mov    rdi,r13
    0x288654e: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2886553: cmp    rbx,rax
    0x2886556: jne    2886510
    0x2886558: xor    ebp,ebp
    0x288655a: mov    rax,rbp
    0x288655d: add    rsp,0x8
    0x2886561: pop    rbx
    0x2886562: pop    r12
    0x2886564: pop    r13
    0x2886566: pop    r14
    0x2886568: pop    r15
    0x288656a: pop    rbp
    0x288656b: ret
    */
    throw "TODO: reconstruct 0x28864a0";
}
// XP2 pending 0x28868f0
GameCore::District::Instance * c6::DistrictProduction::EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) {
    /* XP2 assembly
    0x28868f0: push   rbp
    0x28868f1: push   r15
    0x28868f3: push   r14
    0x28868f5: push   r13
    0x28868f7: push   r12
    0x28868f9: push   rbx
    0x28868fa: push   rax
    0x28868fb: mov    DWORD PTR [rsp+0x4],edx
    0x28868ff: mov    r15d,esi
    0x2886902: mov    r13,rdi
    0x2886905: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x288690a: mov    rbx,rax
    0x288690d: mov    rdi,r13
    0x2886910: call   1f70e10 <GameCore::City::Districts::GetCity() const@plt>
    0x2886915: mov    rdi,rax
    0x2886918: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x288691d: mov    rdi,rbx
    0x2886920: mov    esi,eax
    0x2886922: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2886927: mov    rdi,rax
    0x288692a: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x288692f: mov    r12,rax
    0x2886932: add    r13,0x8
    0x2886936: mov    rdi,r13
    0x2886939: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x288693e: mov    rbp,rax
    0x2886941: mov    rdi,r13
    0x2886944: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2886949: cmp    rbp,rax
    0x288694c: je     28869a7
    0x288694e: xor    r14d,r14d
    0x2886951: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2886960: mov    esi,DWORD PTR [rbp+0x0]
    0x2886963: mov    rdi,r12
    0x2886966: call   1f92290 <GameCore::Player::Districts::Find(unsigned int) const@plt>
    0x288696b: mov    rbx,rax
    0x288696e: test   rbx,rbx
    0x2886971: je     2886996
    0x2886973: mov    rdi,rbx
    0x2886976: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x288697b: cmp    eax,r15d
    0x288697e: jne    2886996
    0x2886980: xor    eax,eax
    0x2886982: mov    edx,DWORD PTR [rsp+0x4]
    0x2886986: cmp    r14d,edx
    0x2886989: setne  cl
    0x288698c: cmp    r14d,edx
    0x288698f: je     28869a9
    0x2886991: mov    al,cl
    0x2886993: add    r14d,eax
    0x2886996: add    rbp,0x4
    0x288699a: mov    rdi,r13
    0x288699d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x28869a2: cmp    rbp,rax
    0x28869a5: jne    2886960
    0x28869a7: xor    ebx,ebx
    0x28869a9: mov    rax,rbx
    0x28869ac: add    rsp,0x8
    0x28869b0: pop    rbx
    0x28869b1: pop    r12
    0x28869b3: pop    r13
    0x28869b5: pop    r14
    0x28869b7: pop    r15
    0x28869b9: pop    rbp
    0x28869ba: ret
    */
    throw "TODO: reconstruct 0x28868f0";
}
// XP2 pending 0x2885490
AutoVariableString c6::DistrictProduction::toString() const {
    /* XP2 assembly
    0x2885490: push   r14
    0x2885492: push   rbx
    0x2885493: push   rax
    0x2885494: mov    rbx,rsi
    0x2885497: mov    r14,rdi
    0x288549a: lea    rsi,[rip+0x69d06b]        # 2f2250c <typeinfo name for GameCore::City::Districts::GetMatchOccupiedByEnemy() const::$_2+0x3c>
    0x28854a1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x28854a6: add    rbx,0x8
    0x28854aa: mov    rdi,r14
    0x28854ad: mov    rsi,rbx
    0x28854b0: call   1dfff20 <AutoVariableString& operator<< <unsigned int, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x28854b5: mov    rax,r14
    0x28854b8: add    rsp,0x8
    0x28854bc: pop    rbx
    0x28854bd: pop    r14
    0x28854bf: ret
    0x28854c0: mov    rbx,rax
    0x28854c3: mov    rdi,r14
    0x28854c6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28854cb: mov    rdi,rbx
    0x28854ce: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2885490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::BaseHandler
// XP2 pending 0x2822940
c6::CityOperationHandler::CityOperationHandler() {
    /* XP2 assembly
    0x2822940: mov    rax,QWORD PTR [rip+0x12f0241]        # 3b12b88 <vtable for GameCore::City::Operations::BaseHandler+0x58620>
    0x2822947: add    rax,0x10
    0x282294b: mov    QWORD PTR [rdi],rax
    0x282294e: ret
    */
    throw "TODO: reconstruct 0x2822940";
}
// XP2 pending 0x2821690
c6::CityOperationHandler::~CityOperationHandler() {
    /* XP2 assembly
    0x2821690: ret
    */
    throw "TODO: reconstruct 0x2821690";
}
// XP2 pending 0x28216a0
c6::CityOperationHandler::~CityOperationHandler() {
    /* XP2 assembly
    0x28216a0: ud2
    */
    throw "TODO: reconstruct 0x28216a0";
}
// XP2 pending 0x28215f0
void c6::CityOperationHandler::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest) {
    /* XP2 assembly
    0x28215f0: push   rbp
    0x28215f1: push   r14
    0x28215f3: push   rbx
    0x28215f4: sub    rsp,0x10
    0x28215f8: mov    rbx,rsi
    0x28215fb: mov    r14,rdi
    0x28215fe: mov    rdi,rbx
    0x2821601: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2821606: mov    ebp,eax
    0x2821608: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x282160d: cmp    ebp,eax
    0x282160f: jne    2821647
    0x2821611: mov    rdi,rsp
    0x2821614: mov    esi,0xee1daddc
    0x2821619: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x282161e: lea    rbp,[rsp+0x8]
    0x2821623: mov    rdi,rbp
    0x2821626: mov    rsi,rbx
    0x2821629: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x282162e: mov    rax,QWORD PTR [r14]
    0x2821631: mov    rdi,r14
    0x2821634: call   QWORD PTR [rax+0x18]
    0x2821637: mov    rdi,QWORD PTR [rsp]
    0x282163b: xor    ecx,ecx
    0x282163d: mov    rsi,rbp
    0x2821640: mov    edx,eax
    0x2821642: call   1eea180 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int, int)@plt>
    0x2821647: add    rsp,0x10
    0x282164b: pop    rbx
    0x282164c: pop    r14
    0x282164e: pop    rbp
    0x282164f: ret
    */
    throw "TODO: reconstruct 0x28215f0";
}
// XP2 pending 0x28216d0
GameCore::SharedParameters::Instance * c6::CityOperationHandler::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x28216d0: mov    rax,rsi
    0x28216d3: ret
    */
    throw "TODO: reconstruct 0x28216d0";
}
// XP2 pending 0x28216e0
const GameCore::SharedParameters::Instance * c6::CityOperationHandler::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    /* XP2 assembly
    0x28216e0: mov    rax,rsi
    0x28216e3: ret
    */
    throw "TODO: reconstruct 0x28216e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Build
// XP2 pending 0x2822a90
c6::CityBuildOperation::~CityBuildOperation() {
    /* XP2 assembly
    0x2822a90: push   rbx
    0x2822a91: mov    rbx,rdi
    0x2822a94: call   1e00830 <GameCore::City::Operations::BaseHandler::~BaseHandler()@plt>
    0x2822a99: mov    rdi,rbx
    0x2822a9c: pop    rbx
    0x2822a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2822a90";
}
// XP2 pending 0x28219d0
GameCore::City::Operations::Build * c6::CityBuildOperation::Create() {
    /* XP2 assembly
    0x28219d0: push   rbx
    0x28219d1: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x28219d6: lea    rdx,[rip+0x6f7549]        # 2f18f26 <typeinfo name for GameCore::City::Operations::Build+0xa6>
    0x28219dd: mov    edi,0x10
    0x28219e2: mov    ecx,0x67
    0x28219e7: mov    r8d,0x33
    0x28219ed: xor    r9d,r9d
    0x28219f0: mov    esi,eax
    0x28219f2: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x28219f7: mov    rbx,rax
    0x28219fa: mov    rdi,rbx
    0x28219fd: call   1f7c3b0 <GameCore::City::Operations::Build::Build()@plt>
    0x2821a02: mov    rax,rbx
    0x2821a05: pop    rbx
    0x2821a06: ret
    */
    throw "TODO: reconstruct 0x28219d0";
}
// XP2 pending 0x2821a10
c6::CityBuildOperation::CityBuildOperation() {
    /* XP2 assembly
    0x2821a10: push   rbx
    0x2821a11: mov    rbx,rdi
    0x2821a14: call   1edf050 <GameCore::City::Operations::BaseHandler::BaseHandler()@plt>
    0x2821a19: mov    rax,QWORD PTR [rip+0x12ee088]        # 3b0faa8 <vtable for GameCore::City::Operations::Build+0x554b8>
    0x2821a20: add    rax,0x10
    0x2821a24: mov    QWORD PTR [rbx],rax
    0x2821a27: mov    DWORD PTR [rbx+0xc],0x2c0f4a46
    0x2821a2e: pop    rbx
    0x2821a2f: ret
    */
    throw "TODO: reconstruct 0x2821a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Build::ClassParameters
// XP2 pending 0x2822a70
c6::BuildParameters::~BuildParameters() {
    /* XP2 assembly
    0x2822a70: push   rbx
    0x2822a71: mov    rbx,rdi
    0x2822a74: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2822a79: mov    rdi,rbx
    0x2822a7c: pop    rbx
    0x2822a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2822a70";
}
// XP2 pending 0x270c060
c6::BuildParameters::BuildParameters(GameCore::City::Operations::Build::ClassParameters &&) {
    /* XP2 assembly
    0x270c060: push   r14
    0x270c062: push   rbx
    0x270c063: push   rax
    0x270c064: mov    rbx,rsi
    0x270c067: mov    r14,rdi
    0x270c06a: call   1f08950 <GameCore::SharedParameters::Instance::Instance(GameCore::SharedParameters::Instance const&)@plt>
    0x270c06f: mov    rax,QWORD PTR [rip+0x13f9e6a]        # 3b05ee0 <vtable for GameCore::City::Operations::Build::ClassParameters+0x4b878>
    0x270c076: add    rax,0x10
    0x270c07a: mov    QWORD PTR [r14],rax
    0x270c07d: mov    rax,QWORD PTR [rbx+0x1c]
    0x270c081: mov    QWORD PTR [r14+0x1c],rax
    0x270c085: movups xmm0,XMMWORD PTR [rbx+0xc]
    0x270c089: movups XMMWORD PTR [r14+0xc],xmm0
    0x270c08e: lea    rdi,[r14+0x24]
    0x270c092: add    rbx,0x24
    0x270c096: mov    rsi,rbx
    0x270c099: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x270c09e: add    rsp,0x8
    0x270c0a2: pop    rbx
    0x270c0a3: pop    r14
    0x270c0a5: ret
    0x270c0a6: mov    rbx,rax
    0x270c0a9: mov    rdi,r14
    0x270c0ac: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x270c0b1: mov    rdi,rbx
    0x270c0b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x270c060";
}
// XP2 pending 0x270c0e0
c6::BuildParameters::BuildParameters(const GameCore::City::Operations::Build::ClassParameters &) {
    /* XP2 assembly
    0x270c0e0: push   r14
    0x270c0e2: push   rbx
    0x270c0e3: push   rax
    0x270c0e4: mov    rbx,rsi
    0x270c0e7: mov    r14,rdi
    0x270c0ea: call   1f08950 <GameCore::SharedParameters::Instance::Instance(GameCore::SharedParameters::Instance const&)@plt>
    0x270c0ef: mov    rax,QWORD PTR [rip+0x13f9dea]        # 3b05ee0 <vtable for GameCore::City::Operations::Build::ClassParameters+0x4b878>
    0x270c0f6: add    rax,0x10
    0x270c0fa: mov    QWORD PTR [r14],rax
    0x270c0fd: mov    rax,QWORD PTR [rbx+0x1c]
    0x270c101: mov    QWORD PTR [r14+0x1c],rax
    0x270c105: movups xmm0,XMMWORD PTR [rbx+0xc]
    0x270c109: movups XMMWORD PTR [r14+0xc],xmm0
    0x270c10e: lea    rdi,[r14+0x24]
    0x270c112: add    rbx,0x24
    0x270c116: mov    rsi,rbx
    0x270c119: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x270c11e: add    rsp,0x8
    0x270c122: pop    rbx
    0x270c123: pop    r14
    0x270c125: ret
    0x270c126: mov    rbx,rax
    0x270c129: mov    rdi,r14
    0x270c12c: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x270c131: mov    rdi,rbx
    0x270c134: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x270c0e0";
}
// XP2 pending 0x2861a80
GameCore::City::Operations::Build::ClassParameters & c6::BuildParameters::operator=(GameCore::City::Operations::Build::ClassParameters &&) {
    /* XP2 assembly
    0x2861a80: push   r14
    0x2861a82: push   rbx
    0x2861a83: push   rax
    0x2861a84: mov    r14,rsi
    0x2861a87: mov    rbx,rdi
    0x2861a8a: call   1ea80c0 <GameCore::SharedParameters::Instance::operator=(GameCore::SharedParameters::Instance const&)@plt>
    0x2861a8f: mov    rax,QWORD PTR [r14+0x1c]
    0x2861a93: mov    QWORD PTR [rbx+0x1c],rax
    0x2861a97: movups xmm0,XMMWORD PTR [r14+0xc]
    0x2861a9c: movups XMMWORD PTR [rbx+0xc],xmm0
    0x2861aa0: mov    rax,QWORD PTR [r14+0x24]
    0x2861aa4: mov    QWORD PTR [rbx+0x24],rax
    0x2861aa8: mov    rax,rbx
    0x2861aab: add    rsp,0x8
    0x2861aaf: pop    rbx
    0x2861ab0: pop    r14
    0x2861ab2: ret
    */
    throw "TODO: reconstruct 0x2861a80";
}
// XP2 pending 0x2861b50
GameCore::City::Operations::Build::ClassParameters & c6::BuildParameters::operator=(const GameCore::City::Operations::Build::ClassParameters &) {
    /* XP2 assembly
    0x2861b50: push   r14
    0x2861b52: push   rbx
    0x2861b53: push   rax
    0x2861b54: mov    r14,rsi
    0x2861b57: mov    rbx,rdi
    0x2861b5a: call   1ea80c0 <GameCore::SharedParameters::Instance::operator=(GameCore::SharedParameters::Instance const&)@plt>
    0x2861b5f: movups xmm0,XMMWORD PTR [r14+0xc]
    0x2861b64: movups xmm1,XMMWORD PTR [r14+0x1c]
    0x2861b69: movups XMMWORD PTR [rbx+0xc],xmm0
    0x2861b6d: movups XMMWORD PTR [rbx+0x1c],xmm1
    0x2861b71: mov    rax,rbx
    0x2861b74: add    rsp,0x8
    0x2861b78: pop    rbx
    0x2861b79: pop    r14
    0x2861b7b: ret
    */
    throw "TODO: reconstruct 0x2861b50";
}
// XP2 pending 0x28218c0
bool c6::BuildParameters::Write(Data::TypedVariantMap & kParameters) const {
    /* XP2 assembly
    0x28218c0: xor    eax,eax
    0x28218c2: ret
    */
    throw "TODO: reconstruct 0x28218c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Manager
// XP2 pending 0x2822c80
c6::CityOperationManager::~CityOperationManager() {
    /* XP2 assembly
    0x2822c80: push   rbx
    0x2822c81: mov    rbx,rdi
    0x2822c84: mov    rax,QWORD PTR [rip+0x12fabb5]        # 3b1d840 <vtable for GameCore::City::Operations::Manager+0x63100>
    0x2822c8b: add    rax,0x10
    0x2822c8f: mov    QWORD PTR [rbx],rax
    0x2822c92: lea    rdi,[rbx+0x38]
    0x2822c96: call   1e81cd0 <eastl::rbtree<unsigned int, eastl::pair<unsigned int const, GameCore::CityOperationTypes>, eastl::less<unsigned int>, eastl::allocator, eastl::use_first<eastl::pair<unsigned int const, GameCore::CityOperationTypes> >, true, true>::~rbtree()@plt>
    0x2822c9b: lea    rdi,[rbx+0x18]
    0x2822c9f: call   1f831e0 <eastl::vector<GameCore::City::Operations::BaseHandler*, eastl::allocator>::~vector()@plt>
    0x2822ca4: mov    rdi,rbx
    0x2822ca7: pop    rbx
    0x2822ca8: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2822c80";
}
// XP2 pending 0x2822cb0
c6::CityOperationManager::~CityOperationManager() {
    /* XP2 assembly
    0x2822cb0: push   rbx
    0x2822cb1: mov    rbx,rdi
    0x2822cb4: call   1e3aa00 <GameCore::City::Operations::Manager::~Manager()@plt>
    0x2822cb9: mov    rdi,rbx
    0x2822cbc: pop    rbx
    0x2822cbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2822cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Operation
// XP2 pending 0x1fe4b60
c6::BuildOperation::~BuildOperation() {
    /* XP2 assembly
    0x1fe4b60: add    rdi,0x8
    0x1fe4b64: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x1fe4b60";
}
// XP2 pending 0x2824260
AutoVariableString c6::BuildOperation::toString() const {
    /* XP2 assembly
    0x2824260: push   r14
    0x2824262: push   rbx
    0x2824263: sub    rsp,0x28
    0x2824267: mov    rbx,rsi
    0x282426a: mov    r14,rdi
    0x282426d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2824272: mov    esi,0x100
    0x2824277: mov    rdi,r14
    0x282427a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x282427f: mov    edx,DWORD PTR [rbx]
    0x2824281: mov    ecx,DWORD PTR [rbx+0x4]
    0x2824284: mov    r8d,DWORD PTR [rbx+0x18]
    0x2824288: lea    rsi,[rip+0x6f4e76]        # 2f19105 <typeinfo name for GameCore::City::Operations::Manager+0x25>
    0x282428f: xor    eax,eax
    0x2824291: mov    rdi,r14
    0x2824294: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2824299: mov    rsi,QWORD PTR [rbx+0x8]
    0x282429d: test   rsi,rsi
    0x28242a0: je     28242c4
    0x28242a2: mov    rax,QWORD PTR [rsi]
    0x28242a5: lea    rdi,[rsp+0x8]
    0x28242aa: call   QWORD PTR [rax+0x30]
    0x28242ad: lea    rsi,[rsp+0x8]
    0x28242b2: mov    rdi,r14
    0x28242b5: call   1ef1860 <eastl::basic_string<char, eastl::allocator>::operator+=(eastl::basic_string<char, eastl::allocator> const&)@plt>
    0x28242ba: lea    rdi,[rsp+0x8]
    0x28242bf: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28242c4: mov    rax,r14
    0x28242c7: add    rsp,0x28
    0x28242cb: pop    rbx
    0x28242cc: pop    r14
    0x28242ce: ret
    0x28242cf: mov    rbx,rax
    0x28242d2: lea    rdi,[rsp+0x8]
    0x28242d7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28242dc: jmp    28242e3
    0x28242de: jmp    28242e0
    0x28242e0: mov    rbx,rax
    0x28242e3: mov    rdi,r14
    0x28242e6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28242eb: mov    rdi,rbx
    0x28242ee: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2824260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::XP2::Build
// XP2 pending 0x2824720
c6::CityBuildOperation::~CityBuildOperation() {
    /* XP2 assembly
    0x2824720: push   rbx
    0x2824721: mov    rbx,rdi
    0x2824724: call   1e00830 <GameCore::City::Operations::BaseHandler::~BaseHandler()@plt>
    0x2824729: mov    rdi,rbx
    0x282472c: pop    rbx
    0x282472d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2824720";
}
// XP2 pending 0x2824330
GameCore::City::Operations::XP2::Build * c6::CityBuildOperation::Create() {
    /* XP2 assembly
    0x2824330: push   rbp
    0x2824331: push   r14
    0x2824333: push   rbx
    0x2824334: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2824339: mov    ebp,eax
    0x282433b: lea    rdx,[rip+0x6f4e75]        # 2f191b7 <typeinfo name for GameCore::City::Operations::XP2::Build+0x27>
    0x2824342: mov    edi,0x10
    0x2824347: mov    ecx,0x1d
    0x282434c: mov    r8d,0x33
    0x2824352: xor    r9d,r9d
    0x2824355: mov    esi,ebp
    0x2824357: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x282435c: mov    rbx,rax
    0x282435f: mov    rdi,rbx
    0x2824362: call   1e7c8a0 <GameCore::City::Operations::XP2::Build::Build()@plt>
    0x2824367: mov    rax,rbx
    0x282436a: pop    rbx
    0x282436b: pop    r14
    0x282436d: pop    rbp
    0x282436e: ret
    0x282436f: mov    r14,rax
    0x2824372: lea    rdx,[rip+0x6f4e3e]        # 2f191b7 <typeinfo name for GameCore::City::Operations::XP2::Build+0x27>
    0x2824379: mov    ecx,0x1d
    0x282437e: mov    r8d,0x33
    0x2824384: xor    r9d,r9d
    0x2824387: mov    rdi,rbx
    0x282438a: mov    esi,ebp
    0x282438c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2824391: mov    rdi,r14
    0x2824394: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2824330";
}
// XP2 pending 0x28243a0
c6::CityBuildOperation::CityBuildOperation() {
    /* XP2 assembly
    0x28243a0: push   rbx
    0x28243a1: mov    rbx,rdi
    0x28243a4: call   1f7c3b0 <GameCore::City::Operations::Build::Build()@plt>
    0x28243a9: mov    rax,QWORD PTR [rip+0x12fc438]        # 3b207e8 <vtable for GameCore::City::Operations::XP2::Build+0x65fa8>
    0x28243b0: add    rax,0x10
    0x28243b4: mov    QWORD PTR [rbx],rax
    0x28243b7: mov    DWORD PTR [rbx+0xc],0x2c0f4a46
    0x28243be: pop    rbx
    0x28243bf: ret
    */
    throw "TODO: reconstruct 0x28243a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Districts
// XP2 pending 0x2ae08f0
c6::PlayerDistrictProduction::~PlayerDistrictProduction() {
    /* XP2 assembly
    0x2ae08f0: push   r14
    0x2ae08f2: push   rbx
    0x2ae08f3: push   rax
    0x2ae08f4: mov    rbx,rdi
    0x2ae08f7: call   1f797c0 <GameCore::Player::Districts::Uninitialize()@plt>
    0x2ae08fc: lea    rdi,[rbx+0x2c8]
    0x2ae0903: call   1f408e0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0908: lea    rdi,[rbx+0x298]
    0x2ae090f: call   1fae0c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0914: lea    rdi,[rbx+0x268]
    0x2ae091b: call   1f9ab00 <FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0920: lea    rdi,[rbx+0x238]
    0x2ae0927: call   1ea23c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae092c: lea    rdi,[rbx+0x208]
    0x2ae0933: call   1e82520 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0938: lea    rdi,[rbx+0x1e0]
    0x2ae093f: call   1ed60b0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0944: lea    rdi,[rbx+0x1b8]
    0x2ae094b: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0950: lea    rdi,[rbx+0x190]
    0x2ae0957: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae095c: lea    rdi,[rbx+0x168]
    0x2ae0963: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0968: lea    rdi,[rbx+0x140]
    0x2ae096f: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0974: lea    rdi,[rbx+0x118]
    0x2ae097b: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0980: lea    rdi,[rbx+0x100]
    0x2ae0987: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae098c: lea    rdi,[rbx+0xe8]
    0x2ae0993: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0998: lea    rdi,[rbx+0xa0]
    0x2ae099f: call   1ecb260 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2ae09a4: lea    rdi,[rbx+0x98]
    0x2ae09ab: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2ae09b0: mov    rdi,rbx
    0x2ae09b3: add    rsp,0x8
    0x2ae09b7: pop    rbx
    0x2ae09b8: pop    r14
    0x2ae09ba: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2ae09bf: mov    r14,rax
    0x2ae09c2: lea    rdi,[rbx+0x2c8]
    0x2ae09c9: call   1f408e0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09ce: lea    rdi,[rbx+0x298]
    0x2ae09d5: call   1fae0c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09da: lea    rdi,[rbx+0x268]
    0x2ae09e1: call   1f9ab00 <FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09e6: lea    rdi,[rbx+0x238]
    0x2ae09ed: call   1ea23c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09f2: lea    rdi,[rbx+0x208]
    0x2ae09f9: call   1e82520 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09fe: lea    rdi,[rbx+0x1e0]
    0x2ae0a05: call   1ed60b0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a0a: lea    rdi,[rbx+0x1b8]
    0x2ae0a11: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a16: lea    rdi,[rbx+0x190]
    0x2ae0a1d: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a22: lea    rdi,[rbx+0x168]
    0x2ae0a29: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a2e: lea    rdi,[rbx+0x140]
    0x2ae0a35: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a3a: lea    rdi,[rbx+0x118]
    0x2ae0a41: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a46: lea    rdi,[rbx+0x100]
    0x2ae0a4d: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a52: lea    rdi,[rbx+0xe8]
    0x2ae0a59: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a5e: lea    rdi,[rbx+0xa0]
    0x2ae0a65: call   1ecb260 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2ae0a6a: lea    rdi,[rbx+0x98]
    0x2ae0a71: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2ae0a76: mov    rdi,rbx
    0x2ae0a79: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2ae0a7e: mov    rdi,r14
    0x2ae0a81: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2ae08f0";
}
// XP2 pending 0x2ae1960
int c6::PlayerDistrictProduction::GetDistrictCreationYield(GameCore::YieldTypes & eYield, GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * pkPlot) const {
    /* XP2 assembly
    0x2ae1960: push   rbp
    0x2ae1961: push   r15
    0x2ae1963: push   r14
    0x2ae1965: push   r13
    0x2ae1967: push   r12
    0x2ae1969: push   rbx
    0x2ae196a: push   rax
    0x2ae196b: mov    r15,rcx
    0x2ae196e: mov    r13d,edx
    0x2ae1971: mov    r14,rsi
    0x2ae1974: mov    rbx,rdi
    0x2ae1977: mov    rdi,r15
    0x2ae197a: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x2ae197f: mov    r12d,eax
    0x2ae1982: mov    DWORD PTR [r14],0xffffffff
    0x2ae1989: add    rbx,0x218
    0x2ae1990: mov    rdi,rbx
    0x2ae1993: call   1e06580 <eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>::begin() const@plt>
    0x2ae1998: mov    rbp,rax
    0x2ae199b: mov    rdi,rbx
    0x2ae199e: call   1e831d0 <eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>::end() const@plt>
    0x2ae19a3: cmp    rbp,rax
    0x2ae19a6: je     2ae19f5
    0x2ae19a8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2ae19b0: cmp    DWORD PTR [rbp+0x0],r13d
    0x2ae19b4: jne    2ae19e4
    0x2ae19b6: cmp    BYTE PTR [rbp+0xd],0x0
    0x2ae19ba: je     2ae19c2
    0x2ae19bc: cmp    r12d,DWORD PTR [rbp+0x10]
    0x2ae19c0: jne    2ae19e4
    0x2ae19c2: cmp    BYTE PTR [rbp+0xc],0x0
    0x2ae19c6: je     2ae19d7
    0x2ae19c8: mov    rax,QWORD PTR [r15]
    0x2ae19cb: mov    rdi,r15
    0x2ae19ce: call   QWORD PTR [rax+0x30]
    0x2ae19d1: test   eax,eax
    0x2ae19d3: jg     2ae19dc
    0x2ae19d5: jmp    2ae19e4
    0x2ae19d7: mov    eax,0x1
    0x2ae19dc: imul   eax,DWORD PTR [rbp+0x8]
    0x2ae19e0: test   eax,eax
    0x2ae19e2: jg     2ae1a06
    0x2ae19e4: add    rbp,0x14
    0x2ae19e8: mov    rdi,rbx
    0x2ae19eb: call   1e831d0 <eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>::end() const@plt>
    0x2ae19f0: cmp    rbp,rax
    0x2ae19f3: jne    2ae19b0
    0x2ae19f5: xor    eax,eax
    0x2ae19f7: add    rsp,0x8
    0x2ae19fb: pop    rbx
    0x2ae19fc: pop    r12
    0x2ae19fe: pop    r13
    0x2ae1a00: pop    r14
    0x2ae1a02: pop    r15
    0x2ae1a04: pop    rbp
    0x2ae1a05: ret
    0x2ae1a06: mov    ecx,DWORD PTR [rbp+0x4]
    0x2ae1a09: mov    DWORD PTR [r14],ecx
    0x2ae1a0c: jmp    2ae19f7
    */
    throw "TODO: reconstruct 0x2ae1960";
}
// XP2 pending 0x2ae22b0
GameCore::CivicTypes c6::PlayerDistrictProduction::FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2ae22b0: push   rbp
    0x2ae22b1: push   r14
    0x2ae22b3: push   rbx
    0x2ae22b4: mov    ebp,esi
    0x2ae22b6: mov    r14,rdi
    0x2ae22b9: add    r14,0x2d8
    0x2ae22c0: mov    rdi,r14
    0x2ae22c3: call   1f83c10 <eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>::begin() const@plt>
    0x2ae22c8: mov    rbx,rax
    0x2ae22cb: mov    rdi,r14
    0x2ae22ce: call   1eda7c0 <eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>::end() const@plt>
    0x2ae22d3: mov    rcx,rax
    0x2ae22d6: mov    eax,0xffffffff
    0x2ae22db: cmp    rbx,rcx
    0x2ae22de: je     2ae22f2
    0x2ae22e0: cmp    DWORD PTR [rbx],ebp
    0x2ae22e2: je     2ae22ef
    0x2ae22e4: add    rbx,0x8
    0x2ae22e8: cmp    rcx,rbx
    0x2ae22eb: jne    2ae22e0
    0x2ae22ed: jmp    2ae22f2
    0x2ae22ef: mov    eax,DWORD PTR [rbx+0x4]
    0x2ae22f2: pop    rbx
    0x2ae22f3: pop    r14
    0x2ae22f5: pop    rbp
    0x2ae22f6: ret
    */
    throw "TODO: reconstruct 0x2ae22b0";
}
// XP2 pending 0x2ae23c0
GameCore::TechTypes c6::PlayerDistrictProduction::FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2ae23c0: push   rbp
    0x2ae23c1: push   r14
    0x2ae23c3: push   rbx
    0x2ae23c4: mov    ebp,esi
    0x2ae23c6: mov    r14,rdi
    0x2ae23c9: add    r14,0x2a8
    0x2ae23d0: mov    rdi,r14
    0x2ae23d3: call   1f09410 <eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>::begin() const@plt>
    0x2ae23d8: mov    rbx,rax
    0x2ae23db: mov    rdi,r14
    0x2ae23de: call   1e01100 <eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>::end() const@plt>
    0x2ae23e3: mov    rcx,rax
    0x2ae23e6: mov    eax,0xffffffff
    0x2ae23eb: cmp    rbx,rcx
    0x2ae23ee: je     2ae2402
    0x2ae23f0: cmp    DWORD PTR [rbx],ebp
    0x2ae23f2: je     2ae23ff
    0x2ae23f4: add    rbx,0x8
    0x2ae23f8: cmp    rcx,rbx
    0x2ae23fb: jne    2ae23f0
    0x2ae23fd: jmp    2ae2402
    0x2ae23ff: mov    eax,DWORD PTR [rbx+0x4]
    0x2ae2402: pop    rbx
    0x2ae2403: pop    r14
    0x2ae2405: pop    rbp
    0x2ae2406: ret
    */
    throw "TODO: reconstruct 0x2ae23c0";
}
// XP2 pending 0x2ae2460
GameCore::IDType c6::PlayerDistrictProduction::FindCityConstructing(GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2ae2460: push   rbp
    0x2ae2461: push   r15
    0x2ae2463: push   r14
    0x2ae2465: push   rbx
    0x2ae2466: sub    rsp,0x18
    0x2ae246a: mov    r14d,esi
    0x2ae246d: mov    rbx,rdi
    0x2ae2470: add    rbx,0xa0
    0x2ae2477: mov    rdi,rbx
    0x2ae247a: call   1e6a8d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Begin()@plt>
    0x2ae247f: mov    QWORD PTR [rsp+0x10],rax
    0x2ae2484: mov    rdi,rbx
    0x2ae2487: call   1f8a2b0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::End()@plt>
    0x2ae248c: mov    QWORD PTR [rsp+0x8],rax
    0x2ae2491: lea    rdi,[rsp+0x10]
    0x2ae2496: lea    rsi,[rsp+0x8]
    0x2ae249b: call   1e43a70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator const&)@plt>
    0x2ae24a0: test   al,al
    0x2ae24a2: je     2ae24ff
    0x2ae24a4: lea    rbp,[rsp+0x10]
    0x2ae24a9: lea    r15,[rsp+0x8]
    0x2ae24ae: xchg   ax,ax
    0x2ae24b0: mov    rdi,rbp
    0x2ae24b3: call   1e58ba0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2ae24b8: mov    rdi,rax
    0x2ae24bb: call   1fb92a0 <GameCore::District::Instance::GetType() const@plt>
    0x2ae24c0: cmp    eax,r14d
    0x2ae24c3: jne    2ae24d9
    0x2ae24c5: mov    rdi,rbp
    0x2ae24c8: call   1e58ba0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2ae24cd: mov    rdi,rax
    0x2ae24d0: call   1fb8ee8 <GameCore::District::Instance::IsComplete() const@plt>
    0x2ae24d5: test   al,al
    0x2ae24d7: je     2ae250f
    0x2ae24d9: xor    esi,esi
    0x2ae24db: mov    rdi,rbp
    0x2ae24de: call   1e093a0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator++(int)@plt>
    0x2ae24e3: mov    rdi,rbx
    0x2ae24e6: call   1f8a2b0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::End()@plt>
    0x2ae24eb: mov    QWORD PTR [rsp+0x8],rax
    0x2ae24f0: mov    rdi,rbp
    0x2ae24f3: mov    rsi,r15
    0x2ae24f6: call   1e43a70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator const&)@plt>
    0x2ae24fb: test   al,al
    0x2ae24fd: jne    2ae24b0
    0x2ae24ff: mov    eax,0xffffffff
    0x2ae2504: add    rsp,0x18
    0x2ae2508: pop    rbx
    0x2ae2509: pop    r14
    0x2ae250b: pop    r15
    0x2ae250d: pop    rbp
    0x2ae250e: ret
    0x2ae250f: lea    rdi,[rsp+0x10]
    0x2ae2514: call   1e58ba0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x2ae2519: mov    rdi,rax
    0x2ae251c: call   1f66ec0 <GameCore::District::Instance::GetCityID() const@plt>
    0x2ae2521: jmp    2ae2504
    */
    throw "TODO: reconstruct 0x2ae2460";
}
// XP2 pending 0x2c8f590
RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator c6::PlayerDistrictProduction::Begin() {
    /* XP2 assembly
    0x2c8f590: add    rdi,0xa0
    0x2c8f597: jmp    1e6a8d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::Begin()@plt>
    */
    throw "TODO: reconstruct 0x2c8f590";
}
// XP2 pending 0x2c8f5d0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator c6::PlayerDistrictProduction::End() {
    /* XP2 assembly
    0x2c8f5d0: add    rdi,0xa0
    0x2c8f5d7: jmp    1f8a2b0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::End()@plt>
    */
    throw "TODO: reconstruct 0x2c8f5d0";
}
// XP2 pending 0x20a11b0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator c6::PlayerDistrictProduction::begin() const {
    /* XP2 assembly
    0x20a11b0: add    rdi,0xa0
    0x20a11b7: jmp    1f51270 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::begin() const@plt>
    */
    throw "TODO: reconstruct 0x20a11b0";
}
// XP2 pending 0x20a11c0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator c6::PlayerDistrictProduction::end() const {
    /* XP2 assembly
    0x20a11c0: add    rdi,0xa0
    0x20a11c7: jmp    1e591f0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::end() const@plt>
    */
    throw "TODO: reconstruct 0x20a11c0";
}
// XP2 pending 0x2ae21f0
AutoVariableString c6::PlayerDistrictProduction::toString() const {
    /* XP2 assembly
    0x2ae21f0: push   r14
    0x2ae21f2: push   rbx
    0x2ae21f3: push   rax
    0x2ae21f4: mov    r14,rsi
    0x2ae21f7: mov    rbx,rdi
    0x2ae21fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae21ff: lea    rsi,[rip+0x47b798]        # 2f5d99e <RecycledIDContainerVersion_Current+0x216>
    0x2ae2206: mov    rdi,rbx
    0x2ae2209: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ae220e: add    r14,0x1e0
    0x2ae2215: mov    rdi,rbx
    0x2ae2218: mov    rsi,r14
    0x2ae221b: call   1e5d7d0 <AutoVariableString& operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts> const&)@plt>
    0x2ae2220: mov    rax,rbx
    0x2ae2223: add    rsp,0x8
    0x2ae2227: pop    rbx
    0x2ae2228: pop    r14
    0x2ae222a: ret
    0x2ae222b: mov    r14,rax
    0x2ae222e: mov    rdi,rbx
    0x2ae2231: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae2236: mov    rdi,r14
    0x2ae2239: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2ae21f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Tag::Repository
// XP2 pending 0x290dfa0
c6::TagRepository::~TagRepository() {
    /* XP2 assembly
    0x290dfa0: push   rbx
    0x290dfa1: mov    rbx,rdi
    0x290dfa4: lea    rdi,[rbx+0x78]
    0x290dfa8: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfad: lea    rdi,[rbx+0x60]
    0x290dfb1: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfb6: lea    rdi,[rbx+0x48]
    0x290dfba: call   1e72400 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int> > >::~__vector_base()@plt>
    0x290dfbf: lea    rdi,[rbx+0x30]
    0x290dfc3: call   1e97120 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x290dfc8: lea    rdi,[rbx+0x18]
    0x290dfcc: call   1e96750 <std::__1::__vector_base<std::__1::tuple<unsigned int, unsigned int>, std::__1::allocator<std::__1::tuple<unsigned int, unsigned int> > >::~__vector_base()@plt>
    0x290dfd1: mov    rdi,rbx
    0x290dfd4: pop    rbx
    0x290dfd5: jmp    1f316b0 <std::__1::__vector_base<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > >, std::__1::allocator<std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > > >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x290dfa0";
}
// XP2 pending 0x2d52e00
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypes(c6::TagRepository::TagLookupId tagId) const {
    /* XP2 assembly
    0x2d52e00: push   r15
    0x2d52e02: push   r14
    0x2d52e04: push   r12
    0x2d52e06: push   rbx
    0x2d52e07: push   rax
    0x2d52e08: mov    r14,rsi
    0x2d52e0b: mov    r15,rdi
    0x2d52e0e: xorps  xmm0,xmm0
    0x2d52e11: movups XMMWORD PTR [r15],xmm0
    0x2d52e15: mov    QWORD PTR [r15+0x10],0x0
    0x2d52e1d: mov    rdi,r14
    0x2d52e20: mov    esi,edx
    0x2d52e22: call   1e46760 <GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const@plt>
    0x2d52e27: mov    rbx,rax
    0x2d52e2a: mov    r12,rdx
    0x2d52e2d: mov    rsi,r12
    0x2d52e30: sub    rsi,rbx
    0x2d52e33: sar    rsi,0x3
    0x2d52e37: mov    rdi,r15
    0x2d52e3a: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d52e3f: cmp    rbx,r12
    0x2d52e42: je     2d52e91
    0x2d52e44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d52e50: mov    eax,DWORD PTR [rbx+0x4]
    0x2d52e53: mov    rcx,QWORD PTR [r14]
    0x2d52e56: imul   rax,rax,0x38
    0x2d52e5a: lea    rsi,[rcx+rax*1]
    0x2d52e5e: add    rsi,0x18
    0x2d52e62: mov    rax,QWORD PTR [r15+0x8]
    0x2d52e66: cmp    rax,QWORD PTR [r15+0x10]
    0x2d52e6a: jae    2d52e80
    0x2d52e6c: mov    ecx,DWORD PTR [rsi]
    0x2d52e6e: mov    DWORD PTR [rax],ecx
    0x2d52e70: add    QWORD PTR [r15+0x8],0x4
    0x2d52e75: jmp    2d52e88
    0x2d52e77: nop    WORD PTR [rax+rax*1+0x0]
    0x2d52e80: mov    rdi,r15
    0x2d52e83: call   1e56b80 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int const&>(unsigned int const&)@plt>
    0x2d52e88: add    rbx,0x8
    0x2d52e8c: cmp    r12,rbx
    0x2d52e8f: jne    2d52e50
    0x2d52e91: mov    rax,r15
    0x2d52e94: add    rsp,0x8
    0x2d52e98: pop    rbx
    0x2d52e99: pop    r12
    0x2d52e9b: pop    r14
    0x2d52e9d: pop    r15
    0x2d52e9f: ret
    0x2d52ea0: jmp    2d52ea2
    0x2d52ea2: mov    rbx,rax
    0x2d52ea5: mov    rdi,r15
    0x2d52ea8: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d52ead: mov    rdi,rbx
    0x2d52eb0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d52e00";
}
// XP2 pending 0x2d52f10
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypes(const char * szTagName) const {
    /* XP2 assembly
    0x2d52f10: push   r14
    0x2d52f12: push   rbx
    0x2d52f13: push   rax
    0x2d52f14: mov    r14,rsi
    0x2d52f17: mov    rbx,rdi
    0x2d52f1a: mov    DWORD PTR [rsp+0x4],0x0
    0x2d52f22: lea    rax,[rsp+0x4]
    0x2d52f27: mov    rdi,r14
    0x2d52f2a: mov    rsi,rdx
    0x2d52f2d: mov    rdx,rax
    0x2d52f30: call   1f6d5c0 <GameCore::Tag::Repository::GetTagLookupId(char const*, unsigned int&) const@plt>
    0x2d52f35: test   al,al
    0x2d52f37: je     2d52f4a
    0x2d52f39: mov    edx,DWORD PTR [rsp+0x4]
    0x2d52f3d: mov    rdi,rbx
    0x2d52f40: mov    rsi,r14
    0x2d52f43: call   1efbea0 <GameCore::Tag::Repository::GetTaggedTypes(unsigned int) const@plt>
    0x2d52f48: jmp    2d52f58
    0x2d52f4a: xorps  xmm0,xmm0
    0x2d52f4d: movups XMMWORD PTR [rbx],xmm0
    0x2d52f50: mov    QWORD PTR [rbx+0x10],0x0
    0x2d52f58: mov    rax,rbx
    0x2d52f5b: add    rsp,0x8
    0x2d52f5f: pop    rbx
    0x2d52f60: pop    r14
    0x2d52f62: ret
    */
    throw "TODO: reconstruct 0x2d52f10";
}
// XP2 pending 0x2d52f80
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypesByKind(c6::TagRepository::TagLookupId tagId, const char * szKindName) const {
    /* XP2 assembly
    0x2d52f80: push   rbp
    0x2d52f81: push   r15
    0x2d52f83: push   r14
    0x2d52f85: push   r13
    0x2d52f87: push   r12
    0x2d52f89: push   rbx
    0x2d52f8a: push   rax
    0x2d52f8b: mov    r12,rcx
    0x2d52f8e: mov    r15,rsi
    0x2d52f91: mov    rbp,rdi
    0x2d52f94: xorps  xmm0,xmm0
    0x2d52f97: movups XMMWORD PTR [rbp+0x0],xmm0
    0x2d52f9b: mov    QWORD PTR [rbp+0x10],0x0
    0x2d52fa3: mov    rdi,r15
    0x2d52fa6: mov    esi,edx
    0x2d52fa8: mov    QWORD PTR [rsp],rbp
    0x2d52fac: call   1e46760 <GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const@plt>
    0x2d52fb1: mov    rbx,rax
    0x2d52fb4: mov    r13,rdx
    0x2d52fb7: mov    rsi,r13
    0x2d52fba: sub    rsi,rbx
    0x2d52fbd: sar    rsi,0x3
    0x2d52fc1: mov    rdi,rbp
    0x2d52fc4: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d52fc9: cmp    rbx,r13
    0x2d52fcc: je     2d5307d
    0x2d52fd2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d52fe0: mov    eax,DWORD PTR [rbx+0x4]
    0x2d52fe3: mov    r14,QWORD PTR [r15]
    0x2d52fe6: imul   rbp,rax,0x38
    0x2d52fea: mov    rdi,r12
    0x2d52fed: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x2d52ff2: movzx  ecx,BYTE PTR [r14+rbp*1+0x20]
    0x2d52ff8: test   cl,0x1
    0x2d52ffb: je     2d53010
    0x2d52ffd: mov    rcx,QWORD PTR [r14+rbp*1+0x28]
    0x2d53002: cmp    rax,rcx
    0x2d53005: je     2d5301a
    0x2d53007: jmp    2d53070
    0x2d53009: nop    DWORD PTR [rax+0x0]
    0x2d53010: shr    cl,1
    0x2d53012: movzx  ecx,cl
    0x2d53015: cmp    rax,rcx
    0x2d53018: jne    2d53070
    0x2d5301a: lea    rdi,[r14+rbp*1]
    0x2d5301e: add    rdi,0x20
    0x2d53022: xor    esi,esi
    0x2d53024: mov    rdx,0xffffffffffffffff
    0x2d5302b: mov    rcx,r12
    0x2d5302e: mov    r8,rax
    0x2d53031: call   1e2d070 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::compare(unsigned long, unsigned long, char const*, unsigned long) const@plt>
    0x2d53036: test   eax,eax
    0x2d53038: jne    2d53070
    0x2d5303a: mov    rax,QWORD PTR [r15]
    0x2d5303d: lea    rsi,[rax+rbp*1]
    0x2d53041: add    rsi,0x18
    0x2d53045: mov    rdi,QWORD PTR [rsp]
    0x2d53049: mov    rax,QWORD PTR [rdi+0x8]
    0x2d5304d: cmp    rax,QWORD PTR [rdi+0x10]
    0x2d53051: jae    2d5305e
    0x2d53053: mov    ecx,DWORD PTR [rsi]
    0x2d53055: mov    DWORD PTR [rax],ecx
    0x2d53057: add    QWORD PTR [rdi+0x8],0x4
    0x2d5305c: jmp    2d53070
    0x2d5305e: call   1e56b80 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int const&>(unsigned int const&)@plt>
    0x2d53063: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2d53070: add    rbx,0x8
    0x2d53074: cmp    r13,rbx
    0x2d53077: jne    2d52fe0
    0x2d5307d: mov    rax,QWORD PTR [rsp]
    0x2d53081: add    rsp,0x8
    0x2d53085: pop    rbx
    0x2d53086: pop    r12
    0x2d53088: pop    r13
    0x2d5308a: pop    r14
    0x2d5308c: pop    r15
    0x2d5308e: pop    rbp
    0x2d5308f: ret
    0x2d53090: jmp    2d53092
    0x2d53092: mov    rbx,rax
    0x2d53095: mov    rdi,QWORD PTR [rsp]
    0x2d53099: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d5309e: mov    rdi,rbx
    0x2d530a1: call   1f76d40 <_Unwind_Resume@plt>
    0x2d530a6: mov    rdi,rax
    0x2d530a9: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d52f80";
}
// XP2 pending 0x2d530b0
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const {
    /* XP2 assembly
    0x2d530b0: push   r15
    0x2d530b2: push   r14
    0x2d530b4: push   rbx
    0x2d530b5: sub    rsp,0x10
    0x2d530b9: mov    r14,rcx
    0x2d530bc: mov    r15,rsi
    0x2d530bf: mov    rbx,rdi
    0x2d530c2: mov    DWORD PTR [rsp+0xc],0x0
    0x2d530ca: lea    rax,[rsp+0xc]
    0x2d530cf: mov    rdi,r15
    0x2d530d2: mov    rsi,rdx
    0x2d530d5: mov    rdx,rax
    0x2d530d8: call   1f6d5c0 <GameCore::Tag::Repository::GetTagLookupId(char const*, unsigned int&) const@plt>
    0x2d530dd: test   al,al
    0x2d530df: je     2d530f5
    0x2d530e1: mov    edx,DWORD PTR [rsp+0xc]
    0x2d530e5: mov    rdi,rbx
    0x2d530e8: mov    rsi,r15
    0x2d530eb: mov    rcx,r14
    0x2d530ee: call   1e84bc0 <GameCore::Tag::Repository::GetTaggedTypesByKind(unsigned int, char const*) const@plt>
    0x2d530f3: jmp    2d53103
    0x2d530f5: xorps  xmm0,xmm0
    0x2d530f8: movups XMMWORD PTR [rbx],xmm0
    0x2d530fb: mov    QWORD PTR [rbx+0x10],0x0
    0x2d53103: mov    rax,rbx
    0x2d53106: add    rsp,0x10
    0x2d5310a: pop    rbx
    0x2d5310b: pop    r14
    0x2d5310d: pop    r15
    0x2d5310f: ret
    */
    throw "TODO: reconstruct 0x2d530b0";
}
// XP2 pending 0x2d53110
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTypeTags(c6::TagRepository::TypeHash typeHash) const {
    /* XP2 assembly
    0x2d53110: push   r15
    0x2d53112: push   r14
    0x2d53114: push   r12
    0x2d53116: push   rbx
    0x2d53117: push   rax
    0x2d53118: mov    rbx,rsi
    0x2d5311b: mov    r14,rdi
    0x2d5311e: xorps  xmm0,xmm0
    0x2d53121: movups XMMWORD PTR [r14],xmm0
    0x2d53125: mov    QWORD PTR [r14+0x10],0x0
    0x2d5312d: lea    rax,[rsp+0x4]
    0x2d53132: mov    rdi,rbx
    0x2d53135: mov    esi,edx
    0x2d53137: mov    rdx,rax
    0x2d5313a: call   1f97650 <GameCore::Tag::Repository::GetTypeIndex(unsigned int, unsigned int&) const@plt>
    0x2d5313f: test   al,al
    0x2d53141: je     2d531a4
    0x2d53143: mov    esi,DWORD PTR [rsp+0x4]
    0x2d53147: mov    rdi,rbx
    0x2d5314a: call   1ebef40 <GameCore::Tag::Repository::GetTypeTagRange(unsigned int) const@plt>
    0x2d5314f: mov    rbx,rax
    0x2d53152: mov    r15,rdx
    0x2d53155: mov    rsi,r15
    0x2d53158: sub    rsi,rbx
    0x2d5315b: sar    rsi,0x3
    0x2d5315f: mov    rdi,r14
    0x2d53162: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d53167: cmp    rbx,r15
    0x2d5316a: je     2d531a4
    0x2d5316c: mov    r12,rsp
    0x2d5316f: nop
    0x2d53170: mov    eax,DWORD PTR [rbx+0x4]
    0x2d53173: mov    DWORD PTR [rsp],eax
    0x2d53176: mov    rcx,QWORD PTR [r14+0x8]
    0x2d5317a: cmp    rcx,QWORD PTR [r14+0x10]
    0x2d5317e: jae    2d53190
    0x2d53180: mov    DWORD PTR [rcx],eax
    0x2d53182: add    QWORD PTR [r14+0x8],0x4
    0x2d53187: jmp    2d5319b
    0x2d53189: nop    DWORD PTR [rax+0x0]
    0x2d53190: mov    rdi,r14
    0x2d53193: mov    rsi,r12
    0x2d53196: call   1e5d1b0 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int&>(unsigned int&)@plt>
    0x2d5319b: add    rbx,0x8
    0x2d5319f: cmp    r15,rbx
    0x2d531a2: jne    2d53170
    0x2d531a4: mov    rax,r14
    0x2d531a7: add    rsp,0x8
    0x2d531ab: pop    rbx
    0x2d531ac: pop    r12
    0x2d531ae: pop    r14
    0x2d531b0: pop    r15
    0x2d531b2: ret
    0x2d531b3: jmp    2d531b7
    0x2d531b5: jmp    2d531b7
    0x2d531b7: mov    rbx,rax
    0x2d531ba: mov    rdi,r14
    0x2d531bd: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d531c2: mov    rdi,rbx
    0x2d531c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d53110";
}
// XP2 pending 0x2d53280
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTypeTags(const char * szTypeName) const {
    /* XP2 assembly
    0x2d53280: push   r15
    0x2d53282: push   r14
    0x2d53284: push   r12
    0x2d53286: push   rbx
    0x2d53287: push   rax
    0x2d53288: mov    rbx,rsi
    0x2d5328b: mov    r14,rdi
    0x2d5328e: xorps  xmm0,xmm0
    0x2d53291: movups XMMWORD PTR [r14],xmm0
    0x2d53295: mov    QWORD PTR [r14+0x10],0x0
    0x2d5329d: mov    DWORD PTR [rsp],0x0
    0x2d532a4: mov    rax,rsp
    0x2d532a7: mov    rdi,rbx
    0x2d532aa: mov    rsi,rdx
    0x2d532ad: mov    rdx,rax
    0x2d532b0: call   1ef5c00 <GameCore::Tag::Repository::GetTypeIndex(char const*, unsigned int&) const@plt>
    0x2d532b5: test   al,al
    0x2d532b7: je     2d53324
    0x2d532b9: mov    esi,DWORD PTR [rsp]
    0x2d532bc: mov    rdi,rbx
    0x2d532bf: call   1ebef40 <GameCore::Tag::Repository::GetTypeTagRange(unsigned int) const@plt>
    0x2d532c4: mov    rbx,rax
    0x2d532c7: mov    r15,rdx
    0x2d532ca: mov    rsi,r15
    0x2d532cd: sub    rsi,rbx
    0x2d532d0: sar    rsi,0x3
    0x2d532d4: mov    rdi,r14
    0x2d532d7: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d532dc: cmp    rbx,r15
    0x2d532df: je     2d53324
    0x2d532e1: lea    r12,[rsp+0x4]
    0x2d532e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2d532f0: mov    eax,DWORD PTR [rbx+0x4]
    0x2d532f3: mov    DWORD PTR [rsp+0x4],eax
    0x2d532f7: mov    rcx,QWORD PTR [r14+0x8]
    0x2d532fb: cmp    rcx,QWORD PTR [r14+0x10]
    0x2d532ff: jae    2d53310
    0x2d53301: mov    DWORD PTR [rcx],eax
    0x2d53303: add    QWORD PTR [r14+0x8],0x4
    0x2d53308: jmp    2d5331b
    0x2d5330a: nop    WORD PTR [rax+rax*1+0x0]
    0x2d53310: mov    rdi,r14
    0x2d53313: mov    rsi,r12
    0x2d53316: call   1e5d1b0 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int&>(unsigned int&)@plt>
    0x2d5331b: add    rbx,0x8
    0x2d5331f: cmp    r15,rbx
    0x2d53322: jne    2d532f0
    0x2d53324: mov    rax,r14
    0x2d53327: add    rsp,0x8
    0x2d5332b: pop    rbx
    0x2d5332c: pop    r12
    0x2d5332e: pop    r14
    0x2d53330: pop    r15
    0x2d53332: ret
    0x2d53333: jmp    2d53337
    0x2d53335: jmp    2d53337
    0x2d53337: mov    rbx,rax
    0x2d5333a: mov    rdi,r14
    0x2d5333d: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d53342: mov    rdi,rbx
    0x2d53345: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d53280";
}
// XP2 pending 0x2d53350
const char * c6::TagRepository::GetTagName(c6::TagRepository::TagLookupId tagId) const {
    /* XP2 assembly
    0x2d53350: mov    ecx,esi
    0x2d53352: mov    rax,QWORD PTR [rdi+0x50]
    0x2d53356: sub    rax,QWORD PTR [rdi+0x48]
    0x2d5335a: sar    rax,0x5
    0x2d5335e: cmp    rax,rcx
    0x2d53361: jbe    2d53379
    0x2d53363: mov    rax,QWORD PTR [rdi+0x48]
    0x2d53367: shl    rcx,0x5
    0x2d5336b: test   BYTE PTR [rax+rcx*1],0x1
    0x2d5336f: jne    2d5337c
    0x2d53371: add    rax,rcx
    0x2d53374: add    rax,0x1
    0x2d53378: ret
    0x2d53379: xor    eax,eax
    0x2d5337b: ret
    0x2d5337c: mov    rax,QWORD PTR [rax+rcx*1+0x10]
    0x2d53381: ret
    */
    throw "TODO: reconstruct 0x2d53350";
}
// XP2 pending 0x2d53560
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetVocabularyTags(const char * szVocabularyName) const {
    /* XP2 assembly
    0x2d53560: push   rbp
    0x2d53561: push   r15
    0x2d53563: push   r14
    0x2d53565: push   r12
    0x2d53567: push   rbx
    0x2d53568: sub    rsp,0x10
    0x2d5356c: mov    QWORD PTR [rsp+0x8],rdx
    0x2d53571: mov    r14,rdi
    0x2d53574: xorps  xmm0,xmm0
    0x2d53577: movups XMMWORD PTR [r14],xmm0
    0x2d5357b: mov    r12,rsi
    0x2d5357e: mov    QWORD PTR [r14+0x10],0x0
    0x2d53586: mov    rdi,QWORD PTR [r12+0x30]
    0x2d5358b: mov    rsi,QWORD PTR [r12+0x38]
    0x2d53590: lea    rdx,[rsp+0x8]
    0x2d53595: mov    rcx,rsp
    0x2d53598: call   1f302a0 <std::__1::pair<std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*> > std::__1::__equal_range<std::__1::__less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, char const*>&, std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, char const*>(std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, std::__1::__wrap_iter<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const*>, char const* const&, std::__1::__less<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, char const*>&)@plt>
    0x2d5359d: cmp    rax,rdx
    0x2d535a0: je     2d53646
    0x2d535a6: sub    rax,QWORD PTR [r12+0x30]
    0x2d535ab: shr    rax,0x3
    0x2d535af: imul   ebp,eax,0xaaaaaaab
    0x2d535b5: cmp    ebp,0xffffffff
    0x2d535b8: je     2d53646
    0x2d535be: mov    rax,QWORD PTR [r12+0x48]
    0x2d535c3: mov    rcx,QWORD PTR [r12+0x50]
    0x2d535c8: xor    esi,esi
    0x2d535ca: cmp    rax,rcx
    0x2d535cd: je     2d535e5
    0x2d535cf: nop
    0x2d535d0: xor    edx,edx
    0x2d535d2: cmp    DWORD PTR [rax+0x18],ebp
    0x2d535d5: sete   dl
    0x2d535d8: add    esi,edx
    0x2d535da: add    rax,0x20
    0x2d535de: cmp    rcx,rax
    0x2d535e1: jne    2d535d0
    0x2d535e3: mov    esi,esi
    0x2d535e5: mov    rdi,r14
    0x2d535e8: call   1eb3a50 <std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::reserve(unsigned long)@plt>
    0x2d535ed: mov    rbx,QWORD PTR [r12+0x48]
    0x2d535f2: cmp    rbx,QWORD PTR [r12+0x50]
    0x2d535f7: je     2d53646
    0x2d535f9: lea    r15,[rsp+0x4]
    0x2d535fe: xchg   ax,ax
    0x2d53600: cmp    DWORD PTR [rbx+0x18],ebp
    0x2d53603: jne    2d5363b
    0x2d53605: mov    rax,rbx
    0x2d53608: sub    rax,QWORD PTR [r12+0x48]
    0x2d5360d: shr    rax,0x5
    0x2d53611: mov    DWORD PTR [rsp+0x4],eax
    0x2d53615: mov    rcx,QWORD PTR [r14+0x8]
    0x2d53619: cmp    rcx,QWORD PTR [r14+0x10]
    0x2d5361d: jae    2d53630
    0x2d5361f: mov    DWORD PTR [rcx],eax
    0x2d53621: add    QWORD PTR [r14+0x8],0x4
    0x2d53626: jmp    2d5363b
    0x2d53628: nop    DWORD PTR [rax+rax*1+0x0]
    0x2d53630: mov    rdi,r14
    0x2d53633: mov    rsi,r15
    0x2d53636: call   1ecff90 <void std::__1::vector<unsigned int, std::__1::allocator<unsigned int> >::__emplace_back_slow_path<unsigned int>(unsigned int&&)@plt>
    0x2d5363b: add    rbx,0x20
    0x2d5363f: cmp    rbx,QWORD PTR [r12+0x50]
    0x2d53644: jne    2d53600
    0x2d53646: mov    rax,r14
    0x2d53649: add    rsp,0x10
    0x2d5364d: pop    rbx
    0x2d5364e: pop    r12
    0x2d53650: pop    r14
    0x2d53652: pop    r15
    0x2d53654: pop    rbp
    0x2d53655: ret
    0x2d53656: jmp    2d5365a
    0x2d53658: jmp    2d5365a
    0x2d5365a: mov    rbx,rax
    0x2d5365d: mov    rdi,r14
    0x2d53660: call   1ecc800 <std::__1::__vector_base<unsigned int, std::__1::allocator<unsigned int> >::~__vector_base()@plt>
    0x2d53665: mov    rdi,rbx
    0x2d53668: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d53560";
}
// XP2 pending 0x2d53670
const char * c6::TagRepository::GetTagVocabulary(c6::TagRepository::TagLookupId tagId) const {
    /* XP2 assembly
    0x2d53670: push   rbx
    0x2d53671: sub    rsp,0x20
    0x2d53675: mov    rbx,rdi
    0x2d53678: mov    esi,esi
    0x2d5367a: mov    rax,QWORD PTR [rbx+0x50]
    0x2d5367e: sub    rax,QWORD PTR [rbx+0x48]
    0x2d53682: sar    rax,0x5
    0x2d53686: cmp    rax,rsi
    0x2d53689: jbe    2d536c9
    0x2d5368b: shl    rsi,0x5
    0x2d5368f: add    rsi,QWORD PTR [rbx+0x48]
    0x2d53693: mov    rdi,rsp
    0x2d53696: call   1e31270 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>::tuple(std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int> const&)@plt>
    0x2d5369b: mov    eax,DWORD PTR [rsp+0x18]
    0x2d5369f: mov    ecx,0xffffffff
    0x2d536a4: cmp    rax,rcx
    0x2d536a7: je     2d536c1
    0x2d536a9: mov    rcx,QWORD PTR [rbx+0x30]
    0x2d536ad: lea    rax,[rax+rax*2]
    0x2d536b1: test   BYTE PTR [rcx+rax*8],0x1
    0x2d536b5: jne    2d536cd
    0x2d536b7: lea    rbx,[rcx+rax*8]
    0x2d536bb: add    rbx,0x1
    0x2d536bf: jmp    2d536d2
    0x2d536c1: mov    rdi,rsp
    0x2d536c4: call   1f22d70 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>::~tuple()@plt>
    0x2d536c9: xor    ebx,ebx
    0x2d536cb: jmp    2d536da
    0x2d536cd: mov    rbx,QWORD PTR [rcx+rax*8+0x10]
    0x2d536d2: mov    rdi,rsp
    0x2d536d5: call   1f22d70 <std::__1::tuple<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, unsigned int>::~tuple()@plt>
    0x2d536da: mov    rax,rbx
    0x2d536dd: add    rsp,0x20
    0x2d536e1: pop    rbx
    0x2d536e2: ret
    */
    throw "TODO: reconstruct 0x2d53670";
}
// XP2 pending 0x2d536f0
const char * c6::TagRepository::GetTagVocabulary(const char * szTagName) const {
    /* XP2 assembly
    0x2d536f0: push   rbx
    0x2d536f1: sub    rsp,0x10
    0x2d536f5: mov    rbx,rdi
    0x2d536f8: mov    DWORD PTR [rsp+0xc],0x0
    0x2d53700: lea    rdx,[rsp+0xc]
    0x2d53705: call   1f6d5c0 <GameCore::Tag::Repository::GetTagLookupId(char const*, unsigned int&) const@plt>
    0x2d5370a: test   al,al
    0x2d5370c: je     2d5371c
    0x2d5370e: mov    esi,DWORD PTR [rsp+0xc]
    0x2d53712: mov    rdi,rbx
    0x2d53715: call   1ed4440 <GameCore::Tag::Repository::GetTagVocabulary(unsigned int) const@plt>
    0x2d5371a: jmp    2d5371e
    0x2d5371c: xor    eax,eax
    0x2d5371e: add    rsp,0x10
    0x2d53722: pop    rbx
    0x2d53723: ret
    */
    throw "TODO: reconstruct 0x2d536f0";
}
// XP2 pending 0x2d52ec0
std::__1::tuple<std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *>, std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *> > c6::TagRepository::GetTagTypeRange(c6::TagRepository::ContainerIndex tag_index) const {
    /* XP2 assembly
    0x2d52ec0: push   r15
    0x2d52ec2: push   r14
    0x2d52ec4: push   rbx
    0x2d52ec5: sub    rsp,0x10
    0x2d52ec9: mov    DWORD PTR [rsp+0xc],esi
    0x2d52ecd: mov    rax,QWORD PTR [rdi+0x78]
    0x2d52ed1: mov    r15,QWORD PTR [rdi+0x80]
    0x2d52ed8: lea    r14,[rsp+0xc]
    0x2d52edd: mov    rdi,rax
    0x2d52ee0: mov    rsi,r15
    0x2d52ee3: mov    rdx,r14
    0x2d52ee6: call   2d53770 <std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int, GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_8>(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int const&, GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_8)>
    0x2d52eeb: mov    rbx,rax
    0x2d52eee: mov    rdi,rbx
    0x2d52ef1: mov    rsi,r15
    0x2d52ef4: mov    rdx,r14
    0x2d52ef7: call   2d53cc0 <std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*> std::__1::__upper_bound<GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_9&, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int>(std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, std::__1::__wrap_iter<std::__1::tuple<unsigned int, unsigned int> const*>, unsigned int const&, GameCore::Tag::Repository::GetTagTypeRange(unsigned int) const::$_9&)>
    0x2d52efc: mov    rcx,rax
    0x2d52eff: mov    rax,rbx
    0x2d52f02: mov    rdx,rcx
    0x2d52f05: add    rsp,0x10
    0x2d52f09: pop    rbx
    0x2d52f0a: pop    r14
    0x2d52f0c: pop    r15
    0x2d52f0e: ret
    */
    throw "TODO: reconstruct 0x2d52ec0";
}
#endif // XP2 scaffold

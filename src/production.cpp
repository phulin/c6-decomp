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
    throw "TODO: reconstruct 0x285ce10";
}
// XP2 pending 0x285ce20
void c6::CityBuildQueue::RestoreVisibility() {
    throw "TODO: reconstruct 0x285ce20";
}
// XP2 pending 0x285ce30
AutoVariableString c6::CityBuildQueue::toString() const {
    throw "TODO: reconstruct 0x285ce30";
}
// XP2 pending 0x285d290
uint c6::CityBuildQueue::GetConstructionLocationListSize() const {
    throw "TODO: reconstruct 0x285d290";
}
// XP2 pending 0x285d2a0
uint c6::CityBuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d2a0";
}
// XP2 pending 0x285d300
uint c6::CityBuildQueue::GetUnitListSize() const {
    throw "TODO: reconstruct 0x285d300";
}
// XP2 pending 0x285d310
void c6::CityBuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d310";
}
// XP2 pending 0x285d370
void c6::CityBuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d370";
}
// XP2 pending 0x285d3d0
void c6::CityBuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d3d0";
}
// XP2 pending 0x285d430
void c6::CityBuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d430";
}
// XP2 pending 0x285d490
void c6::CityBuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d490";
}
// XP2 pending 0x285d510
void c6::CityBuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d510";
}
// XP2 pending 0x285d5a0
void c6::CityBuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d5a0";
}
// XP2 pending 0x285d630
uint c6::CityBuildQueue::GetBuildingListSize() const {
    throw "TODO: reconstruct 0x285d630";
}
// XP2 pending 0x285d640
void c6::CityBuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d640";
}
// XP2 pending 0x285d6a0
void c6::CityBuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d6a0";
}
// XP2 pending 0x285d700
uint c6::CityBuildQueue::GetDistrictListSize() const {
    throw "TODO: reconstruct 0x285d700";
}
// XP2 pending 0x285d710
void c6::CityBuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d710";
}
// XP2 pending 0x285d770
void c6::CityBuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d770";
}
// XP2 pending 0x285d7d0
uint c6::CityBuildQueue::GetProjectListSize() const {
    throw "TODO: reconstruct 0x285d7d0";
}
// XP2 pending 0x285d7e0
void c6::CityBuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d7e0";
}
// XP2 pending 0x285d840
void c6::CityBuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    throw "TODO: reconstruct 0x285d840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::BuildQueue::ProgressUpdateParameters
// XP2 pending 0x285f5d0
c6::ProgressUpdateParameters::~ProgressUpdateParameters() {
    throw "TODO: reconstruct 0x285f5d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::BuildQueueNode
// XP2 pending 0x28608a0
c6::BuildQueueNode::~BuildQueueNode() {
    throw "TODO: reconstruct 0x28608a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Buildings
// XP2 pending 0x2863730
c6::CityBuildings::~CityBuildings() {
    throw "TODO: reconstruct 0x2863730";
}
// XP2 pending 0x2863c30
GameCore::City::Buildings & c6::CityBuildings::operator=(const GameCore::City::Buildings & source) {
    throw "TODO: reconstruct 0x2863c30";
}
// XP2 pending 0x2864f30
void c6::CityBuildings::RestoreVisualState() {
    throw "TODO: reconstruct 0x2864f30";
}
// XP2 pending 0x2865260
void c6::CityBuildings::RestoreVisibility() {
    throw "TODO: reconstruct 0x2865260";
}
// XP2 pending 0x2865ee0
bool c6::CityBuildings::CanTradeGreatWorks(GameCore::GreatWorkListIndex iExistingWork, GameCore::GreatWorkListIndex iTradedWork) const {
    throw "TODO: reconstruct 0x2865ee0";
}
// XP2 pending 0x28682c0
AutoVariableString c6::CityBuildings::toString() const {
    throw "TODO: reconstruct 0x28682c0";
}
// XP2 pending 0x28683a0
bool c6::CityBuildings::HasGreatWorkInTile(GameCore::GreatPersonIndividualTypes eGreatPerson, GameCore::PlotCoord kCoord) const {
    throw "TODO: reconstruct 0x28683a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Districts
// XP2 pending 0x2884c70
c6::DistrictProduction::DistrictProduction() {
    throw "TODO: reconstruct 0x2884c70";
}
// XP2 pending 0x2884cb0
c6::DistrictProduction::~DistrictProduction() {
    throw "TODO: reconstruct 0x2884cb0";
}
// XP2 pending 0x28b0180
GameCore::City::Districts & c6::DistrictProduction::operator=(GameCore::City::Districts && other) {
    throw "TODO: reconstruct 0x28b0180";
}
// XP2 pending 0x2429840
uint c6::DistrictProduction::size() const {
    throw "TODO: reconstruct 0x2429840";
}
// XP2 pending 0x28869f0
c6::DistrictProduction::MatchNextFunction c6::DistrictProduction::GetMatchContaminated() const {
    throw "TODO: reconstruct 0x28869f0";
}
// XP2 pending 0x2886a20
c6::DistrictProduction::MatchNextFunction c6::DistrictProduction::GetMatchOccupiedByEnemy() const {
    throw "TODO: reconstruct 0x2886a20";
}
// XP2 pending 0x2886660
const GameCore::District::Instance * c6::DistrictProduction::GetNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) const {
    throw "TODO: reconstruct 0x2886660";
}
// XP2 pending 0x28864a0
const GameCore::District::Instance * c6::DistrictProduction::GetNext(c6::DistrictProduction::MatchNextFunction kFunc, uint uiWantIndex) const {
    throw "TODO: reconstruct 0x28864a0";
}
// XP2 pending 0x28868f0
GameCore::District::Instance * c6::DistrictProduction::EditNext(GameCore::DistrictTypes eDistrictType, uint uiWantIndex) {
    throw "TODO: reconstruct 0x28868f0";
}
// XP2 pending 0x2885490
AutoVariableString c6::DistrictProduction::toString() const {
    throw "TODO: reconstruct 0x2885490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::BaseHandler
// XP2 pending 0x2822940
c6::CityOperationHandler::CityOperationHandler() {
    throw "TODO: reconstruct 0x2822940";
}
// XP2 pending 0x2821690
c6::CityOperationHandler::~CityOperationHandler() {
    throw "TODO: reconstruct 0x2821690";
}
// XP2 pending 0x28216a0
c6::CityOperationHandler::~CityOperationHandler() {
    throw "TODO: reconstruct 0x28216a0";
}
// XP2 pending 0x28215f0
void c6::CityOperationHandler::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest) {
    throw "TODO: reconstruct 0x28215f0";
}
// XP2 pending 0x28216d0
GameCore::SharedParameters::Instance * c6::CityOperationHandler::EditParameters(GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x28216d0";
}
// XP2 pending 0x28216e0
const GameCore::SharedParameters::Instance * c6::CityOperationHandler::GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const {
    throw "TODO: reconstruct 0x28216e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Build
// XP2 pending 0x2822a90
c6::CityBuildOperation::~CityBuildOperation() {
    throw "TODO: reconstruct 0x2822a90";
}
// XP2 pending 0x28219d0
GameCore::City::Operations::Build * c6::CityBuildOperation::Create() {
    throw "TODO: reconstruct 0x28219d0";
}
// XP2 pending 0x2821a10
c6::CityBuildOperation::CityBuildOperation() {
    throw "TODO: reconstruct 0x2821a10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Build::ClassParameters
// XP2 pending 0x2822a70
c6::BuildParameters::~BuildParameters() {
    throw "TODO: reconstruct 0x2822a70";
}
// XP2 pending 0x270c060
c6::BuildParameters::BuildParameters(GameCore::City::Operations::Build::ClassParameters &&) {
    throw "TODO: reconstruct 0x270c060";
}
// XP2 pending 0x270c0e0
c6::BuildParameters::BuildParameters(const GameCore::City::Operations::Build::ClassParameters &) {
    throw "TODO: reconstruct 0x270c0e0";
}
// XP2 pending 0x2861a80
GameCore::City::Operations::Build::ClassParameters & c6::BuildParameters::operator=(GameCore::City::Operations::Build::ClassParameters &&) {
    throw "TODO: reconstruct 0x2861a80";
}
// XP2 pending 0x2861b50
GameCore::City::Operations::Build::ClassParameters & c6::BuildParameters::operator=(const GameCore::City::Operations::Build::ClassParameters &) {
    throw "TODO: reconstruct 0x2861b50";
}
// XP2 pending 0x28218c0
bool c6::BuildParameters::Write(Data::TypedVariantMap & kParameters) const {
    throw "TODO: reconstruct 0x28218c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Manager
// XP2 pending 0x2822c80
c6::CityOperationManager::~CityOperationManager() {
    throw "TODO: reconstruct 0x2822c80";
}
// XP2 pending 0x2822cb0
c6::CityOperationManager::~CityOperationManager() {
    throw "TODO: reconstruct 0x2822cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::Operation
// XP2 pending 0x1fe4b60
c6::BuildOperation::~BuildOperation() {
    throw "TODO: reconstruct 0x1fe4b60";
}
// XP2 pending 0x2824260
AutoVariableString c6::BuildOperation::toString() const {
    throw "TODO: reconstruct 0x2824260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Operations::XP2::Build
// XP2 pending 0x2824720
c6::CityBuildOperation::~CityBuildOperation() {
    throw "TODO: reconstruct 0x2824720";
}
// XP2 pending 0x2824330
GameCore::City::Operations::XP2::Build * c6::CityBuildOperation::Create() {
    throw "TODO: reconstruct 0x2824330";
}
// XP2 pending 0x28243a0
c6::CityBuildOperation::CityBuildOperation() {
    throw "TODO: reconstruct 0x28243a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Districts
// XP2 pending 0x2ae08f0
c6::PlayerDistrictProduction::~PlayerDistrictProduction() {
    throw "TODO: reconstruct 0x2ae08f0";
}
// XP2 pending 0x2ae1960
int c6::PlayerDistrictProduction::GetDistrictCreationYield(GameCore::YieldTypes & eYield, GameCore::DistrictTypes eDistrict, const GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2ae1960";
}
// XP2 pending 0x2ae22b0
GameCore::CivicTypes c6::PlayerDistrictProduction::FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x2ae22b0";
}
// XP2 pending 0x2ae23c0
GameCore::TechTypes c6::PlayerDistrictProduction::FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const {
    throw "TODO: reconstruct 0x2ae23c0";
}
// XP2 pending 0x2ae2460
GameCore::IDType c6::PlayerDistrictProduction::FindCityConstructing(GameCore::DistrictTypes eDistrict) {
    throw "TODO: reconstruct 0x2ae2460";
}
// XP2 pending 0x2c8f590
RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator c6::PlayerDistrictProduction::Begin() {
    throw "TODO: reconstruct 0x2c8f590";
}
// XP2 pending 0x2c8f5d0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator c6::PlayerDistrictProduction::End() {
    throw "TODO: reconstruct 0x2c8f5d0";
}
// XP2 pending 0x20a11b0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator c6::PlayerDistrictProduction::begin() const {
    throw "TODO: reconstruct 0x20a11b0";
}
// XP2 pending 0x20a11c0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator c6::PlayerDistrictProduction::end() const {
    throw "TODO: reconstruct 0x20a11c0";
}
// XP2 pending 0x2ae21f0
AutoVariableString c6::PlayerDistrictProduction::toString() const {
    throw "TODO: reconstruct 0x2ae21f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Tag::Repository
// XP2 pending 0x290dfa0
c6::TagRepository::~TagRepository() {
    throw "TODO: reconstruct 0x290dfa0";
}
// XP2 pending 0x2d52e00
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypes(c6::TagRepository::TagLookupId tagId) const {
    throw "TODO: reconstruct 0x2d52e00";
}
// XP2 pending 0x2d52f10
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypes(const char * szTagName) const {
    throw "TODO: reconstruct 0x2d52f10";
}
// XP2 pending 0x2d52f80
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypesByKind(c6::TagRepository::TagLookupId tagId, const char * szKindName) const {
    throw "TODO: reconstruct 0x2d52f80";
}
// XP2 pending 0x2d530b0
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTaggedTypesByKind(const char * szTagName, const char * szKindName) const {
    throw "TODO: reconstruct 0x2d530b0";
}
// XP2 pending 0x2d53110
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTypeTags(c6::TagRepository::TypeHash typeHash) const {
    throw "TODO: reconstruct 0x2d53110";
}
// XP2 pending 0x2d53280
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetTypeTags(const char * szTypeName) const {
    throw "TODO: reconstruct 0x2d53280";
}
// XP2 pending 0x2d53350
const char * c6::TagRepository::GetTagName(c6::TagRepository::TagLookupId tagId) const {
    throw "TODO: reconstruct 0x2d53350";
}
// XP2 pending 0x2d53560
std::__1::vector<unsigned int, std::__1::allocator<unsigned int> > c6::TagRepository::GetVocabularyTags(const char * szVocabularyName) const {
    throw "TODO: reconstruct 0x2d53560";
}
// XP2 pending 0x2d53670
const char * c6::TagRepository::GetTagVocabulary(c6::TagRepository::TagLookupId tagId) const {
    throw "TODO: reconstruct 0x2d53670";
}
// XP2 pending 0x2d536f0
const char * c6::TagRepository::GetTagVocabulary(const char * szTagName) const {
    throw "TODO: reconstruct 0x2d536f0";
}
// XP2 pending 0x2d52ec0
std::__1::tuple<std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *>, std::__1::__wrap_iter<const std::__1::tuple<unsigned int, unsigned int> *> > c6::TagRepository::GetTagTypeRange(c6::TagRepository::ContainerIndex tag_index) const {
    throw "TODO: reconstruct 0x2d52ec0";
}
#endif // XP2 scaffold

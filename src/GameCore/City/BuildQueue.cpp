#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/ProductionDiagnostics.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Utilities/Estimates.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Utilities.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/District/Research.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/District/Pillage.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>

namespace GameCore::City {

std::int32_t BuildQueueNode::Type(Simulation::ProductionKind kind) const {
    return item.kind == kind ? item.index : other_types.at(static_cast<std::size_t>(kind));
}

BuildQueueNode::BuildQueueNode(Simulation::ProductionItem target, std::int32_t formation, std::int32_t location)
    : item(target), formation(formation), plot(location) {}

bool BuildQueue::AddFrontOrder(BuildQueueNode node) {
    return AddOrder(node, Simulation::BuildInsertMode::front);
}

} // namespace GameCore::City

namespace GameCore::City::Operations {

BaseHandler::BaseHandler(std::uint32_t key) : BaseHandler() { hash = key; }

} // namespace GameCore::City::Operations

namespace Simulation {

void BuildParameters::SetType(ProductionKind kind, std::int32_t id) {
    if (item.kind == kind) item.index = id;
    else other_types.at(static_cast<std::size_t>(kind)) = id;
}

// Linux XP2 RVA 0x2822960
void BuildParameters::SetBuildingType(std::int32_t id) { SetType(ProductionKind::building, id); }

// Linux XP2 RVA 0x2822970
void BuildParameters::SetUnitType(std::int32_t id) { SetType(ProductionKind::unit, id); }

// Linux XP2 RVA 0x2822990
void BuildParameters::SetDistrictType(std::int32_t id) { SetType(ProductionKind::district, id); }

// Linux XP2 RVA 0x28229a0
void BuildParameters::SetProjectType(std::int32_t id) { SetType(ProductionKind::project, id); }

// Linux XP2 RVA 0x2822980
void BuildParameters::SetMilitaryFormationType(std::int32_t id) { formation = id; }

// Linux XP2 RVA 0x2822950
void BuildParameters::SetModifiers(std::uint32_t value) { modifiers = value; }

// Linux XP2 RVA 0x1fe57c0
void BuildParameters::SetLocation(PlotCoord location, const GameCore::Map::IInstance& map) {
    raw_location = location;
    const auto* p = location.IsValid() ? map.GetPlot(location) : nullptr;
    plot = p ? p->index : -1;
}

CoastalBuildingCost::CoastalBuildingCost(const BuildingTerrain& terrain, WorkerCityID city, std::int32_t& count)
    : terrain(terrain), city(city), count(count) {}

} // namespace Simulation

namespace GameCore::City {

// Linux XP2 RVA 0x2863580
Buildings Buildings::Construct() noexcept { return {}; }

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae03e0
Districts Districts::Construct(Instance* player) {
    Districts result{};
    result.owner = player;
    return result;
}

} // namespace GameCore::Player

namespace Simulation {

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

}

namespace GameCore::City {

// Linux XP2 RVA 0x284d210
std::string BuildQueueNode::toString(const TypeName& name) const {
    Simulation::BuildParameters parameters;
    static_cast<BuildQueueNode&>(parameters) = *this;
    const auto details = parameters.toString(name);
    return "production type: " + std::to_string(static_cast<std::int32_t>(item.kind)) +
        ", flags: " + std::to_string(flags) + details;
}

} // namespace GameCore::City

namespace Simulation {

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

bool HasOrdinaryFront(const GameCore::City::BuildQueue& queue) noexcept {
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
    std::int32_t value, const ProductionRules& rules, const GameCore::City::BuildQueue& queue) {
    if (rules.prerequisite_district == -1) {
        return value;
    }
    return Multiply(value, queue.GetTotalDistrictBuildingModifier(rules.prerequisite_district));
}

Wonders::Construction* WonderFor(const GameCore::City::BuildQueue& queue, std::int32_t index) {
    const auto* production = queue.effects.buildings;
    if (!production || !production->wonders || static_cast<std::size_t>(index) >= production->definitions.size() ||
        !production->definitions[index].rules.wonder) return nullptr;
    return production->wonders;
}

ProductionRules BuildingModifiers(const GameCore::City::BuildQueue& queue, std::int32_t index, ProductionRules rules) {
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
std::int32_t BuildingProgressMultiplier(const ProductionRules& rules, const GameCore::City::BuildQueue& queue,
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

std::span<const std::int32_t> CompletionRates(const BuildingCompletion& completion) {
    return completion.completion_yields ? std::span{completion.completion_yields->buildings} : completion.yield_percent;
}

template <typename Completion>
std::int32_t CompletionPercent(const Completion& completion, std::int32_t yield) {
    return completion.yield_percent[yield];
}

std::int32_t CompletionPercent(const BuildingCompletion& completion, std::int32_t yield) {
    return completion.GetYieldPerBuildingComplete(yield);
}

template <typename Completion>
void GrantCompletionYields(std::int32_t definition_cost, const Completion& completion,
                           std::size_t count, auto percentage) {
    for (std::size_t yield = 0; yield < count; ++yield) {
        const auto percent = percentage(static_cast<std::int32_t>(yield));
        if (percent > 0) {
            if (!completion.grant_yield) throw std::invalid_argument("missing completion yield sink");
            // The integer speed adjustment discards fractions before ScaleByPercentage.
            const auto cost = completion.economic.AdjustForGameSpeed(FromWhole(definition_cost)) >> 8;
            const auto scaled = std::int64_t{FromWhole(cost)} * FromWhole(percent) / FromWhole(100);
            completion.grant_yield(static_cast<std::int32_t>(yield), static_cast<std::int32_t>(scaled));
        }
    }
}

template <typename Completion>
void GrantCompletionYields(std::int32_t definition_cost, const Completion& completion) {
    GrantCompletionYields(definition_cost, completion, CompletionRates(completion).size(),
                          [&](int yield) { return CompletionPercent(completion, yield); });
}

GameCore::Player::Resources& UnitResources(const UnitTraining& training) {
    if (!training.resources) throw std::invalid_argument("unit start cost requires resources");
    return *training.resources;
}

void ChargeForUnit(const GameCore::City::BuildQueue& queue, std::int32_t index, std::int32_t formation) {
    const auto* training = queue.effects.units;
    if (!training || !training->major || queue.CanIgnoreStrategicResourceRequirements() ||
        static_cast<std::size_t>(index) >= training->definitions.size()) return;
    const auto resource = training->definitions[index].strategic_resource;
    if (resource < 0) return;
    auto& resources = UnitResources(*training);
    const auto amount = queue.GetUnitResourceCost(index, formation);
    const auto delta = Simulation::Subtract(0, amount);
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
    const Wonders::Construction* wonder) {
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

void ValidateFront(const GameCore::City::BuildQueue& queue, const ProductionRules& rules,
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x284cc90
void BuildQueue::Reset(Simulation::ProductionCatalogSizes sizes) {
    buildings_q8.assign(sizes.buildings, 0);
    construction_plots.assign(sizes.buildings, -1);
    units_q8.assign(sizes.units, 0);
    districts_q8.assign(sizes.districts, 0);
    projects_q8.assign(sizes.projects, 0);
    zoning_plots.assign(sizes.districts, -1);
    building_multipliers_q8.assign(sizes.buildings, Simulation::one);
    // The combined unit row holds production, extra copies and formation discount.
    unit_modifiers.assign(sizes.units, {});
    district_multipliers_q8.assign(sizes.districts, Simulation::one);
    project_multipliers_q8.assign(sizes.projects, Simulation::one);
    valid_district_features.clear();
    valid_wonder_features.assign(sizes.features, false);
    entries.clear();
    overflow_q8 = salvage_q8 = 0;
    wonder_q8 = river_wonder_q8 = river_district_q8 = Simulation::one;
    building_q8 = non_wonder_q8 = city_unit_q8 = district_q8 = Simulation::one;
    adjacent_city_river_building_q8 = adjacent_city_river_district_q8 = Simulation::one;
    district_feature_multipliers_q8.assign(sizes.features, Simulation::one);
    wonder_feature_multipliers_q8.assign(sizes.features, Simulation::one);
    previous_type_hash = 0;
    pending_front = ignore_strategic_resources = false;
    strategic_resource_modifier_q8 = 0;
    district_building_modifiers.clear();
}

// Linux XP2 RVA 0x284d8a0
void BuildQueue::Initialize(Instance& city, Simulation::PurchaseYield yield, Simulation::ProductionCatalogSizes sizes) {
    parent = &city;
    production_yield = yield;
    Reset(sizes);
}

// Linux XP2 RVA 0x285f450
const Instance& BuildQueue::GetCity() const {
    if (!parent) throw std::logic_error("Build queue requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x285f510
Instance& BuildQueue::EditCity() {
    if (!parent) throw std::logic_error("Build queue requires a parent city");
    return *parent;
}

// Linux XP2 RVA 0x284de90
void BuildQueue::DoFoundCity() {}

// Linux XP2 RVA 0x28606e0
Simulation::ProductionKind BuildQueueNode::GetOrderType() const noexcept {
    return item.kind;
}

// Linux XP2 RVA 0x284ddd0
void BuildQueue::CopyFromOperationNode(BuildQueueNode& node, const GameCore::City::Operations::Operation& operation) {
    const auto* parameters = Simulation::CityBuildOperation::GetParameters(operation);
    if (!parameters) throw std::invalid_argument("missing build parameters");
    // Operation subtype is represented by the active kind in our decoded block.
    const auto flags = node.flags;
    node = *parameters;
    node.flags = flags;
}

// Linux XP2 RVA 0x270bb80
std::int32_t BuildQueueNode::GetDistrictType() const noexcept {
    return Type(Simulation::ProductionKind::district);
}

// Linux XP2 RVA 0x2424f00
std::int32_t BuildQueueNode::GetProjectType() const noexcept {
    return Type(Simulation::ProductionKind::project);
}

} // namespace GameCore::City

namespace Simulation {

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

DistrictWork* DistrictAt(const GameCore::City::Districts& work, std::int32_t plot) {
    const auto* tile = work.world.map.GetPlot(plot);
    return tile ? work.EditDistrictAt(tile->location) : nullptr;
}

ProductionRules DistrictModifiers(const GameCore::City::BuildQueue& queue, std::int32_t index, ProductionRules rules,
                                  std::int32_t force_plot = -1) {
    if (queue.effects.districts) {
        rules.multiplier_q8 = queue.GetDistrictProductionMultiplier(index);
        rules.river_q8 = queue.IsZoningPlotRiver(index) ? queue.river_district_q8 : one;
        rules.natural_wonder_q8 = queue.IsZoningPlotValidAdjacentNaturalWonder(index);
        rules.adjacent_city_river_q8 = queue.GetAdjacentCityRiverDistrictProductionMultiplierCalculated(index, force_plot);
    }
    return rules;
}

std::int32_t OrderCost(const GameCore::City::BuildQueue& queue, ProductionItem item, const ProductionRules& rules,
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

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae12f0
std::int32_t Districts::GetCost(std::int32_t index) const {
    return costs.at(index);
}

// Linux XP2 RVA 0x2ae1310
std::int32_t Districts::RecomputeCost(std::int32_t index) {
    if (!Simulation::Valid(definitions, index)) throw std::out_of_range("district definition");
    const auto& def = definitions[index];
    auto cost = def.cost;
    const Simulation::Score::Player stats{.zoning = this};
    if (def.model >= 0 && def.model <= 5) {
        auto inputs = scaling;
        if (owner && def.model >= 1 && def.model <= 4) {
            const auto* techs = owner->GetTechs();
            const auto* culture = owner->GetCulture();
            if (const auto* rules = Simulation::DistrictTechRules(*owner); techs && rules)
                inputs.tech_percent = techs->GetPercentCompleteAllTechs(*rules);
            if (const auto* rules = Simulation::DistrictCivicRules(*owner); culture && rules)
                inputs.civic_percent = culture->GetPercentCompleteAllCivics(*rules);
        }
        std::int32_t count;
        if (def.model == 1) count = std::max(inputs.tech_percent, inputs.civic_percent);
        else if (def.model == 3) count = city_count;
        else count = district_count ? district_count(index) : stats.GetNumDistrictsOfType(index, true, true, true);
        if (def.model == 4 || def.model == 5) {
            const auto average = average_constructable_q8 ? average_constructable_q8()
                                                          : stats.GetAverageNumConstructableDistricts();
            const auto value = Simulation::AsFloat(average);
            const auto n = static_cast<float>(count);
            if (def.model == 4) {
                count = value >= n ? 0 : Simulation::Truncate(static_cast<float>(Simulation::Product(count, 100)) - value * 100.0f);
            } else {
                count = (average >> 8) > 0 && value >= n ? Simulation::Truncate(value * 100.0f - n * 100.0f) : 0;
            }
        }
        cost = inputs.ComputeCostEscalation(def.model, cost, def.parameter, count);
    }
    auto rate = era_rate;
    if (!rate && owner && owner->game && owner->GetEra() != -1)
        rate = Simulation::Initialization::Initializer::GetDistrictProductionRate(owner->game->config);
    const auto multiplier = rate ? Simulation::PercentRatio(Simulation::Subtract(100, *rate)) : Simulation::one;
    const auto adjusted = Simulation::FromWhole(Simulation::AdjustWholeForGameSpeed(scaling.economic, cost));
    return costs.at(index) = std::max(1, Simulation::Multiply(adjusted, multiplier) >> 8);
}

// Linux XP2 RVA 0x2ae1e10
std::int32_t Districts::GetDistrictCreationUnit(std::int32_t index) const {
    for (const auto& row : creation_units) {
        if (row.MatchesCreation(index)) return ResolveCreationUnit(row.unit);
    }
    return -1;
}

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x285f7b0
std::int32_t DistrictWork::GetCost() const noexcept {
    return cost;
}

// Linux XP2 RVA 0x28606f0
void DistrictWork::SetCost(std::int32_t amount) noexcept {
    cost = amount;
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x2885980
bool Districts::IsPillaged(const Simulation::DistrictWork* district) const noexcept {
    return district && district->IsPillaged();
}

// Linux XP2 RVA 0x2885990
bool Districts::AreAllPillaged(std::int32_t index) const {
    bool found = false;
    for (const auto* district : districts) {
        if (!district || district->state.type != index) continue;
        if (!district->state.pillaged) return false;
        found = true;
    }
    return found;
}

// Linux XP2 RVA 0x2886000
bool Districts::IsContaminated(const Simulation::DistrictWork* district) const {
    if (!district) return false;
    return fallout_turns ? fallout_turns(district->plot) > 0 : district->combat && district->combat->contaminated;
}

// Linux XP2 RVA 0x2885f70
bool Districts::IsContaminated(std::int32_t index) const {
    if (!Simulation::Valid(player.definitions, index)) return false;
    for (const auto* district : districts) {
        if (district && district->state.type == index && IsContaminated(district)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2855510
std::int32_t BuildQueue::GetDistrictProductionCost(std::int32_t index, std::int32_t feature) const {
    const auto& work = *effects.districts;
    if (auto* district = work.GetDistrict(index); district && district->GetCost() > 0)
        return district->GetCost();
    if (!Simulation::Valid(work.player.definitions, index)) return -1;
    auto cost = work.player.GetCost(index);
    if (feature != -1 && work.has_feature_removal && !work.has_feature_removal(feature) && work.builder_cost)
        cost = Simulation::Add(cost, work.builder_cost() / 2);
    return cost;
}

// Linux XP2 RVA 0x2854a60
void BuildQueue::SetDistrictPercentComplete(std::int32_t index, std::int32_t percent) {
    auto& work = *effects.districts;
    if (!Simulation::Valid(work.player.definitions, index)) return;
    auto* district = work.GetDistrict(index);
    SetDistrictPercentComplete(index, district ? district->GetCost() : work.player.GetCost(index), percent);
}

// Linux XP2 RVA 0x2855940
std::int32_t BuildQueue::GetZoningPlot(std::int32_t index) const noexcept {
    return Simulation::Valid(zoning_plots, index) ? zoning_plots[index] : -1;
}

// Linux XP2 RVA 0x28587e0
void BuildQueue::SetZoningPlot(std::int32_t index, std::int32_t plot) noexcept {
    if (Simulation::Valid(zoning_plots, index)) zoning_plots[index] = static_cast<std::int16_t>(plot);
}

// Linux XP2 RVA 0x2857740
bool BuildQueue::HasDistrictBeenPlaced(std::int32_t index) const noexcept {
    return GetZoningPlot(index) >= 0;
}

// Linux XP2 RVA 0x285b610
std::int32_t BuildQueue::GetDistrictConstructionPlot(std::int32_t index) const {
    return Simulation::Valid(effects.districts->player.definitions, index) ? GetZoningPlot(index) : -1;
}

// Linux XP2 RVA 0x285f640
std::int32_t BuildQueue::GetDistrictProductionMultiplier(std::int32_t index) const {
    return district_multipliers_q8.at(index);
}

// Linux XP2 RVA 0x28532c0
bool BuildQueue::IsZoningPlotRiver(std::int32_t index) const {
    const auto& world = effects.districts->world;
    const auto plot = GetZoningPlot(index);
    return world.map.GetPlot(plot) && world.plots.at(plot).river;
}

// Linux XP2 RVA 0x285e7d0
void BuildQueue::ApplyZoningFeatureMultiplier(const GameCore::Map::IInstance::Plot& plot, std::int32_t& result_q8) const {
    const auto feature = effects.districts->world.plots.at(plot.index).feature;
    if (feature == -1) return;
    const auto multiplier = district_feature_multipliers_q8.at(feature);
    if (multiplier > Simulation::one) result_q8 = Simulation::Multiply(result_q8, multiplier);
}

// Linux XP2 RVA 0x2853330
std::int32_t BuildQueue::IsZoningPlotValidAdjacentNaturalWonder(std::int32_t index) const {
    if (!Simulation::Valid(zoning_plots, index)) return 0;
    const auto& work = *effects.districts;
    const auto& map = work.world.map;
    const auto* plot = map.GetPlot(GetZoningPlot(index));
    if (!plot) return Simulation::one;
    auto result = Simulation::one;
    map.IterateNeighbors(plot->location.x, plot->location.y, 1, [&](const GameCore::Map::IInstance::Plot* neighbor) {
        ApplyZoningFeatureMultiplier(*neighbor, result);
    });
    return result;
}

// Linux XP2 RVA 0x285f940
std::int32_t BuildQueue::GetAdjacentCityRiverDistrictProductionMultiplier() const {
    return adjacent_city_river_district_q8;
}

// Linux XP2 RVA 0x2853480
std::int32_t BuildQueue::GetAdjacentCityRiverDistrictProductionMultiplierCalculated(
    std::int32_t index, std::int32_t fallback_plot) const {
    const auto multiplier = GetAdjacentCityRiverDistrictProductionMultiplier();
    if (multiplier <= Simulation::one) return Simulation::one;
    const auto& work = *effects.districts;
    const auto& map = work.world.map;
    auto* plot = map.GetPlot(GetZoningPlot(index));
    if (!plot) plot = map.GetPlot(fallback_plot);
    if (!plot || !map.GetPlot(work.center) || map.GetPlotDistance(work.center, plot->index) != 1) return Simulation::one;
    const auto direction = map.GetDirectionToPlot(work.center, plot->index);
    return work.river_crossing && work.river_crossing(direction) ? multiplier : Simulation::one;
}

// Linux XP2 RVA 0x285cd30
std::int32_t BuildQueue::GetRequiredDistrict(std::int32_t building) const {
    const auto* work = effects.buildings;
    if (!work || !Simulation::Valid(work->definitions, building)) return -1;
    return work->definitions[building].rules.prerequisite_district;
}

} // namespace GameCore::City

namespace Simulation {

namespace {
void remove_building_order(GameCore::City::BuildQueue& queue, std::int32_t index) {
    const auto* completion = queue.effects.buildings->definitions[index].completion;
    const BuildingWork empty{};
    queue.JustRemoveBuilding(index, completion && completion->work ? *completion->work : empty);
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x284d820
void BuildQueue::RemoveAllIncompleteBuildings() {
    if (!effects.buildings) {
        const Simulation::BuildingWork empty{};
        for (std::int32_t i = 0; Simulation::Valid(buildings_q8, i); ++i) JustRemoveBuilding(i, empty);
        return;
    }
    for (std::int32_t i = 0; Simulation::Valid(effects.buildings->definitions, i); ++i)
        Simulation::remove_building_order(*this, i);
}

// Linux XP2 RVA 0x285c490
void BuildQueue::RemoveDistrictDependentBuildings(std::int32_t district) {
    if (!effects.buildings) return;
    for (std::int32_t i = 0; Simulation::Valid(effects.buildings->definitions, i); ++i) {
        const auto prerequisite = GetRequiredDistrict(i);
        if (prerequisite != -1 && prerequisite == district) Simulation::remove_building_order(*this, i);
    }
}

// Linux XP2 RVA 0x285c510
void BuildQueue::RemoveDistrictBuildings(const Simulation::DistrictWork* district) {
    if (!district || !effects.buildings) return;
    const auto plot = district->plot;
    if (plot < 0) return;
    for (std::int32_t i = 0; Simulation::Valid(effects.buildings->definitions, i); ++i)
        if (GetConstructionPlot(i) == plot) Simulation::remove_building_order(*this, i);
}

// Linux XP2 RVA 0x285e930
bool BuildQueue::MatchesDistrictRepair(std::int32_t type, const Simulation::DistrictWork* excluded,
    const Simulation::DistrictWork& candidate) {
    return &candidate != excluded && candidate.GetType() == type && candidate.IsPillaged();
}

// Linux XP2 RVA 0x285c5b0
void BuildQueue::RemoveDistrictProgress(const Simulation::DistrictWork* district) {
    if (!district || district->plot < 0) return;
    const auto index = district->state.type;
    if (GetZoningPlot(index) != district->plot) return;
    auto& work = *effects.districts;
    for (const auto* other : work.districts) {
        if (other && MatchesDistrictRepair(index, district, *other)) {
            SetDistrictPercentComplete(index, Simulation::Subtract(100, PillageRepairPercent()));
            SetZoningPlot(index, other->plot);
            return;
        }
    }
    districts_q8.at(index) = 0;
    SetZoningPlot(index, -1);
}

// Linux XP2 RVA 0x285cd70
std::int32_t BuildQueue::OnDistrictPillagedStateChanged(const Simulation::DistrictWork* district) {
    if (!district) return 0;
    if (!district->IsPillaged()) {
        RemoveDistrictProgress(district);
        return 100;
    }
    const auto index = district->state.type;
    const auto percent = Simulation::Subtract(100, PillageRepairPercent());
    if (GetZoningPlot(index) == -1) {
        SetDistrictPercentComplete(index, percent);
        SetZoningPlot(index, district->plot);
    }
    return percent;
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae22b0
std::int32_t Districts::FindDistrictUnlockModifiedCivic(std::int32_t district) const {
    for (const auto& [type, unlock] : unlock_civics)
        if (type == district) return unlock;
    return -1;
}

// Linux XP2 RVA 0x2ae23c0
std::int32_t Districts::FindDistrictUnlockModifiedTech(std::int32_t district) const {
    for (const auto& [type, unlock] : unlock_techs)
        if (type == district) return unlock;
    return -1;
}

// Linux XP2 RVA 0x2ae2620
bool Districts::CanEverZone(std::int32_t index) const {
    return Simulation::Valid(definitions, index) && (build_districts.empty() ||
        (Simulation::Valid(build_districts, index) && build_districts[index] == index));
}

// Linux XP2 RVA 0x2ae2690
bool Districts::HaveTechToZone(std::int32_t index, std::int32_t* missing) const {
    if (!Simulation::Valid(definitions, index)) return true;
    const auto technology = definitions[index].technology;
    if (technology == -1) return true;
    const auto& player = GetPlayer();
    const auto* techs = player.GetTechs();
    const auto* rules = Simulation::DistrictTechRules(player);
    if ((techs && rules && techs->HasTech(*rules, technology)) ||
        HasDistrictUnlockModifiedTech(index))
        return true;
    if (missing) *missing = technology;
    return false;
}

// Linux XP2 RVA 0x2ae2720
bool Districts::HaveCivicToZone(std::int32_t index, std::int32_t* missing) const {
    if (!Simulation::Valid(definitions, index)) return true;
    const auto civic = definitions[index].civic;
    if (civic == -1) return true;
    const auto& player = GetPlayer();
    const auto* culture = player.GetCulture();
    const auto* rules = Simulation::DistrictCivicRules(player);
    if ((culture && rules && culture->HasCivic(*rules, civic)) ||
        HasDistrictUnlockModifiedCivic(index))
        return true;
    if (missing) *missing = civic;
    return false;
}

// Both prerequisite queries run even on failure.
// Linux XP2 RVA 0x2ae27b0
bool Districts::HaveTechAndCivicToZone(std::int32_t index, Simulation::ProductionDiagnostics* diagnostics) const {
    std::int32_t missing = -1;
    const bool tech = HaveTechToZone(index, &missing);
    if (!tech) Simulation::Reject(diagnostics, "LOC_DISTRICT_REPAIR_MISSING_PREREQ_TECH", {missing});
    const bool civic = HaveCivicToZone(index, &missing);
    if (!civic) Simulation::Reject(diagnostics, "LOC_DISTRICT_REPAIR_MISSING_PREREQ_CIVIC", {missing});
    return tech && civic;
}

// Linux XP2 RVA 0x2a5a6a0
bool Districts::IsCityProductionBanned(std::int32_t district) const {
    return std::ranges::find(banned_districts, district) != banned_districts.end();
}

// Linux XP2 RVA 0x20a11b0
Districts::List::const_iterator Districts::begin() const {
    return districts.begin();
}

// Linux XP2 RVA 0x20a11c0
Districts::List::const_iterator Districts::end() const {
    return districts.end();
}

// Linux XP2 RVA 0x2c8f590
Districts::List::iterator Districts::Begin() {
    return districts.begin();
}

// Linux XP2 RVA 0x2c8f5d0
Districts::List::iterator Districts::End() {
    return districts.end();
}

// Linux XP2 RVA 0x2ae2460
std::uint32_t Districts::FindCityConstructing(std::int32_t type) {
    for (const auto& [id, district] : districts) {
        if (district && district->GetType() == type && !district->IsComplete()) return district->GetCityID();
    }
    return UINT32_MAX;
}

} // namespace GameCore::Player

namespace GameCore::City {

// Linux XP2 RVA 0x2429840
std::uint32_t Districts::size() const {
    return static_cast<std::uint32_t>(sites ? sites->city.GetDistricts().GetList().size() : districts.size());
}

// Bound cities resolve each ID against the live player slots. Isolated
// production contexts supply the district pointers in city order.
const Simulation::DistrictWork* Districts::GetDistrictByIndex(std::uint32_t index) const {
    if (sites) return sites->city.GetDistricts().GetDistrictByIndex(index);
    return index < districts.size() ? districts[index] : nullptr;
}

Simulation::DistrictWork* Districts::EditDistrictByIndex(std::uint32_t index) {
    if (sites) return sites->city.districts.EditDistrictByIndex(index);
    return index < districts.size() ? districts[index] : nullptr;
}

// Linux XP2 RVA 0x28869f0
Districts::Match Districts::GetMatchContaminated() const {
    // Linux XP2 RVA 0x2886c50
    return [this](const Simulation::DistrictWork* district) { return IsContaminated(district); };
}

// Linux XP2 RVA 0x2886a20
Districts::Match Districts::GetMatchOccupiedByEnemy() const {
    // Linux XP2 RVA 0x2886d30
    return [this](const Simulation::DistrictWork* district) { return IsOccupiedByEnemy(district); };
}

// Linux XP2 RVA 0x2886660
const Simulation::DistrictWork* Districts::GetNext(std::int32_t type, std::uint32_t ordinal) const {
    for (std::uint32_t i = 0; i < size(); ++i) {
        const auto* district = GetDistrictByIndex(i);
        if (!district || district->GetType() != type) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28864a0
const Simulation::DistrictWork* Districts::GetNext(Match match, std::uint32_t ordinal) const {
    for (std::uint32_t i = 0; i < size(); ++i) {
        const auto* district = GetDistrictByIndex(i);
        if (!district || !match(district)) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28868f0
Simulation::DistrictWork* Districts::EditNext(std::int32_t type, std::uint32_t ordinal) {
    for (std::uint32_t i = 0; i < size(); ++i) {
        auto* district = EditDistrictByIndex(i);
        if (!district || district->GetType() != type) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28869c0
Districts::Match Districts::GetMatchPillaged() const {
    // Linux XP2 RVA 0x2886b70
    return [this](const Simulation::DistrictWork* district) { return IsPillaged(district); };
}

// Linux XP2 RVA 0x2886730
Simulation::DistrictWork* Districts::EditNext(Match match, std::uint32_t ordinal) {
    for (std::uint32_t i = 0; i < size(); ++i) {
        auto* district = EditDistrictByIndex(i);
        if (!district || !match(district)) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2886800
Simulation::DistrictWork* Districts::EditNext(std::int32_t type, Match match, std::uint32_t ordinal) {
    return EditNext([&](const Simulation::DistrictWork* district) {
        return district->GetType() == type && match(district);
    }, ordinal);
}

// Linux XP2 RVA 0x2886570
const Simulation::DistrictWork* Districts::GetNext(std::int32_t type, Match match, std::uint32_t ordinal) const {
    for (std::uint32_t i = 0; i < size(); ++i) {
        const auto* district = GetDistrictByIndex(i);
        if (!district || district->GetType() != type || !match(district)) continue;
        if (ordinal == 0) return district;
        --ordinal;
    }
    return nullptr;
}

// Linux XP2 RVA 0x28577e0
bool BuildQueue::CanZone(std::int32_t index, std::int32_t plot, bool preview,
    Simulation::ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death || !effects.districts) return false;
    const auto& work = *effects.districts;
    const auto& player = work.player;
    index = player.GetDistrictIndex(index);
    if (!Simulation::Valid(player.definitions, index) || !player.HaveTechAndCivicToZone(index, diagnostics) ||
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
    if (flooded) return Simulation::Reject(diagnostics, "LOC_DISTRICT_REPAIR_LOCATION_FLOODED");
    if (contaminated) {
        if (!diagnostics) return false;
        const auto* first = work.GetDistrict(index);
        if (!first) return false;
        if (work.fallout_turns)
            return Simulation::Reject(diagnostics, "LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED", {work.fallout_turns(first->plot)});
        return Simulation::Reject(diagnostics, "LOC_DISTRICT_REPAIR_LOCATION_CONTAMINATED");
    }
    if (work.IsOccupiedByEnemy(index))
        return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_IS_OCCUPIED");
    if (!repair && def.requires_population && work.population_allows_district &&
        !work.population_allows_district() && !current) {
        if (diagnostics && work.sites) {
            const auto count = Simulation::Subtract(work.GetNumDistricts(true, false, true, false, false), work.GetExtraDistricts());
            const auto required = static_cast<std::int32_t>(std::int64_t{count} * work.sites->world.population_per + 1);
            return Simulation::Reject(diagnostics, "LOC_DISTRICT_ZONE_POPULATION_TOO_LOW_SHORT", {required});
        }
        return Simulation::Reject(diagnostics, "LOC_DISTRICT_ZONE_POPULATION_TOO_LOW_SHORT");
    }
    if (work.can_zone && !work.can_zone(index, plot)) return false;
    if (plot < 0) {
        if (HasDistrictBeenPlaced(index)) return true;
        if (work.sites ? work.sites->Allows(index, plot, diagnostics) : bool(work.can_zone)) return true;
        return Simulation::Reject(diagnostics, "LOC_DISTRICT_ZONE_NO_SUITABLE_LOCATION");
    }
    if (repair && repair->plot == plot) return true;
    if (!work.world.map.GetPlot(plot)) return false;
    if (work.sites && !diagnostics) return work.sites->Allows(index, plot);
    const auto conditions = work.sites ? work.sites->Probe(index, plot, true)
        : (work.placement ? work.placement(index, plot) : Simulation::DistrictPlacement{});
    if (!conditions.allowed || !diagnostics) return conditions.allowed;

    const auto& tile = work.world.plots.at(plot);
    const auto feature = conditions.without_feature_removal ? -1 : tile.feature;
    const auto warning = [&](const char* key, std::int32_t id) {
        if (id != -1) diagnostics->AddString(Simulation::ProductionDiagnostics::warning, {key, {id}});
    };
    warning("LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE", feature);
    if (!conditions.without_harvest) warning("LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE", tile.resource);
    warning("LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT", tile.improvement);
    const auto with_feature = GetDistrictProductionCost(index, feature);
    const auto extra = Simulation::Subtract(with_feature, GetDistrictProductionCost(index));
    if (extra > 0) {
        const auto turns = [&](std::int32_t removal) {
            const auto yield = work.production_yield_q8 ? work.production_yield_q8() : 0;
            return GetTurnsLeft({Simulation::ProductionKind::district, index}, {}, yield, 0, removal);
        };
        const auto with_removal = turns(feature);
        const auto delta = Simulation::Subtract(with_removal, turns(-1));
        diagnostics->AddString(Simulation::ProductionDiagnostics::warning,
            {"LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION", {delta, extra}});
    }
    return true;
}

// Linux XP2 RVA 0x2885930
bool Districts::IsComplete(const Simulation::DistrictWork* district) const {
    return district && district->IsComplete();
}

// Linux XP2 RVA 0x2857170
bool BuildQueue::CanZoneFront(std::int32_t index, std::int32_t plot,
    Simulation::ZoningResults* results, Simulation::ZoningOptions options) const {
    if (effects.delayed_death || !effects.districts) return false;
    Simulation::ZoningResults scratch;
    auto& out = results ? *results : scratch;
    const auto reject = [&] {
        out.blocked = true;
        return false;
    };
    const auto& work = *effects.districts;
    const auto& player = work.player;
    index = player.GetDistrictIndex(index);
    if (!Simulation::Valid(player.definitions, index) || player.definitions[index].internal) return reject();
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
                    for (const auto& unit : units.GetUnits(current->GetLocation(work.world.map))) {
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

} // namespace GameCore::City

namespace Simulation {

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

}

namespace GameCore::City {

// Linux XP2 RVA 0x285c270
bool BuildQueue::RemoveBuilding(std::int32_t index) {
    const auto* catalog = effects.buildings;
    if (!catalog || !Simulation::Valid(catalog->definitions, index)) return false;
    const auto* completion = catalog->definitions[index].completion;
    if (!completion || !completion->work || !JustRemoveBuilding(index, *completion->work)) return false;
    DoNewFrontCheck();
    return true;
}

} // namespace GameCore::City

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae2660
std::int32_t Districts::GetBuildDistrict(std::int32_t type) const {
    const auto index = GetDistrictIndex(type);
    if (index < 0 || build_districts.empty()) return index;
    return Simulation::Valid(build_districts, index) ? build_districts[index] : -1;
}

} // namespace GameCore::Player

namespace Simulation {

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

// Linux XP2 RVA 0x2dee1e0
void BuildingTerrain::EnumerateCityCoastalLowlands(WorkerCityID city,
    const std::function<void(PlotCoord)>& visit) const {
    if (!world.FindCity(city.owner, city.id)) return;
    for (const auto& lowland : manager.GetCoastalLowlands().GetList()) {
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
        int(terrain.manager.GetCoastalLowlandType(plot->index)) != -1 && !terrain.manager.IsSubmerged(plot->index)) found = true;
}

namespace {
std::int32_t BuildBuilding(const BuildingProduction& production, std::int32_t index) {
    if (production.player) return production.player->GetBuildBuilding(index);
    return production.build_building ? production.build_building(index) : index;
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x284e410
bool BuildQueue::CanConstruct(std::int32_t index, Simulation::ConstructionResults& result, bool queued,
    Simulation::ConstructionOptions options) const {
    result = {};
    if (effects.delayed_death) return false;
    const auto block = [&] { result.blocked = true; return false; };
    if (!effects.buildings) return block();
    const auto& production = *effects.buildings;
    const auto* player = production.player;
    if (options.use_replacement) index = Simulation::BuildBuilding(production, index);
    if (!Simulation::Valid(production.definitions, index)) return block();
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
    const Simulation::Initialization::GrantPlayer* owner = nullptr;
    if (city && game) {
        const auto& players = game->grants.players;
        if (auto it = players.find(city->key.owner); it != players.end()) owner = &it->second;
    }
    if (!options.ignore_tech && def.technology != -1) {
        const bool known = owner && game && game->grants.techs.GetTechNode(def.technology)
            ? owner->techs.HasTech(game->grants.techs, def.technology)
            : production.has_tech && production.has_tech(def.technology);
        if (!known) result.technology = def.technology;
    }
    if (!options.ignore_civic && def.civic != -1) {
        const bool known = owner && game && game->grants.civics.GetCivicNode(def.civic)
            ? owner->culture.HasCivic(game->grants.civics, def.civic)
            : production.has_civic && production.has_civic(def.civic);
        if (!known) result.civic = def.civic;
    }

    const auto& buildings = def.completion->buildings;
    const auto& work = *def.completion->work;
    const auto* districts = effects.districts;
    const auto* climate = sites && sites->world.climate ? sites->world.climate : production.climate;
    const auto* world = sites ? &sites->world.builder.yields : districts ? &districts->world :
        climate ? climate->map : nullptr;
    const auto flooded = [&](auto plot) {
        if (production.flooded) return production.flooded(plot);
        if (world && climate) return climate->GetTerrain().IsFlooded(plot);
        return districts && districts->flooded && districts->flooded(plot);
    };
    const auto resolve = [&](auto type) { return type == -1 ? -1 : Simulation::BuildBuilding(production, type); };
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
        if (!Simulation::Valid(production.definitions, other) ||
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
            auto* record = Simulation::DistrictAt(*districts, location);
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
            const auto* live = registry ? GameCore::Game::Stats::Get(*registry) : nullptr;
            const auto* records = live ? &live->buildings : def.completion->stats;
            if (records) total = records->GetNumBuildings(index);
        }
        if (!count && !global && player) total = player->GetNumBuildings(index);
        for (const auto* other : cities) {
            if (other && other != this && (other->GetCurrentProductionBuilding() == index ||
                (global && other->GetConstructionPlot(index) != -1))) total = Simulation::Add(total, 1);
        }
        return total >= limit;
    };
    if (at_limit(false, def.max_player, production.player_count) ||
        at_limit(true, def.max_world, production.world_count)) return block();
    for (auto other : work.exclusive) {
        if (buildings.HasBuilding(resolve(other))) return block();
    }
    const auto plot = GetConstructionPlot(index);
    if (plot != -1 && HasProductionProgress({Simulation::ProductionKind::building, index})) {
        for (auto type : def.prerequisites) {
            const auto other = resolve(type);
            if (other != -1 && buildings.HasBuilding(other) && buildings.IsPillaged(other)) {
                result.prerequisites[0] = other;
                result.missing_building = true;
                return false;
            }
        }
        const auto* instance = districts ? Simulation::DistrictAt(*districts, plot) : nullptr;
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
        if (!owner || !Simulation::Valid(game->grants.policies.governments, owner->policies.current)) return block();
        const auto tier = game->grants.policies.governments[owner->policies.current].tier;
        if (!Simulation::Valid(production.government_tier_sorting, tier) ||
            production.government_tier_sorting[tier] < *def.government_tier_sorting) return block();
    }
    if (def.blocks_coastal_flooding) {
        if (!world || !climate || !city) return block();
        const Simulation::BuildingTerrain terrain{*world, climate->GetTerrain()};
        Simulation::CoastalBuildingSite site{terrain, city->key};
        terrain.EnumerateCityCoastalLowlands(city->key, std::ref(site));
        if (!site.found) return block();
    }
    if (production.requirements && !production.requirements(index, queued)) return block();
    if (!queued) {
        Simulation::ForBuildingCosts(work, index, [&](auto& stock, auto resource, auto amount) {
            if (stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned) < amount) result.shortage = true;
        });
    }
    return satisfied() && !result.blocked && result.district == -1;
}

// XP2 reads result fields instead of the inner return value, including on missing research.
// Linux XP2 RVA 0x2855e60
bool BuildQueue::CanConstruct(std::int32_t index, std::int32_t plot, bool preview,
    Simulation::ConstructionOptions options, bool queued, Simulation::ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death || !effects.buildings) return false;
    if (options.use_replacement) index = Simulation::BuildBuilding(*effects.buildings, index);
    Simulation::ConstructionResults result;
    (void)CanConstruct(index, result, queued, options);
    if (result.blocked) return false;
    if (preview || result.resumed) {
        return (result.technology == -1 || options.ignore_tech) && (result.civic == -1 || options.ignore_civic) &&
            result.district == -1;
    }
    if (result.district != -1) return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_DISTRICT", {result.district});
    if (result.pillaged) return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_PILLAGED");
    if (result.contaminated) return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_CONTAMINATED");
    if (diagnostics && result.adjacent_district != -1)
        diagnostics->AddString(Simulation::ProductionDiagnostics::failure,
            {"LOC_TOOLTIP_BUILDING_REQUIRES_ADJACENT_DISTRICT", {result.adjacent_district}});
    if (result.missing_building && !options.ignore_buildings) {
        const auto& required = result.prerequisites;
        if (required[2] != -1) return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_THREE_BUILDINGS",
            {required[0], required[1], required[2]});
        if (required[1] != -1) return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_TWO_BUILDINGS",
            {required[0], required[1]});
        const auto* buildings = effects.buildings;
        if (Simulation::Valid(buildings->definitions, required[0]) && buildings->definitions[required[0]].outer_defense_hp > 0) {
            const auto* defense = buildings->defense ? buildings->defense : effects.projects ? effects.projects->repair : nullptr;
            if (diagnostics && defense && defense->GetHighestOuterDefenseDamage() > 0) {
                Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRE_WALL_REPAIR", {required[0]});
                const auto ready = Simulation::Add(defense->GetLastTurnAnyDistrictDamaged(), defense->cooldown);
                if (defense->turn < ready)
                    Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_TURNS_UNTIL_CAN_BE_REPAIRED",
                        {required[0], Simulation::Subtract(ready, defense->turn)});
            }
            return false;
        }
        return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_BUILDING", {required[0]});
    }
    // District and saved-site occupation write Results +0x29, checked after prerequisites.
    if (result.occupied) return Simulation::Reject(diagnostics, "LOC_BUILDING_CONSTRUCT_DISTRICT_IS_OCCUPIED_BY_ENEMY");
    if (result.shortage && !queued) {
        if (diagnostics) {
            const auto& work = *effects.buildings->definitions[index].completion->work;
            Simulation::ForBuildingCosts(work, index, [&](auto& stock, auto resource, auto amount) {
                const auto owned = stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned);
                if (Simulation::Subtract(amount, owned) > 0) Simulation::Shortage(diagnostics, "LOC_BUILDING_CONSTRUCT_REQUIRES_RESOURCE_AMOUNT_PARTIAL",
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
bool BuildQueue::OnNewFrontBuilding() {
    const auto* production = effects.buildings;
    if (!production || !Front()) return false;
    const auto index = Front()->GetBuildingType();
    const auto plot = Front()->plot;
    bool accepted = false;
    if (Simulation::Valid(production->definitions, index)) {
        Simulation::ConstructionResults result;
        if (!CanConstruct(index, result, true)) {
            JustPopFront();
        } else {
            const auto& def = production->definitions[index];
            accepted = true;
            Simulation::ForBuildingCosts(*def.completion->work, index, [&](auto& stock, auto resource, auto amount) {
                if (stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned) < amount) {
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
bool BuildQueue::OnNewFrontDistrict() {
    auto& work = *effects.districts;
    auto* order = Front();
    if (!order) return false;
    const auto index = order->GetDistrictType();
    bool changed = false;
    if (Simulation::Valid(work.player.definitions, index)) {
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
    if (work.report) work.report(Simulation::DistrictEvent::front, index, -1, -1);
    return changed;
}

} // namespace GameCore::City

namespace Simulation {

namespace {
void ReportDistrictSite(const GameCore::City::BuildQueue& queue, const DistrictWork& district, DistrictEvent event,
    const GameCore::Map::IInstance::Plot* reveal_at) {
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x28bdc60
bool BuildQueue::SetDistrictPlacement(const Simulation::DistrictWork& district, std::int32_t x, std::int32_t y) const {
    auto* work = effects.districts;
    if (!work || std::ranges::find(work->districts, &district) == work->districts.end()) return false;
    Simulation::ReportDistrictSite(*this, district, Simulation::DistrictEvent::placed, work->world.map.GetPlot(x, y));
    return true;
}

// Linux XP2 RVA 0x28607a0
bool BuildQueue::SetDistrictPlacement(const Simulation::DistrictWork& district, Simulation::PlotCoord location) const {
    return SetDistrictPlacement(district, location.x, location.y);
}

// Linux XP2 RVA 0x285b640
bool BuildQueue::PreCreateDistrict(std::int32_t index, std::int32_t plot) {
    auto& work = *effects.districts;
    const auto* p = work.world.map.GetPlot(plot);
    if (!p || !Simulation::Valid(work.player.definitions, index)) return false;
    auto& tile = work.world.plots.at(plot);
    const auto original = tile.GetDistrictType();
    SetZoningPlot(index, plot);
    const auto conditions = work.sites ? work.sites->Probe(index, plot)
        : (work.placement ? work.placement(index, plot) : Simulation::DistrictPlacement{});
    const auto placed = work.sites ? work.sites->world.SetDistrictType(p, index, work.sites->city.key.owner)
        : !work.set_district_type || work.set_district_type(index, plot);
    Simulation::DistrictWork* district = nullptr;
    if (placed) district = work.sites ? work.sites->world.EditDistrictAt(p->location) : Simulation::DistrictAt(work, plot);
    if (!district) {
        SetZoningPlot(index, -1);
        return false;
    }
    auto feature = -1;
    auto* harvest = work.sites ? work.sites->world.harvest : nullptr;
    if (!work.player.definitions[index].internal && conditions.allowed) {
        if (!conditions.without_feature_removal) {
            feature = tile.feature;
            if (work.report) work.report(Simulation::DistrictEvent::feature_removed, index, plot, 0);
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
    if (auto* player = work.player.owner; player && player->player_signals)
        player->GetSignals().start_district_construction.Dispatch(DistrictTypes{index});
    if (work.started) work.started(index);
    if (original == index) {
        Simulation::ReportDistrictSite(*this, *district, Simulation::DistrictEvent::plot_progress, p);
    } else {
        if (!work.sites) tile.district = &district->state;
        SetDistrictPlacement(*district, district->GetLocation(work.world.map));
    }
    if (work.reallocate_citizens) work.reallocate_citizens();
    return true;
}

// Linux XP2 RVA 0x28504d0
void BuildQueue::UpdateDistrictProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
    Simulation::ProgressUpdateParameters& update) {
    if (node.item.kind != Simulation::ProductionKind::district) return;
    const auto index = node.GetDistrictType();
    if (index == -1) {
        PopFront();
        return;
    }
    const auto plot = node.plot;
    auto* work = effects.districts;
    if (work && !Simulation::Valid(work->player.definitions, index)) throw std::out_of_range("district definition");
    // At 0x2850575 the enemy branch pops and falls through, retaining the original index.
    if (work && work->occupied_by_enemy && work->occupied_by_enemy(plot, true)) PopFront();
    const auto modifiers = Simulation::DistrictModifiers(*this, index, rules);
    auto multiplier = Simulation::Multiply(update.multiplier_q8, modifiers.multiplier_q8);
    multiplier = Simulation::Multiply(multiplier, Simulation::FromPercent(Simulation::Add(rules.government_percent, rules.district_percent), 1.0f));
    update.multiplier_q8 = Simulation::ApplyPlotModifiers(multiplier, modifiers, true);
    update.amount_q8 = Simulation::Multiply(update.amount_q8, update.multiplier_q8);
    districts_q8.at(index) = Simulation::Add(districts_q8.at(index), update.amount_q8);
    if (work) {
        if (work->report) work->report(Simulation::DistrictEvent::progress, index, -1, 0);
        const auto percent = GetPercentComplete({Simulation::ProductionKind::district, index}, GetDistrictProductionCost(index));
        if (percent < 100 && Simulation::DistrictAt(*work, plot) && work->report)
            work->report(Simulation::DistrictEvent::plot_progress, index, plot, percent);
        update.type = work->player.definitions[index].type;
    }
    update.progress_q8 = districts_q8[index];
}

} // namespace GameCore::City

namespace Simulation {

namespace {
void move_capital(GameCore::City::BuildQueue& queue, const std::function<void()>& request) {
    if (request) return request();
    auto* sites = queue.effects.districts ? queue.effects.districts->sites : nullptr;
    if (!sites) return;
    auto* transfers = sites->world.terrain.builder.game.transfers;
    if (transfers) transfers->MoveCapital(sites->city.GetOwner(), &sites->city);
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x2859b00
bool BuildQueue::PostCreateDistrict(std::int32_t index, std::int32_t plot, bool report) {
    auto& work = *effects.districts;
    const auto* p = work.world.map.GetPlot(plot);
    if (!p) return false;
    if (work.sites ? !work.sites->world.SetDistrictType(p, index, work.sites->city.key.owner)
                   : work.set_district_type && !work.set_district_type(index, plot)) return true;
    auto* district = work.sites ? work.sites->world.EditDistrictAt(p->location) : Simulation::DistrictAt(work, plot);
    if (!district) return true;
    if (work.sites) work.sites->world.SetComplete(district, true, true);
    else district->SetComplete(true, true, nullptr);
    if (work.completed) work.completed(*district);
    RemoveDistrictProgress(district);
    const auto& def = work.player.definitions[index];
    if (def.canal && work.enable_canal) work.enable_canal(plot);
    if (work.culture_bomb) work.culture_bomb(index, plot);
    if (work.move_capital_district == index) Simulation::move_capital(*this, work.move_capital);
    if (work.report) work.report(Simulation::DistrictEvent::plot_progress, index, plot, 100);
    if (work.update_appeal) work.update_appeal(plot);
    if (report && work.report) work.report(Simulation::DistrictEvent::finished, index, -1, 0);
    work.player.RecomputeCost(index);
    const auto revealed = work.revealed ? work.revealed(plot) : 0;
    if (work.starting_buildings) work.starting_buildings(index, plot);
    if (revealed && !work.visibility_disabled && work.report)
        work.report(Simulation::DistrictEvent::revealed, index, plot, revealed);
    return true;
}

void BuildQueue::RepairDistrict(Simulation::DistrictWork& district) {
    effects.districts->SetPillaged(&district, false, -1, -1, *this);
}

// Linux XP2 RVA 0x2859020
bool BuildQueue::CheckIfDistrictFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status) {
    status.finished = false;
    if (!Front() || Front()->item.kind != Simulation::ProductionKind::district) return false;
    const auto index = Front()->GetDistrictType();
    auto* work = effects.districts;
    status.cost = Simulation::OrderCost(*this, Front()->item, rules);
    if (!Simulation::Valid(districts_q8, index) || (work && !Simulation::Valid(work->player.definitions, index))) return false;
    status.progress_q8 = districts_q8[index];
    if (status.progress_q8 < Simulation::FromWhole(status.cost)) return false;
    Simulation::DistrictWork* target = nullptr;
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
    if (work && work->report) work->report(Simulation::DistrictEvent::finished, index, -1, 0);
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

} // namespace GameCore::City

namespace Simulation {

// Local catalog binding. Synthetic rows may supply just the type string.
ProjectDefinitions::ProjectDefinitions(Rows input) : rows(input) {
    by_hash.reserve(rows.size());
    for (std::uint32_t i = 0; i < rows.size(); ++i) {
        const auto& row = rows[i];
        if (!row.present) continue;
        auto hash = row.GetTypeHash();
        if (!hash && !row.type.empty()) hash = GameCore::Utilities::MakeHash(row.GetTypeName());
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
    return FindIndex(GameCore::Utilities::MakeHash(type));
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
    const auto& properties = definitions[index].definition_properties;
    return properties ? GameCore::Rules::Economic::Shared::CostGroup(*properties) : 0;
}

namespace {
// Standalone queues can borrow a city from construction. An initialized
// queue always follows its own parent, even without building production.
const GameCore::City::Instance* project_city(const GameCore::City::BuildQueue& queue) {
    if (queue.parent) return &queue.GetCity();
    if (const auto* buildings = queue.effects.buildings; buildings && buildings->city) return buildings->city;
    const auto* completion = queue.effects.projects->buildings;
    return completion ? completion->buildings.parent : nullptr;
}

GameCore::Player::Instance* production_owner(const GameCore::City::Instance* city) {
    if (!city || !city->districts.world) return nullptr;
    return city->districts.world->grants.game.GameGetPlayer(city->GetOwner());
}

std::int32_t project_group_count(const GameCore::Player::Instance* owner, const ProjectProduction& work,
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x2855620
std::int32_t BuildQueue::GetProjectProductionCost(std::int32_t index) const {
    const auto& work = *effects.projects;
    const auto* row = Simulation::ProjectDefinitions::At(work.definitions, index);
    if (!row) return -1;
    const auto& def = *row;
    const auto& scaling = work.scaling;
    auto cost = def.GetCost();
    if (def.IsOuterDefenseRepair()) {
        if (!work.repair) throw std::invalid_argument("missing city defenses");
        cost = work.repair->GetHighestOuterDefenseDamage();
        if (work.repair->heal > 0) cost /= work.repair->heal;
    } else if (const auto model = GameCore::Definition::Utility::NameToCostProgressionModel(
                   def.GetCostProgressionModelHash()); model == 1) {
        cost = scaling.ComputeCostEscalation(1, cost, def.GetCostProgressionParam1(),
            std::max(scaling.tech_percent, scaling.civic_percent));
    } else if (model == 8) {
        const auto group = work.GetProjectCostGroup(index);
        const auto count = group ? Simulation::project_group_count(Simulation::production_owner(Simulation::project_city(*this)), work, group) : 0;
        if (count > 0) cost = scaling.ComputeCostEscalation(8, cost, def.GetCostProgressionParam1(), count);
    }
    return Simulation::AdjustWholeForGameSpeed(scaling.economic, cost);
}

// Linux XP2 RVA 0x2854680
std::int32_t BuildQueue::GetProjectProductionMultiplier(std::int32_t index) const {
    auto value = project_multipliers_q8.at(index);
    const auto& work = *effects.projects;
    if (Simulation::Valid(work.definitions, index)) {
        const auto building = work.definitions[index].create_building;
        if (building != -1 && !building_multipliers_q8.empty())
            value = Simulation::Multiply(value, GetBuildingProductionMultiplier(building));
    }
    return value;
}

// Hero and product mode queries supplied.
// Linux XP2 RVA 0x2853600
bool BuildQueue::CanAdvance(std::int32_t index, bool queued, bool preview,
    Simulation::ProductionDiagnostics* diagnostics) const {
    if (!effects.projects) return false;
    const auto& work = *effects.projects;
    if (effects.delayed_death) return false;
    const auto* definition = Simulation::ProjectDefinitions::At(work.definitions, index);
    if (!definition) return false;
    const auto& def = *definition;
    if (work.banned) {
        if (work.banned({Simulation::ProductionKind::project, index})) return false;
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
            if (city != this && city->GetCurrentProduction(Simulation::ProductionKind::project) == index) total = Simulation::Add(total, 1);
        }
        return total;
    };
    if (def.simultaneous_limit && count_others(0) >= *def.simultaneous_limit) return false;
    const auto* city = Simulation::project_city(*this);
    const auto* owner = Simulation::production_owner(city);
    const Simulation::Initialization::GrantPlayer* live = nullptr;
    const Placement* game = city ? city->districts.world : nullptr;
    if (city && game) {
        const auto& players = game->grants.players;
        if (auto it = players.find(city->key.owner); it != players.end()) live = &it->second;
    }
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
    const auto technology = Simulation::ReferenceIndex(def.GetPrereqTechReference(), def.technology);
    if (technology != -1) {
        const bool known = live && game && game->grants.techs.GetTechNode(technology)
            ? live->techs.HasTech(game->grants.techs, technology)
            : work.has_tech && work.has_tech(technology);
        if (!known) return false;
    }
    const auto civic = Simulation::ReferenceIndex(def.GetPrereqCivicReference(), def.civic);
    if (civic != -1) {
        const bool known = live && game && game->grants.civics.GetCivicNode(civic)
            ? live->culture.HasCivic(game->grants.civics, civic)
            : work.has_civic && work.has_civic(civic);
        if (!known) return false;
    }
    auto district_type = Simulation::ReferenceIndex(def.GetPrereqDistrictReference(), def.prerequisite_district);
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
        const auto type = effects.buildings ? Simulation::BuildBuilding(*effects.buildings, def.required_building)
                                           : def.required_building;
        if (type != -1 && !has_building(type)) return false;
    }
    if (def.create_building != -1) {
        const auto* player = effects.buildings ? effects.buildings->player : nullptr;
        if (work.banned ? work.banned({Simulation::ProductionKind::building, def.create_building})
                        : player && player->IsCityProductionBanned(def.create_building)) return false;
    }
    if (work.move_capital_project == index && (work.capital || !work.original_owner || !work.owns_original_capital))
        return false;
    if (def.IsOuterDefenseRepair()) {
        const auto* repair = work.repair;
        if (!repair || !repair->hit_points || !repair->GetHighestOuterDefenseDamage() ||
            repair->turn < Simulation::Add(repair->GetLastTurnAnyDistrictDamaged(), repair->cooldown)) return false;
    }
    if (def.product_resource) {
        if (!work.products_allowed || !work.products_allowed()) return false;
        if (*def.product_resource != -1 && (!work.corporation ||
            !work.corporation(*def.product_resource, false, nullptr))) return false;
    }
    if (preview) return true;
    if (districts) {
        if (district_type == -1) {
            if (const auto* center = Simulation::DistrictAt(*districts, districts->center)) district_type = center->state.type;
        }
        if (districts->AreAllPillaged(district_type)) return Simulation::Reject(diagnostics, "LOC_PROJECT_ADVANCE_LOCATION_PILLAGED");
        if (districts->IsContaminated(district_type)) return Simulation::Reject(diagnostics, "LOC_PROJECT_ADVANCE_LOCATION_CONTAMINATED");
    }
    if (!queued) {
        const auto resource = Simulation::ReferenceIndex(def.GetPrereqResourceReference(), def.prerequisite_resource);
        if (resource != -1 && (!work.can_access_resource || !work.can_access_resource(resource)))
            return Simulation::Reject(diagnostics, "LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT", {resource});
        for (const auto& row : work.costs) {
            if (row.project != index || row.resource < 0) continue;
            if (!work.resources) throw std::invalid_argument("project start cost requires resources");
            const auto amount = Simulation::AdjustWholeForGameSpeed(work.scaling.economic, row.amount);
            const auto owned = work.resources->GetResourceAmount(row.resource, Simulation::ResourceOwnership::Owned, true);
            if (Simulation::Subtract(amount, owned) > 0) return Simulation::Shortage(diagnostics, "LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT_PARTIAL",
                "LOC_PROJECT_ADVANCE_REQUIRES_RESOURCE_AMOUNT", row.resource, amount, owned);
        }
        const auto building = Simulation::ReferenceIndex(def.GetRequiredBuildingReference(), def.prerequisite_building);
        if (building != -1) {
            const auto type = effects.buildings ? Simulation::BuildBuilding(*effects.buildings, building) : building;
            if (type != -1) {
                if (!has_building(type)) return Simulation::Reject(diagnostics, "LOC_PROJECT_FAILED_RESOURCE_REQUIREMENT", {type});
                if (work.buildings->buildings.IsPillaged(type))
                    return Simulation::Reject(diagnostics, "LOC_PROJECT_FAILED_PREREQ_PILLAGED", {type});
            }
        }
    }
    if (def.product_resource && work.products_allowed() && *def.product_resource != -1) {
        if (!work.can_create_product || !work.can_create_product(*def.product_resource))
            return Simulation::Reject(diagnostics, "LOC_PROJECT_FAILURE_MAX_PRODUCTS_REACHED");
        if (!work.product_slot || !work.product_slot())
            return Simulation::Reject(diagnostics, "LOC_PROJECT_FAILURE_NO_BUILDING_FOR_PRODUCT");
        return work.corporation(*def.product_resource, true, diagnostics);
    }
    return true;
}

// Linux XP2 RVA 0x285b3a0
bool BuildQueue::OnNewFrontProject() {
    if (!Front()) return false;
    const auto& work = *effects.projects;
    const auto index = Front()->GetProjectType();
    const auto plot = Front()->plot;
    bool changed = false;
    if (Simulation::Valid(work.definitions, index)) {
        if (!CanAdvance(index)) {
            JustPopFront();
        } else {
            changed = true;
            Simulation::ForProjectCosts(work, index, [&](auto& stock, auto resource, auto amount) {
                if (stock.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned) < amount) {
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
    if (work.report) work.report(Simulation::ProjectEvent::front, index, -1);
    return changed;
}

// Linux XP2 RVA 0x28507e0
void BuildQueue::UpdateProjectProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
    Simulation::ProgressUpdateParameters& update) {
    if (node.item.kind != Simulation::ProductionKind::project) return;
    const auto index = node.GetProjectType();
    auto* work = effects.projects;
    if (index == -1 || (work && !CanAdvance(index))) {
        PopFront();
        return;
    }
    const auto started = projects_q8.at(index) > 0;
    const auto multiplier = work ? GetProjectProductionMultiplier(index) : rules.multiplier_q8;
    const auto government = Simulation::FromPercent(rules.government_percent, 1.0f);
    update.multiplier_q8 = Simulation::Multiply(update.multiplier_q8, Simulation::Multiply(government, multiplier));
    if (work && !started && !CanIgnoreStrategicResourceRequirements()) {
        Simulation::ForProjectCosts(*work, index, [&](auto& stock, auto resource, auto amount) {
            const auto delta = Simulation::Subtract(0, amount);
            stock.ChangeReservedResourceAmount(resource, delta);
            stock.ChangeResourceAmount(resource, Simulation::ResourceOwnership::Owned, delta, work->resource_effects);
            if (work->consume) work->consume(resource, amount);
        });
    }
    const auto cost = work ? GetProjectProductionCost(index) : rules.cost;
    const auto basis = std::min(Simulation::FromWhole(cost), update.amount_q8);
    if (work && projects_q8[index] <= 0 && work->started) work->started(index);
    update.amount_q8 = Simulation::Multiply(update.amount_q8, update.multiplier_q8);
    projects_q8[index] = Simulation::Add(projects_q8[index], update.amount_q8);
    if (work) {
        const auto& def = work->definitions[index];
        bool converted = false;
        Simulation::ForProjectConversions(def, [&](const Simulation::ProjectConversion& row) {
            if (row.yield == -1) return;
            if (!work->yields) throw std::invalid_argument("missing city project yields");
            if (row.yield == work->yields->rules.defs.types.production) return;
            auto amount = Simulation::Multiply(basis, Simulation::PercentRatio(row.percent));
            amount = Simulation::Add(amount, Simulation::Multiply(amount, Simulation::PercentRatio(work->conversion_bonus_percent)));
            auto& value = work->yields->effects.at(row.yield).project_q8;
            value = Simulation::Add(value, std::max(0, amount));
            converted = true;
        });
        if (converted) work->yields->project = def.GetTypeHash();
        if (work->report) work->report(Simulation::ProjectEvent::progress, index, -1);
        const auto visual = def.visual_building;
        if (visual != -1) {
            const auto percent = GetPercentComplete({Simulation::ProductionKind::project, index}, GetProjectProductionCost(index));
            const auto plot = GetConstructionPlot(visual);
            if (percent < 100 && plot >= 0 && work->buildings && work->buildings->work) {
                const auto& building = *work->buildings->work;
                if (building.update) building.update(visual, plot, percent);
                if (building.report) building.report(Simulation::BuildingEvent::plot_progress, visual, plot, percent);
            }
        }
        update.type = def.type;
    }
    update.progress_q8 = projects_q8[index];
}

// Linux XP2 RVA 0x28642c0
void Buildings::RemoveBuilding(std::int32_t index, const std::function<void(std::int32_t)>& remove,
    const BuildQueue* queue) {
    const auto plot = GetBuildingLocation(index);
    if (plot == -1) return;
    const auto* production = queue ? queue->effects.buildings : nullptr;
    const auto* def = production && Simulation::Valid(production->definitions, index) ? &production->definitions[index] : nullptr;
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
    if (work && work->report) work->report(Simulation::BuildingEvent::removed, index, plot, 0);
}

// Linux XP2 RVA 0x2859e60
bool BuildQueue::PostCreateProject(std::int32_t index) {
    if (!effects.projects || !Simulation::ProjectDefinitions::At(effects.projects->definitions, index)) return false;
    auto& work = *effects.projects;
    const auto& def = work.definitions[index];
    const auto* city = Simulation::project_city(*this);
    auto* owner = Simulation::production_owner(city);
    auto* stats = owner ? owner->EditStats() : nullptr;
    (stats ? stats->projects : work.stats).ProjectAdvanced(index);
    if (const auto group = work.GetProjectCostGroup(index)) {
        const auto count = Simulation::Add(Simulation::project_group_count(owner, work, group), 1);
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
    if (owner && owner->player_signals)
        owner->player_signals->project_advanced.Emit(index, city->GetID());
    if (work.player_signal) work.player_signal(index);
    if (city && city->districts.world)
        city->districts.world->grants.game.GetSignals().project_completed.Emit(city, index);
    if (work.game_signal) work.game_signal(index);
    if (work.report) work.report(Simulation::ProjectEvent::finished, index, visual);
    if (visual != -1 && work.buildings) work.buildings->buildings.RemoveBuilding(visual, work.remove_building, this);
    return true;
}

// Linux XP2 RVA 0x2859360
bool BuildQueue::CheckIfProjectFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status) {
    status.finished = false;
    if (!Front() || Front()->item.kind != Simulation::ProductionKind::project) return false;
    auto* work = effects.projects;
    const auto index = Front()->GetProjectType();
    status.cost = Simulation::OrderCost(*this, Front()->item, rules);
    if (!Simulation::Valid(projects_q8, index) || (work && !Simulation::ProjectDefinitions::At(work->definitions, index))) return false;
    status.progress_q8 = projects_q8[index];
    status.finished = status.progress_q8 >= Simulation::FromWhole(status.cost);
    if (work && work->definitions[index].IsOuterDefenseRepair()) {
        status.finished = false;
        const auto heal = Simulation::Multiply(status.progress_q8, Simulation::FromWhole(work->repair->heal));
        projects_q8[index] = 0;
        status.finished = work->repair->ApplyOuterDefenseHealing(heal);
    }
    if (!status.finished) return false;
    if (work && work->move_capital_project == index) Simulation::move_capital(*this, work->move_capital);
    projects_q8[index] = 0;
    JustPopFront();
    previous_type_hash = work ? work->definitions[index].GetTypeHash() : rules.type_hash;
    if (work) PostCreateProject(index);
    return true;
}

} // namespace GameCore::City

namespace GameCore::Utilities {

// Linux XP2 RVA 0x2d57990
std::int32_t ComputeTurnsLeft(
    std::int32_t cost, std::int32_t progress_q8, std::int32_t rate_q8) noexcept {
    const auto remaining = Simulation::Subtract(Simulation::FromWhole(cost), progress_q8);
    if (rate_q8 <= 0) {
        return -1;
    }
    if (remaining <= 0) {
        return 1;
    }
    const auto turns = Simulation::Divide(remaining, rate_q8) >> 8;
    const float produced = static_cast<float>(turns) * Simulation::AsFloat(rate_q8);
    return turns + (produced < Simulation::AsFloat(remaining));
}

// Linux XP2 RVA 0x2d57aa0
std::int32_t ComputePercentComplete(std::int32_t cost, std::int32_t progress_q8) {
    if (cost <= 0) {
        return -1;
    }
    const auto cost_q8 = Simulation::FromWhole(cost);
    if (cost_q8 == 0) {
        throw std::domain_error("production cost wraps to zero in Q8");
    }
    const auto percent = Simulation::Divide(Simulation::Multiply(progress_q8, Simulation::FromWhole(100)), cost_q8);
    return std::min(100, percent >> 8);
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x285a4b0 (unit), 0x285a530 (building), 0x285a5b0 (district), 0x285a630 (project)
std::uint32_t BuildQueue::NumEntries(Simulation::ProductionItem item) const noexcept {
    return static_cast<std::uint32_t>(std::ranges::count(entries, item, &BuildQueueNode::item));
}

// Linux XP2 RVA 0x285c210
bool BuildQueue::IsBuildingQueued(std::int32_t index) const noexcept {
    return NumEntries({Simulation::ProductionKind::building, index}) != 0;
}

// Linux XP2 RVA 0x2854cd0 (unit), 0x284e3e0 (building), 0x2854ca0 (district), 0x2854d00 (project)
std::int32_t BuildQueue::GetCurrentProduction(Simulation::ProductionKind kind) const noexcept {
    return !entries.empty() && entries.front().GetOrderType() == kind ? entries.front().item.index : -1;
}

// Linux XP2 RVA 0x2854d30
std::int32_t BuildQueue::GetCurrentProductionTypeModifier() const noexcept {
    return !entries.empty() && entries.front().item.kind == Simulation::ProductionKind::unit
        ? entries.front().formation : -1;
}

// Linux XP2 RVA 0x284dff0
std::uint32_t BuildQueue::GetCurrentProductionKind() const noexcept {
    if (GetCurrentProductionBuilding() != -1) {
        return 0xd8a30267u;
    }
    if (GetCurrentProduction(Simulation::ProductionKind::unit) != -1) {
        return 0x15d11e18u;
    }
    if (GetCurrentProduction(Simulation::ProductionKind::district) != -1) {
        return 0x080d3734u;
    }
    return 0xffffffffu;
}

// Linux XP2 RVA 0x2854b20
std::uint32_t BuildQueue::GetPreviousProductionTypeHash() const noexcept {
    return previous_type_hash;
}

// Linux XP2 RVA 0x284f760
std::int32_t BuildQueue::GetCurrentBuildProgress() const {
    if (!Simulation::HasOrdinaryFront(*this)) {
        return 0;
    }
    const auto item = entries.front().item;
    return Simulation::ProgressList(*this, item.kind).at(item.index);
}

// Linux XP2 RVA 0x284f800
std::int32_t BuildQueue::GetCurrentBuildProgressRequired() const {
    if (entries.empty()) {
        return 0;
    }
    const auto& front = entries.front();
    const auto index = front.item.index;
    switch (front.item.kind) {
    case Simulation::ProductionKind::unit:
        if (!effects.units) throw std::logic_error("missing unit production cost context");
        return GetUnitProductionCost(index, front.formation);
    case Simulation::ProductionKind::building:
        if (!effects.buildings) throw std::logic_error("missing building production cost context");
        return GetBuildingProductionCost(index);
    case Simulation::ProductionKind::district:
        if (!effects.districts) throw std::logic_error("missing district production cost context");
        return GetDistrictProductionCost(index);
    case Simulation::ProductionKind::project:
        if (!effects.projects) throw std::logic_error("missing project production cost context");
        return GetProjectProductionCost(index);
    }
    return 0;
}

// Linux XP2 RVA 0x2855c90 (unit), 0x2855c70 (building), 0x2855cb0 (district), 0x2855cd0 (project)
std::int32_t BuildQueue::GetProgress(Simulation::ProductionItem item) const {
    return Simulation::ProgressList(*this, item.kind).at(item.index) >> 8;
}

// Linux XP2 RVA 0x2858620 (unit), 0x2855db0 (building), 0x2858670 (district), 0x28586c0 (project)
bool BuildQueue::HasProductionProgress(Simulation::ProductionItem item) const {
    const auto& list = Simulation::ProgressList(*this, item.kind);
    return item.index >= 0 && static_cast<std::size_t>(item.index) < list.size()
        && list[item.index] > 0;
}

// Linux XP2 RVA 0x2855b20 (unit), 0x2853260 (building), 0x28535a0 (district), 0x2854730 (project)
std::int32_t BuildQueue::GetPercentComplete(Simulation::ProductionItem item, std::int32_t cost) const {
    const auto stored = Simulation::ProgressList(*this, item.kind).at(item.index);
    return GameCore::Utilities::ComputePercentComplete(cost, Simulation::Add(stored, overflow_q8));
}

// Linux XP2 RVA 0x28547f0
void BuildQueue::SetBuildingPercentComplete(
    std::int32_t index, std::int32_t cost, std::int32_t percent) {
    Simulation::SetPercent(buildings_q8, index, cost, percent);
}

// Linux XP2 RVA 0x2854a60
void BuildQueue::SetDistrictPercentComplete(
    std::int32_t index, std::int32_t cost, std::int32_t percent) {
    Simulation::SetPercent(districts_q8, index, cost, percent);
}

// Linux XP2 RVA 0x2855980
void BuildQueue::AddDistrictBuildingModifier(DistrictTypes district, int percent) {
    district_building_modifiers.push_back({int(district), percent});
}

// Linux XP2 RVA 0x28559a0
void BuildQueue::RemoveDistrictBuildingModifier(DistrictTypes district, int percent) {
    auto& list = district_building_modifiers;
    const auto match = std::ranges::find(list, Simulation::DistrictBuildingModifier{int(district), percent});
    if (match != list.end()) {
        list.erase(match);
    }
}

// Linux XP2 RVA 0x28528c0
std::int32_t BuildQueue::GetTotalDistrictBuildingModifier(std::int32_t district) const noexcept {
    std::int32_t total = Simulation::one;
    for (const auto& entry : district_building_modifiers) {
        if (entry.district == district) {
            total = Simulation::Add(total, Simulation::FromPercent(entry.percent, 0.0f));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2854e80 (unit), 0x2854f50 (building), 0x2855160 (district), 0x28552f0 (project)
std::int32_t BuildQueue::GetTurnsLeft(Simulation::ProductionItem item, const Simulation::ProductionRules& rules,
    std::int32_t yield_q8, std::int32_t adjustment_q8, std::int32_t feature, std::int32_t force_plot) const {
    if (item.index < 0) {
        return 0;
    }
    const auto stored = Simulation::ProgressList(*this, item.kind).at(item.index);
    auto rate = yield_q8;
    switch (item.kind) {
    case Simulation::ProductionKind::unit:
        rate = Simulation::Multiply(rate, Simulation::Add(effects.units ? GetUnitProductionMultiplier(item.index)
                                               : rules.multiplier_q8, adjustment_q8));
        break;
    case Simulation::ProductionKind::building: {
        const auto modifiers = Simulation::BuildingModifiers(*this, item.index, rules);
        rate = Simulation::Multiply(rate, Simulation::Add(modifiers.multiplier_q8, adjustment_q8));
        rate = Simulation::ApplyPrerequisiteDistrict(rate, modifiers, *this);
        rate = Simulation::ApplyPlotModifiers(rate, modifiers, false);
        break;
    }
    case Simulation::ProductionKind::district: {
        const auto modifiers = Simulation::DistrictModifiers(*this, item.index, rules, force_plot);
        rate = Simulation::ApplyPlotModifiers(rate, modifiers, true);
        rate = Simulation::Multiply(rate, modifiers.multiplier_q8);
        if (adjustment_q8 != 0) {
            rate = Simulation::Multiply(rate, adjustment_q8);
        }
        break;
    }
    case Simulation::ProductionKind::project:
        rate = Simulation::Multiply(Simulation::Multiply(rate, effects.projects ? GetProjectProductionMultiplier(item.index)
                                                         : rules.multiplier_q8), Simulation::Add(Simulation::one, adjustment_q8));
        break;
    }
    const auto cost = Simulation::OrderCost(*this, item, rules, feature);
    return GameCore::Utilities::ComputeTurnsLeft(cost, Simulation::Add(stored, overflow_q8), rate);
}

// Linux XP2 RVA 0x2854d60
std::int32_t BuildQueue::GetTurnsLeft(const Simulation::ProductionRules& rules, std::int32_t yield_q8) const {
    return Simulation::HasOrdinaryFront(*this) ? GetTurnsLeft(entries.front().item, rules, yield_q8) : -1;
}

// Linux XP2 RVA 0x2863e90
std::int32_t Buildings::GetBuildingLocation(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < entries.size() ? entries[index].location : -1;
}

// Linux XP2 RVA 0x2863f50
void Buildings::SetBuildingLocation(std::int32_t index, std::int32_t plot,
    const Simulation::BuildingProduction* production) {
    if (!Simulation::Valid(entries, index)) return;
    const auto old = entries[index].location;
    const auto location = static_cast<std::int16_t>(plot);
    if (old == location) return;
    entries[index].location = location;
    if (!production || !Simulation::Valid(production->definitions, index)) return;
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
    if (old != -1 && Simulation::Valid(rules.plots, old) && rules.plots[old].wonder == index)
        world.SetWonderType(rules.map.GetPlot(old), -1, owner);
    if (plot != -1) world.SetWonderType(rules.map.GetPlot(plot), index, owner);
}

// Linux XP2 RVA 0x2864270
void Buildings::SetBuildingLocation(std::int32_t index, Simulation::PlotCoord location, const GameCore::Map::IInstance& map,
    const Simulation::BuildingProduction* production) {
    if (!location.IsValid()) return;
    if (const auto* plot = map.GetPlot(location)) SetBuildingLocation(index, plot->index, production);
}

// Linux XP2 RVA 0x28631a0
void Buildings::Reset(std::size_t count, std::span<const Simulation::UnitBuildingPrerequisite> prerequisites,
    Simulation::CityYields* yields, Simulation::Relics::Buildings* slots) {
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
void Buildings::Initialize(Instance& city, std::size_t count,
    std::span<const Simulation::UnitBuildingPrerequisite> prerequisites, Simulation::CityYields* yields, Simulation::Relics::Buildings* slots) {
    parent = &city;
    Reset(count, prerequisites, yields, slots);
}

// Linux XP2 RVA 0x2869290
Instance& Buildings::EditCity() {
    if (!parent) throw std::logic_error("City buildings require a parent city");
    return *parent;
}

// Linux XP2 RVA 0x28692a0
const Instance& Buildings::GetCity() const {
    if (!parent) throw std::logic_error("City buildings require a parent city");
    return *parent;
}

// Linux XP2 RVA 0x2863e60
void Buildings::DoFoundCity() {}

// Linux XP2 RVA 0x2863ed0
bool Buildings::HasAnyWonders(std::span<const Simulation::BuildingDefinition> definitions) const {
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i)
        if (GetBuildingLocation(i) >= 0 && definitions[i].rules.wonder) return true;
    return false;
}

// Linux XP2 RVA 0x2864660
std::uint32_t Buildings::GetNumBuildings(std::span<const Simulation::BuildingDefinition> definitions) const {
    std::uint32_t count = 0;
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i)
        if (!definitions[i].rules.wonder && HasBuilding(i)) ++count;
    return count;
}

// Linux XP2 RVA 0x2864760
std::int32_t Buildings::GetNumWonders(std::span<const Simulation::BuildingDefinition> definitions) const {
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i)
        if (definitions[i].rules.wonder && HasBuilding(i)) ++count;
    return count;
}

// Linux XP2 RVA 0x2864880
void Buildings::CopyBuildings(Simulation::CityTransfer::BuildingEntry&& source, Simulation::Relics::Buildings& slots,
    Simulation::CityYields* yields) {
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
void Buildings::SetEraCreated(std::int32_t index, std::int32_t era) {
    entries.at(index).era_created = static_cast<std::int16_t>(era);
}

// Linux XP2 RVA 0x2863e70
bool Buildings::HasBuilding(std::int32_t index) const noexcept {
    return GetBuildingLocation(index) >= 0;
}

// Linux XP2 RVA 0x2864b60
bool Buildings::IsPillaged(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < entries.size() && entries[index].pillaged;
}

// Linux XP2 RVA 0x2864540
std::uint32_t Buildings::GetBuildingsAtLocation(std::int32_t plot, std::vector<std::int32_t>& result) const {
    result.clear();
    for (std::int32_t type = 0; type < std::ssize(entries); ++type)
        if (GetBuildingLocation(type) == plot) result.push_back(type);
    return static_cast<std::uint32_t>(result.size());
}

// Linux XP2 RVA 0x28646f0
std::int32_t Buildings::GetNumBuildingsAtLocation(std::int32_t plot) const noexcept {
    return static_cast<std::int32_t>(std::ranges::count_if(entries, [plot](const auto& entry) {
        return entry.location >= 0 && entry.location == plot;
    }));
}

// Linux XP2 RVA 0x289c360
std::int32_t Buildings::GetEraCreated(std::int32_t index) const {
    return entries.at(index).era_created;
}

// Linux XP2 RVA 0x2864f00
void Buildings::SetEraCreatedToGameEra(std::int32_t index, std::int32_t game_era) {
    entries.at(index).era_created = static_cast<std::int16_t>(game_era);
}

} // namespace GameCore::City

namespace Simulation {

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

}

namespace GameCore::City {

// Linux XP2 RVA 0x270bb70
std::int32_t BuildQueueNode::GetBuildingType() const noexcept {
    return Type(Simulation::ProductionKind::building);
}

// Linux XP2 RVA 0x284e3e0
std::int32_t BuildQueue::GetCurrentProductionBuilding() const noexcept {
    const auto* order = Front();
    return order && order->GetOrderType() == Simulation::ProductionKind::building ? order->GetBuildingType() : -1;
}

// Linux XP2 RVA 0x2705c70
bool BuildQueue::CanIgnoreStrategicResourceRequirements() const noexcept {
    return ignore_strategic_resources;
}

// Linux XP2 RVA 0x2428600
void BuildQueue::SetIgnoreStrategicResourceRequirements(bool value) noexcept {
    ignore_strategic_resources = value;
}

// Linux XP2 RVA 0x28570f0
bool BuildQueue::HasBuildingBeenPlaced(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < construction_plots.size() && construction_plots[index] >= 0;
}

// Linux XP2 RVA 0x285bbe0
bool BuildQueue::JustRemoveBuilding(std::int32_t index, const Simulation::BuildingWork& work) {
    if (HasBuildingBeenPlaced(index)) {
        const auto plot = GetConstructionPlot(index);
        if (effects.buildings) effects.buildings->OnBuildingRemoved(index, plot, false);
        if (work.remove) work.remove(index, plot);
        if (!work.shutting_down && work.report) work.report(Simulation::BuildingEvent::removed, index, plot, 0);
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
        if (entries[i].item != Simulation::ProductionItem{Simulation::ProductionKind::building, index}) {
            ++i;
            continue;
        }
        if (i == 0) JustPopFront();
        else entries.erase(entries.begin() + i);
        if (!effects.delayed_death) {
            if (work.report) work.report(Simulation::BuildingEvent::order_removed, index, -1, -1);
            if (entries.empty()) {
                if (effects.report) effects.report(Simulation::QueueChange::cleared);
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
std::int32_t Districts::GetPrereqDistrictPlotID(std::int32_t district) const {
    district = player.GetDistrictIndex(district);
    if (district == -1) return -1;
    for (const auto* record : districts) {
        if (record && record->state.complete &&
            world.defs.AreSameOrReplacement(record->state.type, district)) return record->plot;
    }
    return -1;
}

// Linux XP2 RVA 0x2886100
bool Districts::HasPrereqDistrict(std::int32_t district) const {
    return GetPrereqDistrictPlotID(district) != -1;
}

// Linux XP2 RVA 0x2886110
bool Districts::HasPrereqDistrictAt(std::int32_t district, std::int32_t plot) const {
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
bool Districts::HasPrereqDistrictAt(std::int32_t district, Simulation::PlotCoord location) const {
    return HasPrereqDistrictAt(district, world.map.GetPlotIndex(location));
}

// Linux XP2 RVA 0x2852980
bool BuildQueue::PreCreateBuilding(std::int32_t index, std::int32_t requested_plot,
    const Simulation::ProductionRules& rules, const Simulation::BuildingCompletion& completion) {
    if (!completion.work) return false;
    const auto* production = effects.buildings;
    const bool bound = production && Simulation::Valid(production->definitions, index);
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
        const auto* other = production && Simulation::Valid(production->definitions, conflict)
            ? production->definitions[conflict].completion : nullptr;
        JustRemoveBuilding(conflict, other && other->work ? *other->work : work);
    }
    if (conflict != -1 || GetConstructionPlot(index) == -1) {
        const bool is_new = conflict != -1 || !completion.buildings.HasBuilding(index);
        SetConstructionPlot(index, plot);
        if (production) production->OnConstructionChanged(index, plot, 0, is_new);
        if (work.place) work.place(index, plot, is_new);
        if (work.report) {
            work.report(is_new ? Simulation::BuildingEvent::started : Simulation::BuildingEvent::plot_progress, index, plot, 0);
        }
    }
    if (!work.visibility_disabled && work.revealed) {
        const auto state = work.revealed(plot);
        if (state && work.report) work.report(Simulation::BuildingEvent::revealed, index, plot, state);
    }
    return true;
}

} // namespace GameCore::City

namespace Simulation {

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

}

namespace GameCore::City {

// Linux XP2 RVA 0x28557c0
std::int32_t BuildQueue::GetUnitCorpsProductionCost(std::int32_t index) const {
    if (!effects.units || !Simulation::Valid(effects.units->definitions, index)) return -1;
    const auto base = effects.units->player.GetCost(index);
    const auto cost = Simulation::Add(base, base);
    return Simulation::Subtract(cost, Simulation::Multiply(GetCorpsArmiesProductionDiscount(index), Simulation::FromWhole(cost)) >> 8);
}

// Linux XP2 RVA 0x2855860
std::int32_t BuildQueue::GetUnitArmyProductionCost(std::int32_t index) const {
    if (!effects.units || !Simulation::Valid(effects.units->definitions, index)) return -1;
    const auto base = effects.units->player.GetCost(index);
    const auto cost = Simulation::Add(base, Simulation::Add(base, base));
    return Simulation::Subtract(cost, Simulation::Multiply(GetCorpsArmiesProductionDiscount(index), Simulation::FromWhole(cost)) >> 8);
}

// Linux XP2 RVA 0x28553d0
std::int32_t BuildQueue::GetUnitProductionCost(std::int32_t index, std::int32_t formation) const {
    if (!effects.units || !Simulation::Valid(effects.units->definitions, index)) return 0;
    const auto& player = effects.units->player;
    std::int32_t cost;
    switch (formation) {
    case -1: case 0: cost = player.GetCost(index); break;
    case 1: cost = GetUnitCorpsProductionCost(index); break;
    case 2: cost = GetUnitArmyProductionCost(index); break;
    default: return 0;
    }
    if (cost > 0 && effects.units->definitions[index].formation_class != 2 &&
        player.GetFavoredProductionYield() == Simulation::PurchaseYield::production) {
        cost = Simulation::Subtract(cost, Simulation::Multiply(player.GetFavoredProductionYieldModifier(), Simulation::FromWhole(cost)) >> 8);
    }
    return cost;
}

// Linux XP2 RVA 0x285a170
void BuildQueue::CheckActiveProduction() {
    if (effects.delayed_death) return;
    DoNewFrontCheck();
    CheckProduction();
}

// Linux XP2 RVA 0x285bea0
bool BuildQueue::CreateBuilding(std::int32_t index, std::int32_t plot, std::int32_t percent,
    bool replace, bool salvage) {
    const auto* production = effects.buildings;
    if (!production) return false;
    if (replace) index = Simulation::BuildBuilding(*production, index);
    if (!Simulation::Valid(production->definitions, index)) return false;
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
            if (salvage) overflow_q8 = Simulation::Add(overflow_q8, saved);
            completed = PostCreateBuilding(index, plot, *def.completion);
            const auto front = GetCurrentProductionBuilding();
            Simulation::ConstructionResults result;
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
                if (work.report) work.report(Simulation::BuildingEvent::plot_progress, index, site, percent);
            }
        }
    }
    if (recheck) CheckActiveProduction();
    return completed;
}

// Linux XP2 RVA 0x285c800
bool BuildQueue::CreateDistrict(std::int32_t index, std::int32_t plot, std::int32_t percent) {
    auto* work = effects.districts;
    if (!work || !Simulation::Valid(work->player.definitions, index) || !PreCreateDistrict(index, plot)) return false;
    if (percent < 100) {
        if (!work->GetDistrict(index)) return false;
        const auto cost = GetDistrictProductionCost(index);
        // 0x285c971 divides cost * 100 by percent, unlike the building setter.
        const auto product = static_cast<std::int32_t>(std::int64_t{cost} * 100);
        districts_q8.at(index) = percent > 0 ? Simulation::FromWhole(product / percent) : 0;
        if (work->report) work->report(Simulation::DistrictEvent::plot_progress, index, plot, std::max(0, percent));
        return false;
    }
    if (!PostCreateDistrict(index, plot, false)) return false;
    districts_q8.at(index) = 0;
    const auto front = GetCurrentProduction(Simulation::ProductionKind::district);
    if (front != -1 && !CanZoneFront(front, plot)) {
        PopFront();
        CheckProduction();
        if (work->report) work->report(Simulation::DistrictEvent::front, -1, -1, -1);
    }
    return true;
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x2422f70
void PlayerUnitProduction::ChangeProductionModifier(GameCore::UnitTypes index, int percent) {
    auto& factor = entries.at(int(index)).multiplier_q8;
    factor = Add(factor, FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x21c1290
std::int32_t PlayerUnitProduction::GetUnitProductionMultiplier(std::int32_t index) const {
    return entries.at(index).multiplier_q8;
}

}

namespace GameCore::Tag {

// Linux XP2 RVA 0x2d52630
Repository Repository::Construct(std::span<const TypeRow> types,
    std::span<const std::string> vocabularies, std::span<const TagRow> tags, std::span<const Link> links) {
    Repository result;
    result.type_names.reserve(types.size());
    result.type_details.reserve(types.size());
    result.hash_types.reserve(types.size());
    for (const auto& row : types) {
        result.hash_types.emplace_back(row.hash, static_cast<Id>(result.type_names.size()));
        result.type_names.push_back(row.name);
        result.type_details.push_back({row.hash, row.kind});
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
bool Repository::GetTypeIndex(const char* name, Id& index) const {
    const auto range = std::ranges::equal_range(type_names, name);
    if (range.empty()) return false;
    index = static_cast<Id>(range.begin() - type_names.begin());
    return true;
}

// Linux XP2 RVA 0x2d52da0
bool Repository::GetTagIndex(const char* name, Id& index) const {
    const auto range = std::ranges::equal_range(tag_names, name);
    if (range.empty()) return false;
    index = static_cast<Id>(range.begin() - tag_names.begin());
    return true;
}

// Linux XP2 RVA 0x2d52f70
bool Repository::GetTagLookupId(const char* name, Id& index) const {
    return GetTagIndex(name, index);
}

// Linux XP2 RVA 0x2d531d0
bool Repository::GetTypeIndex(Id hash, Id& index) const {
    const auto range = std::ranges::equal_range(hash_types, hash, {}, &Pair::first);
    if (range.empty()) return false;
    index = range.begin()->second;
    return true;
}

// Linux XP2 RVA 0x2d53230
std::span<const Repository::Pair> Repository::GetTypeTagRange(Id index) const {
    return std::ranges::equal_range(type_tags, index, {}, &Pair::first);
}

// Linux XP2 RVA 0x2d52ec0
std::span<const Repository::Pair> Repository::GetTagTypeRange(Id tag) const {
    return std::ranges::equal_range(tag_types, tag, {}, &Pair::first);
}

// Linux XP2 RVA 0x2d52e00
std::vector<Repository::Id> Repository::GetTaggedTypes(Id tag) const {
    const auto range = GetTagTypeRange(tag);
    std::vector<Id> hashes;
    hashes.reserve(range.size());
    for (const auto& link : range) hashes.push_back(type_details[link.second].hash);
    return hashes;
}

// Linux XP2 RVA 0x2d52f10
std::vector<Repository::Id> Repository::GetTaggedTypes(const char* tag) const {
    Id index = 0;
    if (!GetTagLookupId(tag, index)) return {};
    return GetTaggedTypes(index);
}

// Linux XP2 RVA 0x2d52f80
std::vector<Repository::Id> Repository::GetTaggedTypesByKind(Id tag, const char* kind) const {
    const auto range = GetTagTypeRange(tag);
    std::vector<Id> hashes;
    hashes.reserve(range.size());
    for (const auto& link : range) {
        const auto& type = type_details[link.second];
        if (type.kind == kind) hashes.push_back(type.hash);
    }
    return hashes;
}

// Linux XP2 RVA 0x2d530b0
std::vector<Repository::Id> Repository::GetTaggedTypesByKind(const char* tag, const char* kind) const {
    Id index = 0;
    if (!GetTagLookupId(tag, index)) return {};
    return GetTaggedTypesByKind(index, kind);
}

} // namespace GameCore::Tag

namespace Simulation {

namespace {
std::vector<GameCore::Tag::Repository::Id> TagIds(std::span<const GameCore::Tag::Repository::Pair> links) {
    std::vector<GameCore::Tag::Repository::Id> tags;
    tags.reserve(links.size());
    for (const auto& link : links) tags.push_back(link.second);
    return tags;
}
} // namespace

}

namespace GameCore::Tag {

// Linux XP2 RVA 0x2d53110
std::vector<Repository::Id> Repository::GetTypeTags(Id hash) const {
    Id index;
    if (!GetTypeIndex(hash, index)) return {};
    return Simulation::TagIds(GetTypeTagRange(index));
}

// Linux XP2 RVA 0x2d53280
std::vector<Repository::Id> Repository::GetTypeTags(const char* type) const {
    Id index = 0;
    if (!GetTypeIndex(type, index)) return {};
    return Simulation::TagIds(GetTypeTagRange(index));
}

// Linux XP2 RVA 0x2d53350
const char* Repository::GetTagName(Id tag) const {
    return tag < tag_names.size() ? tag_names[tag].c_str() : nullptr;
}

// Linux XP2 RVA 0x2d53560
std::vector<Repository::Id> Repository::GetVocabularyTags(const char* vocabulary) const {
    const auto range = std::ranges::equal_range(vocabularies, vocabulary);
    if (range.empty()) return {};
    const auto index = static_cast<Id>(range.begin() - vocabularies.begin());
    if (index == UINT32_MAX) return {};
    std::vector<Id> tags;
    tags.reserve(std::ranges::count(tag_vocabularies, index));
    for (std::size_t tag = 0; tag < tag_vocabularies.size(); ++tag) {
        if (tag_vocabularies[tag] == index) tags.push_back(static_cast<Id>(tag));
    }
    return tags;
}

// Linux XP2 RVA 0x2d53670
const char* Repository::GetTagVocabulary(Id tag) const {
    if (tag >= tag_names.size() || tag >= tag_vocabularies.size()) return nullptr;
    const Id index = tag_vocabularies[tag];
    return index == UINT32_MAX ? nullptr : vocabularies[index].c_str();
}

// Linux XP2 RVA 0x2d536f0
const char* Repository::GetTagVocabulary(const char* tag) const {
    Id index = 0;
    if (!GetTagLookupId(tag, index)) return nullptr;
    return GetTagVocabulary(index);
}

// Linux XP2 RVA 0x2d53390
bool Repository::HasTag(Id hash, Id tag) const {
    Id type;
    if (!GetTypeIndex(hash, type)) return false;
    const auto range = GetTypeTagRange(type);
    return std::ranges::find(range, tag, &Pair::second) != range.end();
}

// Linux XP2 RVA 0x2d533e0
bool Repository::HasTag(Id hash, const char* tag) const {
    Id index = 0;
    return GetTagLookupId(tag, index) && HasTag(hash, index);
}

// Linux XP2 RVA 0x2d53420
bool Repository::HasTag(Id hash, const std::string& tag) const {
    Id index = 0;
    return GetTagLookupId(tag.c_str(), index) && HasTag(hash, index);
}

// Linux XP2 RVA 0x2d53470
bool Repository::HasTag(const char* type, Id tag) const {
    Id index;
    if (!GetTypeIndex(type, index)) return false;
    const auto range = GetTypeTagRange(index);
    return std::ranges::find(range, tag, &Pair::second) != range.end();
}

// Linux XP2 RVA 0x2d534c0
bool Repository::HasTag(const char* type, const char* tag) const {
    Id index = 0;
    return GetTagLookupId(tag, index) && HasTag(type, index);
}

// Linux XP2 RVA 0x2d53510
bool Repository::HasTag(const char* type, const std::string& tag) const {
    Id index = 0;
    return GetTagLookupId(tag.c_str(), index) && HasTag(type, index);
}

} // namespace GameCore::Tag

namespace Simulation {

// Linux XP2 RVA 0x2421070
void PlayerUnitProduction::ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) {
    auto& copies = entries.at(index).extra_copies;
    copies = Add(copies, delta);
}

// Linux XP2 RVA 0x2ba60b0
void PlayerUnitProduction::ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta,
    std::span<const TrainingDefinition> definitions, const GameCore::Tag::Repository& tags) {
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x241f940
void BuildQueue::ChangeProductionModifier(BuildingTypes index, int percent) {
    auto& factor = building_multipliers_q8.at(int(index));
    factor = Simulation::Add(factor, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x241fa20
void BuildQueue::ChangeProductionModifier(DistrictTypes index, int percent) {
    auto& factor = district_multipliers_q8.at(int(index));
    factor = Simulation::Add(factor, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x241fa80
void BuildQueue::ChangeProductionModifier(ProjectTypes index, int percent) {
    if (index == ProjectTypes(-1)) return;
    auto& factor = project_multipliers_q8.at(int(index));
    factor = Simulation::Add(factor, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x241f9d0
void BuildQueue::ChangeDistrictProductionModifier(std::int32_t percent) noexcept {
    district_q8 = Simulation::Add(district_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2422310
void BuildQueue::ChangeRiverDistrictProductionModifier(std::int32_t percent) noexcept {
    river_district_q8 = Simulation::Add(river_district_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2422360
void BuildQueue::ChangeRiverWonderProductionModifier(std::int32_t percent) noexcept {
    river_wonder_q8 = Simulation::Add(river_wonder_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x24232e0
void BuildQueue::ChangeWonderProductionModifier(std::int32_t percent) noexcept {
    wonder_q8 = Simulation::Add(wonder_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2428300
void BuildQueue::ChangeBuildingProductionModifier(std::int32_t percent) noexcept {
    building_q8 = Simulation::Add(building_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2428340
void BuildQueue::ChangeBuildingNonWonderProductionModifier(std::int32_t percent) noexcept {
    non_wonder_q8 = Simulation::Add(non_wonder_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x24283a0
void BuildQueue::ChangeCityUnitProductionModifier(std::int32_t percent) noexcept {
    city_unit_q8 = Simulation::Add(city_unit_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242ad80
void BuildQueue::ChangeAdjacentCityRiverBuildingProductionModifier(std::int32_t percent) noexcept {
    adjacent_city_river_building_q8 = Simulation::Add(adjacent_city_river_building_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242add0
void BuildQueue::ChangeAdjacentCityRiverDistrictProductionModifier(std::int32_t percent) noexcept {
    adjacent_city_river_district_q8 = Simulation::Add(adjacent_city_river_district_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242b630
void BuildQueue::ChangeDistrictAdjacentNaturalWonderProductionModifier(int percent, FeatureTypes feature) {
    auto& factor = district_feature_multipliers_q8.at(int(feature));
    factor = Simulation::Add(factor, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x285f600
std::int32_t BuildQueue::GetBuildingProductionMultiplier(std::int32_t index) const {
    return building_multipliers_q8.at(index);
}

// Linux XP2 RVA 0x285f5e0
std::int32_t BuildQueue::GetBuildingNonWonderProductionModifier() const noexcept {
    return non_wonder_q8;
}

// Linux XP2 RVA 0x285f880
std::int32_t BuildQueue::GetAdjacentCityRiverBuildingProductionMultiplier() const noexcept {
    return adjacent_city_river_building_q8;
}

// Linux XP2 RVA 0x289c270
std::int32_t BuildQueue::GetCityUnitProductionModifier() const noexcept {
    return city_unit_q8;
}

// Linux XP2 RVA 0x289c2a0
std::int32_t BuildQueue::GetDistrictProductionModifier() const noexcept {
    return district_q8;
}

// Linux XP2 RVA 0x289c2d0
std::int32_t BuildQueue::GetBuildingProductionModifier() const noexcept {
    return building_q8;
}

// Linux XP2 RVA 0x28527b0
std::int32_t BuildQueue::GetAdjacentCityRiverBuildingProductionMultiplierCalculated(std::int32_t index) const {
    const auto multiplier = GetAdjacentCityRiverBuildingProductionMultiplier();
    if (multiplier <= Simulation::one || !effects.districts) return Simulation::one;
    const auto& work = *effects.districts;
    const auto& map = work.world.map;
    const auto* plot = map.GetPlot(GetConstructionPlot(index));
    if (!plot || !map.GetPlot(work.center) || map.GetPlotDistance(work.center, plot->index) != 1) return Simulation::one;
    const auto direction = map.GetDirectionToPlot(work.center, plot->index);
    return work.river_crossing && work.river_crossing(direction) ? multiplier : Simulation::one;
}

// Linux XP2 RVA 0x241ff60
void BuildQueue::ChangeProductionModifier(UnitTypes index, int percent) {
    auto& modifier = unit_modifiers.at(int(index)).production_q8;
    modifier = Simulation::Add(modifier, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x2420040
void BuildQueue::ChangeCorpsArmiesProductionDiscount(UnitTypes index, int percent) {
    auto& discount = unit_modifiers.at(int(index)).formation_discount_q8;
    discount = Simulation::Add(discount, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x242b4a0
void BuildQueue::ChangeStrategicResourceRequirementModifier(std::int32_t percent) noexcept {
    strategic_resource_modifier_q8 = Simulation::Add(strategic_resource_modifier_q8, Simulation::FromPercent(percent, 0.0f));
}

// Linux XP2 RVA 0x28588b0
void BuildQueue::ChangeExtraUnitCopy(std::int32_t index, std::int32_t delta) noexcept {
    if (static_cast<std::size_t>(index) < unit_modifiers.size()) {
        auto& copies = unit_modifiers[index].extra_copies;
        copies = Simulation::Add(copies, delta);
    }
}

// Linux XP2 RVA 0x28588f0
void BuildQueue::ChangeExtraUnitCopyTag(std::string tag, std::int32_t delta) {
    const auto* training = effects.units;
    if (!training || !training->tags) throw std::invalid_argument("missing unit tag repository");
    for (std::size_t i = 0; i < training->definitions.size(); ++i) {
        if (!training->tags->HasTag(training->definitions[i].type.c_str(), tag)) continue;
        auto& copies = unit_modifiers.at(i).extra_copies;
        copies = Simulation::Add(copies, delta);
    }
}

// Linux XP2 RVA 0x2858990
std::int32_t BuildQueue::GetExtraUnitCopy(std::int32_t index) const {
    if (static_cast<std::size_t>(index) >= unit_modifiers.size()) return 0;
    const auto owner = effects.units ? effects.units->player.GetExtraUnitCopy(index) : 0;
    return Simulation::Add(owner, unit_modifiers[index].extra_copies);
}

// Linux XP2 RVA 0x2852450
std::int32_t BuildQueue::GetUnitProductionMultiplier(std::int32_t index) const {
    const auto owner = effects.units ? effects.units->player.GetUnitProductionMultiplier(index) : Simulation::one;
    return Simulation::Add(owner, unit_modifiers.at(index).production_q8);
}

// Linux XP2 RVA 0x28524c0
std::int32_t BuildQueue::GetUnitResourceCost(std::int32_t index, std::int32_t formation) const {
    const auto* training = effects.units;
    if (!training || static_cast<std::size_t>(index) >= training->definitions.size() ||
        training->definitions[index].strategic_resource < 0) return 0;
    auto cost = training->player.GetResourceCost(index, formation);
    if (formation == 1 || formation == 2) {
        const auto discount = GetCorpsArmiesProductionDiscount(index);
        cost = Simulation::Subtract(cost, Simulation::Multiply(discount, Simulation::FromWhole(cost)) >> 8);
    }
    const auto reduction = Simulation::Multiply(strategic_resource_modifier_q8, Simulation::FromWhole(cost));
    // FixedPointT::Round adds fraction bit 7 to the arithmetic whole part.
    return std::max(1, Simulation::Subtract(cost, (reduction >> 8) + ((reduction >> 7) & 1)));
}

// Linux XP2 RVA 0x285a1a0
void BuildQueue::RemoveReservedResources(const BuildQueueNode* node) {
    if (!node) return;
    if (node->item.kind == Simulation::ProductionKind::building && effects.buildings) {
        const auto index = node->GetBuildingType();
        const auto& production = *effects.buildings;
        if (!production.major || !Simulation::Valid(production.definitions, index) || HasProductionProgress(node->item)) return;
        const auto* completion = production.definitions[index].completion;
        if (completion && completion->work) {
            Simulation::ForBuildingCosts(*completion->work, index, [](auto& stock, auto resource, auto amount) {
                stock.ChangeReservedResourceAmount(resource, Simulation::Subtract(0, amount));
            });
        }
        return;
    }
    if (node->item.kind == Simulation::ProductionKind::project && effects.projects) {
        const auto index = node->GetProjectType();
        if (index != -1 && effects.projects->major && !HasProductionProgress(node->item)) {
            Simulation::ForProjectCosts(*effects.projects, index, [](auto& stock, auto resource, auto amount) {
                stock.ChangeReservedResourceAmount(resource, Simulation::Subtract(0, amount));
            });
        }
        return;
    }
    const auto* training = effects.units;
    if (node->item.kind != Simulation::ProductionKind::unit || !training) {
        if (effects.release_reservation) effects.release_reservation(*node);
        return;
    }
    const auto index = node->item.index;
    if (!training->major || HasProductionProgress(node->item) ||
        static_cast<std::size_t>(index) >= training->definitions.size()) return;
    const auto resource = training->definitions[index].strategic_resource;
    if (resource < 0) return;
    const auto amount = GetUnitResourceCost(index, node->formation);
    Simulation::UnitResources(*training).ChangeReservedResourceAmount(resource, Simulation::Subtract(0, amount));
}

} // namespace GameCore::City

namespace Simulation {

namespace {
// Share the table with starting grants and placement when the player exists.
std::vector<std::int32_t>& BuildUnits(const UnitTraining& training) {
    const auto* live = training.creation;
    return live ? live->grants.players.at(live->owner).build_units : training.player.build_units;
}

bool KnowsTech(const UnitTraining& training, std::int32_t id) {
    const auto* live = training.creation;
    if (live) return live->grants.players.at(live->owner).techs.HasTech(live->grants.techs, id);
    return training.has_tech && training.has_tech(id);
}

bool KnowsCivic(const UnitTraining& training, std::int32_t id) {
    const auto* live = training.creation;
    if (live) return live->grants.players.at(live->owner).culture.HasCivic(live->grants.civics, id);
    return training.has_civic && training.has_civic(id);
}

std::uint32_t TrainingProperty(std::uint32_t level) {
    switch (level) {
    case Initialization::major: return 0x029fc499;
    case Initialization::barbarian: return 0x36816838;
    case Initialization::free_cities: return 0xa536e7ce;
    case Simulation::Religion::minor_level: return 0xcfccbbbe;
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
        if (!(traits.level == Initialization::barbarian && def.allow_barbarians) &&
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x285fb30
std::int32_t BuildQueue::GetCorpsArmiesProductionDiscount(std::int32_t index) const {
    return unit_modifiers.at(index).formation_discount_q8;
}

// Linux XP2 RVA 0x2855cf0
bool BuildQueue::IsValidDomainForUnit(std::int32_t index) const {
    const auto* training = effects.units;
    if (!training || !Simulation::Valid(training->definitions, index)) return false;
    if (training->definitions[index].domain != 0) return true;
    if (training->creation)
        return training->creation->CanBuildUnitsOfDomain(effects.districts, 0, training->sea_domain_valid);
    return (effects.districts && effects.districts->HasDistrictOfMilitaryDomain(0)) ||
           training->sea_domain_valid;
}

// Linux XP2 RVA 0x24214e0
void Buildings::ChangeNumUnitsSupported(std::int32_t index, std::int32_t delta) {
    auto& count = entries.at(index).units_supported;
    count = static_cast<std::int16_t>(count + static_cast<std::int16_t>(delta));
}

// Linux XP2 RVA 0x1fe2700
std::int32_t Buildings::GetNumUnitsSupported(std::int32_t index) const {
    return entries.at(index).units_supported;
}

} // namespace GameCore::City

namespace Simulation {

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

}

namespace GameCore::City {

// Linux XP2 RVA 0x28860b0
bool Districts::IsOccupiedByEnemy(const Simulation::DistrictWork* district) const {
    if (!district) return false;
    if (district_occupied) return district_occupied(district->GetType());
    return occupied_by_enemy && occupied_by_enemy(district->plot, true);
}

// Linux XP2 RVA 0x2886040
bool Districts::IsOccupiedByEnemy(std::int32_t index) const {
    return IsOccupiedByEnemy(GetDistrict(index, false));
}

} // namespace GameCore::City

namespace Simulation {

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
bool TrainingBuilding(const GameCore::City::BuildQueue& queue, const UnitTraining& training,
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
std::int32_t OtherUnits(const GameCore::City::BuildQueue& queue, const CityTraining* live, std::int32_t index) {
    if (!live) return 0;
    std::vector<Stats::Unit> units;
    for (const auto& [id, unit] : live->grants.players.at(live->owner).units) {
        units.push_back({unit.health, unit.type, -1, 0, 0, 0, 0, unit.levied, unit.military_formation == -1});
    }
    const auto cities = live->stats.cities;
    const GameCore::Player::Stats stats{live->stats.treasury, live->stats.congress, units, cities};
    const auto count = stats.GetNumUnitsOfType(index, 0, false, true);
    if (queue.GetCurrentProduction(ProductionKind::unit) == index &&
        std::ranges::any_of(cities, [&](const auto* c) { return &c->queue == &queue; })) return Subtract(count, 1);
    return count;
}

bool TrainingSite(const GameCore::City::BuildQueue& queue, const UnitTraining& training, const TrainingDefinition& def,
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
                    Simulation::Movement::Plot plot{};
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

}

namespace GameCore::City {

// Queued and purchase calls set the same stock bypass.
// Linux XP2 RVA 0x2851040
bool BuildQueue::CanTrain(std::int32_t index, std::int32_t formation, bool queued,
    bool skip_stock_check, bool preview, bool ignore_prerequisites, Simulation::ProductionDiagnostics* diagnostics) const {
    const auto* training = effects.units;
    if (!training || effects.delayed_death || !training->CanEverTrain(index) ||
        training->player.IsBuildDisabled(index) || !IsValidDomainForUnit(index)) return false;
    const auto& def = training->definitions[index];
    if (def.major_only && !training->major) return false;
    if (!ignore_prerequisites && !training->HasPrerequisites(def)) return false;
    if (training->IsUnitObsolete(index) && !ignore_prerequisites) return false;
    for (const auto upgrade : def.upgrades) {
        if (!Simulation::Valid(training->definitions, upgrade)) continue;
        const auto replacement = training->HasAvailableReplacementForUnit(upgrade);
        const auto target = replacement == -1 ? upgrade : replacement;
        const auto& next = training->definitions[target];
        const bool tech = next.technology == -1 || Simulation::KnowsTech(*training, next.technology);
        const bool civic = next.civic == -1 || Simulation::KnowsCivic(*training, next.civic);
        if (!training->CanEverTrain(target) || !tech || !civic || !training->major) continue;
        if (next.strategic_resource == -1 || CanIgnoreStrategicResourceRequirements()) return false;
        const auto owned = Simulation::UnitResources(*training).GetResourceAmount(
            next.strategic_resource, Simulation::ResourceOwnership::Owned, true);
        if (owned >= GetUnitResourceCost(target, formation)) return false;
    }
    if (!ignore_prerequisites && !Simulation::TrainingBuilding(*this, *training, index, def)) return false;
    const auto* grants = training->creation ? &training->creation->grants :
        parent && parent->districts.world ? &parent->districts.world->grants : nullptr;
    if (const auto* heroes = Simulation::Heroes::ForTraining(grants)) {
        if (heroes->GetUnitHeroClassType(index) != -1 &&
            (!parent || !heroes->CanTrain(GetCity(), index, preview, diagnostics))) return false;
    } else if (grants && Simulation::Valid(grants->types, index) &&
               std::ranges::find(grants->hero_types, grants->types[index].hash) != grants->hero_types.end()) {
        // A standalone roster can identify the class but has no claimant or recall state.
        return false;
    }
    if (!Simulation::TrainingReligion(*training, index, def)) return false;
    const auto& player = training->player;
    if (def.spy) {
        const auto capacity = player.GetSpyCapacity();
        auto count = Simulation::OtherUnits(*this, training->creation, index);
        if (player.espionage) count = Simulation::Add(count, static_cast<std::int32_t>(player.espionage->GetNumSpiesOffMap()));
        if (capacity <= count) return false;
    }
    if (preview || ignore_prerequisites) return true;
    if (training->requirements && !training->requirements(index, formation, queued)) return false;
    if (def.trader && player.free_cities) return false;
    if (def.trader && (!player.trade || player.trade->capacity <= Simulation::OtherUnits(*this, training->creation, index)))
        return Simulation::Reject(diagnostics, "LOC_UNIT_TRAIN_FULL_TRADE_ROUTE_CAPACITY");
    if (!Simulation::TrainingSite(*this, *training, def, diagnostics)) return false;
    auto minimum = def.prerequisite_population;
    if (def.population_cost && *def.population_cost >= minimum) minimum = Simulation::Add(*def.population_cost, 1);
    if (training->city && training->city->GetPopulation() < minimum)
        return Simulation::Reject(diagnostics, "LOC_UNIT_TRAIN_REQUIRES_POPULATION", {minimum});
    if (training->major && !CanIgnoreStrategicResourceRequirements() && def.strategic_resource >= 0 &&
        !queued && !skip_stock_check && !HasProductionProgress({Simulation::ProductionKind::unit, index})) {
        const auto cost = GetUnitResourceCost(index, formation);
        const auto owned = Simulation::UnitResources(*training).GetResourceAmount(
            def.strategic_resource, Simulation::ResourceOwnership::Owned, true);
        if (Simulation::Subtract(cost, owned) > 0) return Simulation::Shortage(diagnostics,
            "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT_PARTIAL", "LOC_UNIT_TRAIN_REQUIRES_RESOURCE_AMOUNT",
            def.strategic_resource, cost, owned);
    }
    if (def.combat <= 0) return formation == -1 || formation == 0;
    const bool corps = def.can_form_military_formation && training->corps_command &&
        training->CanFormMilitaryFormation(def.domain, 1) && GetCorpsArmiesProductionDiscount(index) > 0;
    if (corps && diagnostics) diagnostics->values[Simulation::ProductionDiagnostics::corps] = true;
    const bool army = def.can_form_military_formation && training->army_command &&
        training->CanFormMilitaryFormation(def.domain, 2) && GetCorpsArmiesProductionDiscount(index) > 0;
    if (army && diagnostics) diagnostics->values[Simulation::ProductionDiagnostics::army] = true;
    return (formation != 1 || corps) && (formation != 2 || army);
}

// Linux XP2 RVA 0x285abd0
bool BuildQueue::OnNewFrontUnit() {
    const auto* training = effects.units;
    if (!training || !Front() || Front()->item.kind != Simulation::ProductionKind::unit) return false;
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
            auto& resources = Simulation::UnitResources(*training);
            const auto amount = GetUnitResourceCost(index, formation);
            if (resources.GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true) < amount) {
                // This rejection uses the underlying queue, bypassing reservation release.
                entries.erase(entries.begin());
                if (!entries.empty()) pending_front = true;
                accepted = false;
            } else {
                resources.ChangeReservedResourceAmount(resource, amount);
            }
        }
    }
    if (training->report) training->report(Simulation::UnitProductionEvent::front, index, formation);
    return accepted;
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x1fe4b40
const BuildParameters* CityBuildOperation::GetParameters(const GameCore::City::Operations::Operation& request) {
    return request.parameters.get();
}

// Linux XP2 RVA 0x1fe57b0
BuildParameters* CityBuildOperation::EditParameters(BuildRequest& request) {
    return request.parameters.get();
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x1fe4b50
std::int32_t BuildQueueNode::GetUnitType() const noexcept {
    return Type(Simulation::ProductionKind::unit);
}

// Linux XP2 RVA 0x2775510
std::int32_t BuildQueueNode::GetMilitaryFormationType() const noexcept {
    return formation;
}

// Linux XP2 RVA 0x2775520
std::int32_t BuildQueueNode::GetLocation() const noexcept {
    return plot;
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x28228c0
std::shared_ptr<BuildParameters> CityBuildOperation::MakeParameters() {
    return std::shared_ptr<BuildParameters>(new BuildParameters);
}

}

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x28215e0
void BaseHandler::Register(std::int32_t id) {
    type = id;
}

// Linux XP2 RVA 0x28216b0
std::int32_t BaseHandler::GetType() const {
    return type;
}

// Linux XP2 RVA 0x28216c0
std::uint32_t BaseHandler::GetHash() const {
    return hash;
}

} // namespace GameCore::City::Operations

namespace Simulation {

// Linux XP2 RVA 0x28219a0
void CityBuildOperation::RegisterBase(GameCore::City::Operations::Manager& manager) {
    manager.Register(GameCore::City::Operations::Build::Create());
}

// Linux XP2 RVA 0x2824300
void CityBuildOperation::RegisterXP2(GameCore::City::Operations::Manager& manager) {
    manager.Register(GameCore::City::Operations::XP2::Build::Create());
}

}

namespace GameCore::City::Operations {

// Local binding. XP2 InitializeComponents registers both handlers in order
// after the manager has initialized (0x2d77dae, 0x2d77db3).
Manager::Manager(const GameCore::Phase::Processor& turns, std::int32_t owner, bool paused)
    : turns(&turns), owner(owner), paused(paused) {
    Initialize();
    Simulation::CityBuildOperation::RegisterBase(*this);
    Simulation::CityBuildOperation::RegisterXP2(*this);
}

const GameCore::Phase::Processor& Manager::Turns() const {
    if (!turns) throw std::logic_error("unbound city operation manager");
    return *turns;
}

// Linux XP2 RVA 0x2823400
Manager::Manager() = default;

// Linux XP2 RVA 0x2822b30
const Manager* Manager::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Manager*>(game.GetComponentByIndex(game.city_operations_index));
}

// Linux XP2 RVA 0x2822b50
Manager* Manager::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Manager*>(game.EditComponentByIndex(game.city_operations_index));
}

// Linux XP2 RVA 0x2822b70
void Manager::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory factory) {
    game.city_operations_index = game.RegisterComponent(name, std::move(factory));
    game.city_operations_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x2822bf0
std::unique_ptr<Manager> Manager::CreateComponent() {
    return std::make_unique<Manager>();
}

// Linux XP2 RVA 0x2822d80
void Manager::Reset() {}

// Linux XP2 RVA 0x2822d90
void Manager::RegisterOperations() {}

// Linux XP2 RVA 0x2822da0
void Manager::UnregisterOperations() {}

// Linux XP2 RVA 0x2822cd0
void Manager::Initialize() {
    Uninitialize();
    handlers_.reserve(1);
    RegisterParameters();
    RegisterOperations();
}

// Linux XP2 RVA 0x2822d10
void Manager::Uninitialize() {
    UnregisterOperations();
    handlers_.clear();
    types_.clear();
}

// Linux XP2 RVA 0x2823110
void Manager::Register(std::unique_ptr<BaseHandler> handler) {
    for (auto& current : handlers_) {
        if (current->GetHash() != handler->GetHash()) continue;
        const auto id = static_cast<std::int32_t>(&current - handlers_.data());
        current.reset();
        current = std::move(handler);
        current->Register(id);
        return;
    }
    const auto id = static_cast<std::int32_t>(handlers_.size());
    handler->Register(id);
    handlers_.push_back(std::move(handler));
    types_[handlers_.back()->GetHash()] = id;
}

// Linux XP2 RVA 0x2822db0
BaseHandler* Manager::GetHandler(std::int32_t id) {
    return Simulation::Valid(handlers_, id) ? handlers_[id].get() : nullptr;
}

// Linux XP2 RVA 0x2822dc0
const BaseHandler* Manager::GetHandler(std::int32_t id) const {
    return Simulation::Valid(handlers_, id) ? handlers_[id].get() : nullptr;
}

// Linux XP2 RVA 0x2822dd0
BaseHandler* Manager::GetHandlerFromHash(std::uint32_t hash) {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2822e00
const BaseHandler* Manager::GetHandlerFromHash(std::uint32_t hash) const {
    const auto id = GetHandlerIDFromHash(hash);
    return id == -1 ? nullptr : GetHandler(id);
}

// Linux XP2 RVA 0x2822e30
std::int32_t Manager::GetHandlerIDFromHash(std::uint32_t hash) const {
    const auto it = types_.find(hash);
    return it == types_.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2822e90
std::uint32_t Manager::GetHash(std::int32_t type) const {
    if (const auto* handler = GetHandler(type)) return handler->GetHash();
    const auto hash = static_cast<std::uint32_t>(type);
    return types_.contains(hash) ? hash : UINT32_MAX;
}

} // namespace GameCore::City::Operations

namespace Simulation {

// Linux XP2 RVA 0x2821c80
std::int32_t CityBuildOperation::GetOperationType() const {
    if (!manager) return 0;
    const auto* handler = manager->GetHandlerFromHash(hash);
    return handler ? handler->GetType() : -1;
}

}

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x2823200
void Manager::RegisterParameters() {
    using GameCore::Utilities::RegisterAlias;
    RegisterAlias(0xc65a8ea6, 0x353b9141);
    RegisterAlias(0x97b20a17, 0xa5a7832f);
    RegisterAlias(0xb5361112, 0x1e69f64f);
    RegisterAlias(0x5fae19ef, 0x532632cb);
    RegisterAlias(0x8ec26d13, 0x7293d51a);
    RegisterAlias(0xa803a54b, 0x8a9f4b26);
    RegisterAlias(0x7ec3eadf, 0xa155e5a5);
    RegisterAlias(0x053af4ae, 0xf89ea4e0);
    RegisterAlias(0x9d2d8804, 0x82cea4b3);
    RegisterAlias(0xac2fdc09, 0x4d2ec9a8);
    RegisterAlias(0x2ebeeed3, 0x7da325d4);
    RegisterAlias(0xd6587e0d, 0x54a00937);
    RegisterAlias(0xa03d9c9a, 0xf0f31c16);
    RegisterAlias(0x7d835547, 0x4f96dc7f);
    RegisterAlias(0x53777b05, 0xea9d0af0);
    RegisterAlias(0x53777b05, 0x484dc9b4);
    RegisterAlias(0x53777b05, 0x7323e97c);
    RegisterAlias(0x4a6c4a44, 0xf3863bb1);
    RegisterAlias(0x4a6c4a44, 0x3f4af922);
    RegisterAlias(0x4a6c4a44, 0x0424d9ea);
    RegisterAlias(0x24704b93, 0x9d9a3a66);
    RegisterAlias(0x3d6b7ad2, 0x84810b27);
    RegisterAlias(0xd6ee6f87, 0x112f164d);
    RegisterAlias(0xd6ee6f87, 0x2e1d11eb);
    RegisterAlias(0x438a2440, 0x9c78a6ae);
    RegisterAlias(0x438a2440, 0x71a007f4);
    RegisterAlias(0x1a446f19, 0x662826db);
    RegisterAlias(0xfb364325, 0xeb7f9638);
    RegisterAlias(0x3fefdf17, 0x733ab34b);
    RegisterAlias(0x3fefdf17, 0xe6a5c8b7);
    RegisterAlias(0x7b21f796, 0xef69b40c);
    RegisterAlias(0x7b21f796, 0xbca42673);
    RegisterAlias(0xf345df89, 0x043d83dd);
    RegisterAlias(0xc39d90f3, 0x986e849a);
}

// Linux XP2 RVA 0x2821650
bool BaseHandler::MakeRequest(const Data::TypedVariantMap& fields,
    Simulation::BuildRequest& request) const {
    request.operation = GetType();
    if (const auto* flags = Utilities::FindVariant(fields, 0xc65a8ea6))
        request.flags = static_cast<std::uint32_t>(flags->bits);
    return true;
}

// Linux XP2 RVA 0x2823070
bool Manager::MakeParameters(Simulation::BuildRequest& request) const {
    if (request.operation == -1 || !GetHandler(request.operation)) return false;
    const auto subtype = request.parameters ? request.parameters->item.kind : static_cast<Simulation::ProductionKind>(-1);
    request.parameters = build.MakeParameters();
    request.parameters->item.kind = subtype;
    return true;
}

// Linux XP2 RVA 0x28230f0
bool Manager::MakeParameters(std::int32_t type, Simulation::BuildRequest* request) const {
    if (!request) return false;
    request->operation = type;
    return MakeParameters(*request);
}

// Linux XP2 RVA 0x2823020
bool Manager::MakeRequest(std::uint32_t hash, const GameCore::City::BuildQueue& queue, const GameCore::Map::IInstance& map,
    const Data::TypedVariantMap& fields, Simulation::BuildRequest& request) const {
    request.operation = GetHandlerIDFromHash(hash);
    if (request.operation == -1) return false;
    const auto* handler = GetHandler(request.operation);
    if (!handler) return false;
    if (handler->GetHash() == Simulation::CityBuildOperation::hash) return build.MakeRequest(queue, map, fields, request);
    return handler->MakeRequest(fields, request);
}

} // namespace GameCore::City::Operations

namespace Simulation {

namespace {
// DefinitionCollectionWithTypeIndex::Find tries a direct unsigned index
// before looking up a type hash. The loaded spans are in collection order.
std::int32_t FindDefinition(const auto& rows, std::uint32_t key, auto hash) {
    if (key < rows.size()) return static_cast<std::int32_t>(key);
    const auto it = std::ranges::find(rows, key, hash);
    return it == rows.end() ? -1 : static_cast<std::int32_t>(it - rows.begin());
}

std::int32_t FindProduction(const GameCore::City::BuildQueue& queue, ProductionKind kind, std::uint32_t key) {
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

bool DecodeMode(const Data::TypedVariantMap& fields, BuildRequest& request) {
    using Mode = BuildInsertMode;
    const auto value = GameCore::Utilities::FindVariant(fields, 0xac2fdc09);
    if (!value) return true;
    std::uint32_t index_key = 0x2ebeeed3;
    switch (static_cast<std::uint32_t>(value->AsInt())) {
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
    const auto index = GameCore::Utilities::FindVariant(fields, index_key);
    if (!index) return false;
    request.index = index->AsInt();
    if (request.mode == Mode::swap || request.mode == Mode::move) {
        const auto source = GameCore::Utilities::FindVariant(fields, 0xd6587e0d);
        if (!source) return false;
        request.source = source->AsInt();
    }
    return true;
}
} // namespace

// Linux XP2 RVA 0x2821cb0
bool CityBuildOperation::MakeRequest(const GameCore::City::BuildQueue& queue, const GameCore::Map::IInstance& map,
    const Data::TypedVariantMap& fields, BuildRequest& request) const {
    if (!manager) return false;
    const auto* handler = manager->GetHandlerFromHash(hash);
    if (!handler) return false;
    handler->MakeRequest(fields, request);
    if (!manager->MakeParameters(request)) return false;
    auto& node = *EditParameters(request);
    const auto get = [&](auto key) { return GameCore::Utilities::FindVariant(fields, key); };
    const auto* modifiers = get(0x97b20a17);
    node.SetModifiers(modifiers ? modifiers->AsUnsigned() : 0);
    if (!DecodeMode(fields, request)) return false;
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
        const Data::TypedVariant* value = nullptr;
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
            node.item.index = FindProduction(queue, ProductionKind::building, value->AsUnsigned());
            if (node.item.index != -1) node.item.kind = ProductionKind::building;
            else {
                node.item.index = FindProduction(queue, ProductionKind::unit, value->AsUnsigned());
                if (node.item.index != -1) node.item.kind = ProductionKind::unit;
            }
        } else {
            node.item.index = FindProduction(queue, node.item.kind, value->AsUnsigned());
        }
        if (node.item.index == -1) return false;
        const auto* formation = node.item.kind == ProductionKind::unit ? get(0x7ec3eadf) : nullptr;
        node.formation = formation ? formation->AsInt() : 0;
    }
    if (const auto x = get(0x53777b05)) {
        if (const auto y = get(0x4a6c4a44)) {
            node.SetLocation({x->AsInt(), y->AsInt()}, map);
        }
    }
    return true;
}

static bool SetBuildParameters(const CityBuildOperation& build, BuildRequest& request, GameCore::City::BuildQueueNode node) {
    const auto type = build.GetOperationType();
    if (type == -1) return false;
    request.operation = type;
    request.parameters = build.MakeParameters();
    GameCore::City::BuildQueueNode& parameters = *build.EditParameters(request);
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
static bool QueueEdit(const GameCore::City::BuildQueueNode& node) {
    const auto type = static_cast<std::int32_t>(node.item.kind);
    return type >= 7 && type <= 9;
}

namespace {
bool CheckBuild(const GameCore::City::BuildQueue& queue, const BuildRequest& request, bool preview,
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
bool CityBuildOperation::CanStartBase(const GameCore::City::BuildQueue& queue, const BuildRequest& request,
    bool preview, ProductionDiagnostics* diagnostics) const {
    return CheckBuild(queue, request, preview, diagnostics, false);
}

// Linux XP2 RVA 0x28244f0
bool CityBuildOperation::CanStart(const GameCore::City::BuildQueue& queue, const BuildRequest& request,
    bool preview, ProductionDiagnostics* diagnostics) const {
    return CheckBuild(queue, request, preview, diagnostics, true);
}

// The two Start bodies revalidate with formation zero and without the
// XP2 yield ban, even though insertion retains the original formation.
// Linux XP2 RVA 0x2821a30
bool CityBuildOperation::StartBase(GameCore::City::BuildQueue& queue, const BuildRequest& request) const {
    return CheckBuild(queue, request, false, nullptr, false) &&
        queue.AddOrder(request);
}

// Linux XP2 RVA 0x28243c0
bool CityBuildOperation::Start(GameCore::City::BuildQueue& queue, const BuildRequest& request) const {
    return CheckBuild(queue, request, false, nullptr, false) &&
        queue.AddOrder(request);
}

}

namespace GameCore::City::Operations {

// Linux XP2 RVA 0x2822f60
bool Manager::CanStart(const GameCore::City::BuildQueue& queue, const Simulation::BuildRequest& request,
    bool preview, Simulation::ProductionDiagnostics* diagnostics) const {
    if (!turns || owner < 0) return false;
    const auto& player = turns->players.at(owner);
    if (!preview) {
        if (player.IsTurnActive() && !turns->IsAllowStrategicCommands(owner)) return false;
        if (player.human && paused) return false;
    }
    const auto* handler = dynamic_cast<const GameCore::City::Operations::Build*>(GetHandler(request.operation));
    return handler && handler->CanStart(build, queue, request, preview, diagnostics);
}

// The separate mode argument is unused. Look the handler up again after
// validation as a bound query can change the registry.
// Linux XP2 RVA 0x2822f10
bool Manager::Add(GameCore::City::BuildQueue& queue, const Simulation::BuildRequest& request, Simulation::BuildInsertMode) {
    if (!CanStart(queue, request)) return false;
    const auto* handler = dynamic_cast<const GameCore::City::Operations::Build*>(GetHandler(request.operation));
    return handler && handler->Start(build, queue, request);
}

} // namespace GameCore::City::Operations

namespace Simulation {

// Linux XP2 RVA 0x2955370
std::int32_t BuildingCosts::EraIndex(std::uint32_t type) const {
    const auto& eras = configuration.eras;
    if (type < eras.size()) return static_cast<std::int32_t>(type);
    if (!IsHash(type)) return -1;
    const auto match = std::ranges::find(eras, type, &Initialization::Era::type);
    return match == eras.end() ? -1 : static_cast<std::int32_t>(match - eras.begin());
}

// Linux XP2 RVA 0x2b2bed0
std::int32_t BuildingCosts::GetProductionRate() const {
    const auto key = static_cast<std::uint32_t>(EraIndex(configuration.start_era));
    const auto index = FindDefinition(configuration.start_eras, key, &GameCore::Definition::StartEra::type);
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
    if (WorkerCityID{tile.owner, tile.city_id} == city && int(terrain.manager.GetCoastalLowlandType(plot->index)) != -1)
        count = Add(count, 1);
}

}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x296c4c0
std::int32_t Manager::GetFloodBarrierCostMultiplier(const GameCore::Map::Improvement::Yields& world, Simulation::WorkerCityID city,
    std::int32_t per_tile, std::int32_t per_sea_level) const {
    std::int32_t tiles = 0;
    if (per_tile > 0) {
        const Simulation::BuildingTerrain terrain{world, GetTerrain()};
        const Simulation::CoastalBuildingCost visit{terrain, city, tiles};
        terrain.EnumerateCityCoastalLowlands(city, Simulation::CoastalBuildingCost{visit});
        tiles = Simulation::Product(tiles, per_tile);
    }
    return Simulation::Product(Simulation::Product(tiles, per_sea_level), Simulation::Add(GetSeverityForLastSeaLevelEvent(), 1));
}

} // namespace GameCore::Game::Climate

namespace Simulation {

// Resolve the expansion columns used by the production and climate adapters.
void BuildingDefinition::BindXP2(const GameCore::Definition::Building_XP2& row) noexcept {
    blocks_coastal_flooding = row.IsBlocksCoastalFlooding();
    cost_per_tile = row.GetCostMultiplierPerTile();
    cost_per_sea_level = row.GetCostMultiplierPerSeaLevel();
    nuclear_reactor = row.IsNuclearReactor();
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x2854870
std::int32_t BuildQueue::GetBuildingProductionCost(std::int32_t index, std::int32_t feature,
    std::int32_t /* resource */) const {
    const auto* production = effects.buildings;
    if (!production || !Simulation::Valid(production->definitions, index)) return -1;
    const auto& def = production->definitions[index];
    const auto* costs = production->costs;
    if (!costs) return def.rules.cost;
    if (!def.completion) throw std::invalid_argument("missing building cost and game speed");
    const auto factor = Simulation::PercentRatio(Simulation::Subtract(100, costs->GetProductionRate()));
    auto cost = def.completion->definition_cost;
    if (def.cost_per_tile > 0 && def.cost_per_sea_level > 0) {
        const auto* sites = production->wonders;
        const auto* city = sites ? &sites->city : production->city;
        const auto* climate = sites && sites->world.climate ? sites->world.climate : production->climate;
        const auto* world = sites ? &sites->world.builder.yields : effects.districts ? &effects.districts->world :
            climate ? climate->map : nullptr;
        if (!city || !world || !climate) throw std::invalid_argument("missing flood barrier cost context");
        cost = Simulation::Product(cost, climate->GetFloodBarrierCostMultiplier(*world, city->key,
            def.cost_per_tile, def.cost_per_sea_level));
    }
    cost = Simulation::AdjustWholeForGameSpeed(def.completion->economic, cost);
    cost = Simulation::Multiply(Simulation::FromWhole(cost), factor) >> 8;
    if (feature != -1 && Simulation::Valid(costs->feature_removal_counts, feature) && !costs->feature_removal_counts[feature]) {
        const auto builder = Simulation::FindProduction(*this, Simulation::ProductionKind::unit, GameCore::Utilities::MakeHash("UNIT_BUILDER"));
        if (builder != -1) cost = Simulation::Add(cost, GetUnitProductionCost(builder, 0) / 2);
    }
    return cost;
}

// Linux XP2 RVA 0x285de50
bool BuildQueue::ProductionHashToOrderType(std::uint32_t key, Simulation::ProductionKind* kind, std::int32_t* index) const {
    for (auto type : {Simulation::ProductionKind::building, Simulation::ProductionKind::unit, Simulation::ProductionKind::district, Simulation::ProductionKind::project}) {
        const auto match = Simulation::FindProduction(*this, type, key);
        if (match == -1) continue;
        if (kind) *kind = type;
        if (index) *index = match;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x285a6b0
std::uint32_t BuildQueue::NumEntries(std::uint32_t key) const {
    Simulation::ProductionItem item;
    if (!Simulation::IsHash(key) || !ProductionHashToOrderType(key, &item.kind, &item.index)) return 0;
    return NumEntries(item);
}

// Linux XP2 RVA 0x2855b80
std::int32_t BuildQueue::GetProgress(std::uint32_t key) const {
    Simulation::ProductionItem item;
    if (!ProductionHashToOrderType(key, &item.kind, &item.index)) return 0;
    return GetProgress(item);
}

// Linux XP2 RVA 0x285dd60
bool BuildQueue::HasProductionProgress(std::uint32_t key) const {
    Simulation::ProductionItem item;
    return ProductionHashToOrderType(key, &item.kind, &item.index) && HasProductionProgress(item);
}

// Linux XP2 RVA 0x2855a10
std::int32_t BuildQueue::GetPercentComplete(std::uint32_t key) const {
    Simulation::ProductionItem item;
    if (!Simulation::IsHash(key) || !ProductionHashToOrderType(key, &item.kind, &item.index)) return 0;
    switch (item.kind) {
    case Simulation::ProductionKind::building: return GetPercentComplete(item, GetBuildingProductionCost(item.index));
    case Simulation::ProductionKind::unit: return GetPercentComplete(item, GetUnitProductionCost(item.index, 0));
    case Simulation::ProductionKind::district: return GetPercentComplete(item, GetDistrictProductionCost(item.index));
    case Simulation::ProductionKind::project: return GetPercentComplete(item, GetProjectProductionCost(item.index));
    }
    return 0;
}

// Linux XP2 RVA 0x285dc00
std::int32_t BuildQueue::GetTurnsLeft(std::uint32_t key, std::uint32_t formation,
    const Simulation::CityYields& yields) const {
    Simulation::ProductionItem item;
    if (!ProductionHashToOrderType(key, &item.kind, &item.index)) return -1;
    switch (item.kind) {
    case Simulation::ProductionKind::building:
        return GetTurnsLeft(item, effects.buildings->definitions[item.index].rules,
            yields.GetProductionYield(0xd8a30267u));
    case Simulation::ProductionKind::unit: {
        const auto rate = yields.GetProductionYield(0x15d11e18u);
        const auto cost = GetUnitProductionCost(item.index, static_cast<std::int32_t>(formation));
        return GetTurnsLeft(item, {.cost = cost}, rate);
    }
    case Simulation::ProductionKind::district: return GetTurnsLeft(item, {}, yields.GetProductionYield(0x080d3734u));
    case Simulation::ProductionKind::project: return GetTurnsLeft(item, {}, yields.GetProductionYield());
    }
    return -1;
}

// Linux XP2 RVA 0x285d8a0
bool BuildQueue::CanProduce(const GameCore::City::Operations::Manager& manager, std::uint32_t hash, bool preview,
    std::int32_t plot, Simulation::ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death) return false;
    Simulation::ProductionItem item;
    if (!ProductionHashToOrderType(hash, &item.kind, &item.index)) return false;
    Simulation::BuildRequest request;
    switch (item.kind) {
    case Simulation::ProductionKind::building: manager.build.MakeBuilding(item.index, plot, request); break;
    case Simulation::ProductionKind::unit: manager.build.MakeUnit(item.index, request); break;
    case Simulation::ProductionKind::district: manager.build.MakeDistrict(item.index, plot, request); break;
    case Simulation::ProductionKind::project: manager.build.MakeProject(item.index, request); break;
    }
    return manager.CanStart(*this, request, preview, diagnostics);
}

// Linux XP2 RVA 0x285dae0
bool BuildQueue::CanProduce(const GameCore::City::Operations::Manager& manager, const Simulation::BuildRequest& request,
    bool preview, Simulation::ProductionDiagnostics* diagnostics) const {
    if (effects.delayed_death || !request.parameters) return false;
    const auto item = request.parameters->item;
    if (Simulation::FindProduction(*this, item.kind, item.index) == -1) return false;
    return manager.CanStart(*this, request, preview, diagnostics);
}

// Linux XP2 RVA 0x28525e0
bool BuildQueue::AddOrder(const Simulation::BuildRequest& request) {
    if (!request.parameters) return false;
    const auto mode = request.mode;
    if (mode >= Simulation::BuildInsertMode::remove_front && mode <= Simulation::BuildInsertMode::remove_at) {
        Remove(mode, request.index);
        return true;
    }
    // A clear callback can mutate the operation before the native copy at 0x285a818.
    if (mode == Simulation::BuildInsertMode::replace_all) Clear();
    BuildQueueNode node;
    CopyFromOperationNode(node, request);
    return AddOrder(node, mode == Simulation::BuildInsertMode::replace_all ? Simulation::BuildInsertMode::back : mode,
        request.index, request.source);
}

// Linux XP2 RVA 0x284d880
void BuildQueue::RemoveAll() {
    if (GetSize()) Clear();
}

// Linux XP2 RVA 0x285aad0
void BuildQueue::Remove(Simulation::BuildInsertMode mode, std::int32_t index) {
    const auto count = static_cast<std::int32_t>(GetSize());
    if (!count) return;
    if (count == 1) {
        RemoveAll();
    } else {
        if (mode == Simulation::BuildInsertMode::remove_back) {
            index = count; // The removal report carries the old size.
            entries.pop_back();
        } else if (mode == Simulation::BuildInsertMode::remove_front) {
            JustPopFront();
            index = 0;
        } else if (mode == Simulation::BuildInsertMode::remove_at) {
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
bool BuildQueue::AddOrder(BuildQueueNode node, Simulation::BuildInsertMode mode, std::int32_t index, std::int32_t source) {
    using Mode = Simulation::BuildInsertMode;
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
        if (index == source || !Simulation::Valid(entries, source) || !Simulation::Valid(entries, index)) return false;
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
void BuildQueue::UpdateUnitProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
    Simulation::ProgressUpdateParameters& update) {
    if (node.item.kind != Simulation::ProductionKind::unit) return;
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
    const auto government = Simulation::FromPercent(Simulation::Add(rules.government_percent, rules.unit_percent), 1.0f);
    update.multiplier_q8 = Simulation::Multiply(update.multiplier_q8, Simulation::Multiply(multiplier, government));
    if (!upgrade && !started) Simulation::ChargeForUnit(*this, index, formation);
    update.amount_q8 = Simulation::Multiply(update.amount_q8, update.multiplier_q8);
    if (upgrade) {
        const auto transferred = Simulation::Add(stored, update.amount_q8);
        if (!CanTrain(target, 0, false)) return;
        PopFront();
        // XP2 ignores the result of Add and overwrites the destination even
        // when the second queued training check removed the replacement.
        AddOrder({{Simulation::ProductionKind::unit, target}, formation}, Simulation::BuildInsertMode::front);
        units_q8[target] = transferred;
        units_q8[index] = Simulation::Subtract(units_q8[index], transferred);
        if (transferred > 0) Simulation::ChargeForUnit(*this, target, formation);
    } else {
        units_q8[index] = Simulation::Add(units_q8[index], update.amount_q8);
    }
    if (training && static_cast<std::size_t>(target) < training->definitions.size()) {
        update.type = training->definitions[target].type;
    }
    update.progress_q8 = units_q8[target];
    if (training && training->report) training->report(Simulation::UnitProductionEvent::progress, target, formation);
}

// Linux XP2 RVA 0x2858a00
bool BuildQueue::CheckIfUnitFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status) {
    status.finished = false;
    if (!Front() || Front()->item.kind != Simulation::ProductionKind::unit) return false;
    const auto index = Front()->item.index;
    status.cost = rules.cost;
    const auto* training = effects.units;
    if (static_cast<std::size_t>(index) >= units_q8.size() ||
        (training && static_cast<std::size_t>(index) >= training->definitions.size())) return false;
    status.progress_q8 = units_q8[index];
    if (status.progress_q8 < Simulation::FromWhole(status.cost)) return false;

    const auto formation = Front()->formation == -1 ? 0 : Front()->formation;
    if (training) {
        const auto& definition = training->definitions[index];
        // Each creation may change the number of extra copies.
        for (std::int64_t copy = 0; copy <= GetExtraUnitCopy(index); ++copy) {
            if (definition.formation_class && *definition.formation_class != 2) {
                Simulation::GrantCompletionYields(definition.cost, *training,
                    parent ? parent->per_unit.size() : training->yield_percent.size(),
                    [&](int yield) {
                        return parent ? parent->GetYieldPerUnitComplete(YieldTypes(yield))
                                      : training->yield_percent[yield];
                    });
            }
            const auto* live = training->creation;
            std::optional<std::uint32_t> id;
            if (live) {
                auto* unit = live->CreateUnit(training, effects.districts, index, live->center, formation, false);
                if (!unit) continue;
                id = unit->GetID();
                if (parent) {
                    auto& game = live->grants.game;
                    auto& owner = game.players.at(GetCity().GetOwner());
                    game.GetSignals().unit_created_in_city.Emit(unit, parent);
                    if (owner.player_signals)
                        owner.GetSignals().unit_created_in_city.Emit(unit, GetCity().GetID());
                }
            } else {
                id = training->CreateAtCity(index, formation, effects.districts);
            }
            if (id && training->city) {
                if (training->game_signal) training->game_signal(*id);
                if (training->player_signal) training->player_signal(*id);
            }
        }
        if (auto* city = training->city) {
            if (definition.population_cost && training->SettlerConsumesPopulation()) {
                const auto cost = std::min(*definition.population_cost, Simulation::Subtract(city->GetPopulation(), 1));
                city->ChangePopulation(Simulation::Subtract(0, cost), training->population_effects);
            }
            const auto delta = training->GetPopulationUnitCreated(index);
            if (Simulation::Add(city->GetPopulation(), delta) >= 2) {
                city->ChangePopulation(delta, training->population_effects);
            }
        }
    }
    JustPopFront();
    units_q8[index] = 0;
    previous_type_hash = rules.type_hash;
    if (training && training->report) training->report(Simulation::UnitProductionEvent::finished, index, formation);
    status.finished = true;
    return true;
}

// Linux XP2 RVA 0x284ff30
void BuildQueue::UpdateBuildingProgress(const BuildQueueNode& node, const Simulation::ProductionRules& rules,
    Simulation::ProgressUpdateParameters& update, const Simulation::BuildingCompletion* completion) {
    if (node.item.kind != Simulation::ProductionKind::building) return;
    const auto index = node.GetBuildingType();
    if (index == -1) {
        PopFront();
        return;
    }
    const bool started = buildings_q8.at(index) > 0;
    update.multiplier_q8 = Simulation::BuildingProgressMultiplier(Simulation::BuildingModifiers(*this, index, rules), *this,
        update.multiplier_q8);
    const auto* work = completion ? completion->work : nullptr;
    if (!started && !CanIgnoreStrategicResourceRequirements() && work) {
        for (const auto& row : work->costs) {
            if (row.building != index || row.resource < 0) continue;
            if (!work->resources) throw std::invalid_argument("building start cost requires resources");
            auto& resources = *work->resources;
            const auto delta = Simulation::Subtract(0, row.amount);
            resources.ChangeReservedResourceAmount(row.resource, delta);
            resources.ChangeResourceAmount(row.resource, Simulation::ResourceOwnership::Owned, delta,
                                           work->resource_effects);
            if (work->resource_effects.consume_for_building) {
                work->resource_effects.consume_for_building(row.resource, row.amount);
            }
        }
    }
    update.amount_q8 = Simulation::Multiply(update.amount_q8, update.multiplier_q8);
    buildings_q8[index] = Simulation::Add(buildings_q8[index], update.amount_q8);
    if (work) {
        if (!HasBuildingBeenPlaced(index)) PreCreateBuilding(index, -1, rules, *completion);
        const Simulation::ProductionItem item{Simulation::ProductionKind::building, index};
        const auto percent = GetPercentComplete(item, Simulation::OrderCost(*this, item, rules));
        if (work->report) work->report(Simulation::BuildingEvent::progress, index, -1, 0);
        const auto plot = GetConstructionPlot(index);
        if (percent < 100 && plot >= 0) {
            if (effects.buildings) effects.buildings->OnConstructionChanged(index, plot, percent, false);
            if (work->update) work->update(index, plot, percent);
            if (work->report) work->report(Simulation::BuildingEvent::plot_progress, index, plot, percent);
        }
        update.type = work->type;
    }
    update.progress_q8 = buildings_q8[index];
}

// Linux XP2 RVA 0x242d020
void BuildQueue::ChangeWonderAdjacentNaturalWonderProductionModifier(
    int percent, FeatureTypes feature) {
    auto& value = wonder_feature_multipliers_q8.at(int(feature));
    value = Simulation::Add(value, Simulation::FromPercent(percent, 0.0f));
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x285e5e0
void Wonders::AdjacentFeature::operator()(const Plot* plot) {
    const auto feature = world.plots.at(plot->index).feature;
    if (feature == -1) return;
    const auto factor = multipliers_q8.at(feature);
    if (factor > one) result_q8 = Multiply(result_q8, factor);
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x28525f0
bool BuildQueue::IsConstructionPlotRiver(std::int32_t index) const {
    const auto* work = effects.buildings ? effects.buildings->wonders : nullptr;
    if (!work) return false;
    const auto& world = work->world.builder.yields;
    const auto plot = GetConstructionPlot(index);
    return world.map.GetPlot(plot) && world.plots.at(plot).river;
}

// Linux XP2 RVA 0x2852660
std::int32_t BuildQueue::IsConstructionPlotValidAdjacentNaturalWonder(std::int32_t index) const {
    if (!Simulation::Valid(construction_plots, index)) return 0;
    const auto* work = effects.buildings ? effects.buildings->wonders : nullptr;
    if (!work) return Simulation::one;
    const auto& world = work->world.builder.yields;
    const auto* plot = world.map.GetPlot(GetConstructionPlot(index));
    if (!plot) return Simulation::one;
    Simulation::Wonders::AdjacentFeature visit{world, wonder_feature_multipliers_q8};
    world.map.IterateNeighbors(plot->location.x, plot->location.y, 1, std::ref(visit));
    return visit.result_q8;
}

// Linux XP2 RVA 0x2855900
std::int32_t BuildQueue::GetConstructionPlot(std::int32_t index) const noexcept {
    return static_cast<std::size_t>(index) < construction_plots.size() ? construction_plots[index] : -1;
}

// Linux XP2 RVA 0x2858710
void BuildQueue::SetConstructionPlot(std::int32_t index, std::int32_t plot) noexcept {
    if (static_cast<std::size_t>(index) < construction_plots.size()) {
        construction_plots[index] = static_cast<std::int16_t>(plot);
    }
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x2423b50
void CompletionYields::ChangeYieldPerBuildingComplete(std::int32_t yield, std::int32_t delta) {
    auto& value = Valid(buildings, yield) ? buildings[yield] : building_fallback;
    value = Add(value, delta);
}

// Linux XP2 RVA 0x2860280
std::int32_t BuildingCompletion::GetYieldPerBuildingComplete(std::int32_t yield) const noexcept {
    const auto rates = CompletionRates(*this);
    if (Valid(rates, yield)) return rates[yield];
    return completion_yields ? completion_yields->building_fallback : yield_fallback;
}

// Linux XP2 RVA 0x2bd7250
void CoastalConstruction::Changed(std::int32_t lowland, std::int32_t percent, bool started) const {
    if (climate.GetTerrain().IsSubmerged(lowland)) return;
    if (production.report_coastal) production.report_coastal(
        started ? BuildingEvent::coastal_started : BuildingEvent::coastal_progress, building, plot, lowland, percent);
}

// Linux XP2 RVA 0x2bd7510
void CoastalConstruction::Complete(std::int32_t lowland) const {
    if (climate.GetTerrain().IsSubmerged(lowland)) return;
    climate.SetProtected(lowland, true);
    if (production.report_coastal)
        production.report_coastal(BuildingEvent::coastal_started, building, plot, lowland, 100);
}

// Linux XP2 RVA 0x2bd77e0
void CoastalConstruction::Removed(std::int32_t lowland) const {
    const auto* tile = climate.GetTerrain().GetCoastalLowlands().GetCoastalLowLand(lowland);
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
    const BuildingTerrain terrain{*manager->map, manager->GetTerrain()};
    terrain.EnumerateCityCoastalLowlands(record->key, [&](PlotCoord location) {
        coast.Removed(terrain.world.map.GetPlotIndex(location));
    });
}

}

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x2df1d10
void Manager::ClearFlood(Simulation::WorkerCityID city, std::int32_t lowland) {
    if (!map || !map->map.GetPlot(lowland)) return;
    const auto& tile = map->plots.at(lowland);
    if (Simulation::WorkerCityID{tile.owner, tile.city_id} == city && GetTerrain().IsFlooded(lowland))
        SetFlooded(lowland, false);
}

// Linux XP2 RVA 0x2defd80
void Manager::ClearCoastalFlooding(const GameCore::City::Instance* record) {
    if (!record || !map) return;
    const auto city = record->key;
    const Simulation::BuildingTerrain terrain{*map, GetTerrain()};
    terrain.EnumerateCityCoastalLowlands(city, [&](Simulation::PlotCoord location) {
        ClearFlood(city, terrain.world.map.GetPlotIndex(location));
    });
}

} // namespace GameCore::Game::Climate

namespace Simulation {

// Linux XP2 RVA 0x2bd4380
void BuildingProduction::OnConstructionChanged(std::int32_t index, std::int32_t plot,
    std::int32_t percent, bool started) const {
    if (!Valid(definitions, index) || !definitions[index].blocks_coastal_flooding) return;
    const auto* record = wonders ? &wonders->city : city;
    auto* manager = wonders && wonders->world.climate ? wonders->world.climate : climate;
    if (!record || !manager || !manager->map) return;
    const CoastalConstruction coast{*this, *manager, index, plot};
    const BuildingTerrain terrain{*manager->map, manager->GetTerrain()};
    terrain.EnumerateCityCoastalLowlands(record->key, [&](PlotCoord location) {
        coast.Changed(terrain.world.map.GetPlotIndex(location), percent, started);
    });
}

// Linux XP2 RVA 0x2bd4580
void BuildingProduction::OnConstructionComplete(GameCore::City::BuildQueue& queue, std::int32_t index,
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
        manager->GetTerrain().ClearCoastalFlooding(record);
        const BuildingTerrain terrain{*manager->map, manager->GetTerrain()};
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
            world.VisitCanalConnections(queue, *site, [&](GameCore::City::Districts&, auto type, const GameCore::Map::IInstance::Plot& p) {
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

}

namespace GameCore::City {

// Linux XP2 RVA 0x2859570
bool BuildQueue::PostCreateBuilding(std::int32_t index, std::int32_t plot,
    const Simulation::BuildingCompletion& completion) {
    if (plot < 0) {
        plot = GetConstructionPlot(index);
        if (plot < 0) {
            return false;
        }
    }
    const auto* wonder = Simulation::WonderFor(*this, index);
    const auto* production = effects.buildings;
    auto* city = production && production->wonders ? &production->wonders->city :
        production ? production->city : nullptr;
    const auto* work = completion.work;
    Simulation::ValidateCompletion(index, completion, wonder);
    if (wonder) {
        if (wonder->acquire_plots) wonder->acquire_plots(wonder->free_tiles, false);
        else if (auto& game = wonder->world.builder.game; game.buyable)
            game.AcquirePlots(wonder->city, wonder->free_tiles, false);
        Simulation::GrantCompletionYields(completion.definition_cost,
            Simulation::WonderGrants{completion.economic, wonder->yield_percent, completion.grant_yield});
    } else {
        Simulation::GrantCompletionYields(completion.definition_cost, completion);
    }
    auto& buildings = completion.buildings;
    const auto* defenses = production ? production->defenses : nullptr;
    const auto* combat = city ? &city->turn.combat : production ? production->combat : nullptr;
    const auto* district = effects.districts ? Simulation::DistrictAt(*effects.districts, plot) : nullptr;
    const bool walls = production && Simulation::Valid(production->definitions, index) &&
        production->definitions[index].outer_defense_strength > 0;
    auto* attack = walls && district && district->combat && combat && defenses && defenses->find_district
        ? defenses->find_district(district->combat->id) : nullptr;
    const auto can_attack = [&] {
        return attack && attack->CanAttack(combat->GetOuterDefenseHitPoints(*defenses, buildings),
            defenses->max_ranged_strength_trained, *combat);
    };
    const bool could_attack = can_attack();
    const GameCore::Map::IInstance* map = nullptr;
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
    if (work && work->report) work->report(Simulation::BuildingEvent::plot_progress, index, plot, 100);
    // Use the same city appeal callback as building damage and repair.
    if (effects.pillage && effects.pillage->update_appeal) effects.pillage->update_appeal(plot);
    else if (effects.districts && effects.districts->update_appeal) effects.districts->update_appeal(plot);
    if (!could_attack && can_attack())
        attack->Restore(combat->GetOuterDefenseHitPoints(*defenses, buildings),
            defenses->max_ranged_strength_trained, *combat);
    if (work) {
        if (!work->visibility_disabled && work->revealed) {
            const auto state = work->revealed(plot);
            if (state && work->report) work->report(Simulation::BuildingEvent::revealed, index, plot, state);
        }
        if (work->report) work->report(Simulation::BuildingEvent::finished, index, -1, 1);
    }
    const auto location = buildings.GetBuildingLocation(index);
    auto* game = city && city->districts.world ? &city->districts.world->grants.game : nullptr;
    const auto* live = game && game->components ? GameCore::Game::Stats::Get(*game->components) : nullptr;
    if (completion.stats && (!live || completion.stats != &live->buildings))
        completion.stats->OnBuildingConstructed(index, location, true);
    if (game) game->GetSignals().building_constructed.Emit(city, index, location, true);
    if (work && work->game_constructed) work->game_constructed(index, location, true);
    if (auto* owner = Simulation::production_owner(city); owner && owner->player_signals)
        owner->GetSignals().building_created_in_city.Emit(index, city->GetID());
    if (work && work->player_constructed)
        work->player_constructed(index, city ? city->key.id : production ? production->city_id : UINT32_MAX);
    if (production) production->OnPostConstructionComplete(index, false);
    return true;
}

// Linux XP2 RVA 0x2858e80
bool BuildQueue::CheckIfBuildingFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status,
    const Simulation::BuildingCompletion* completion) {
    return CheckIfBuildingFinished(Front(), rules, status, completion);
}

// Linux XP2 RVA 0x2858e80
bool BuildQueue::CheckIfBuildingFinished(const BuildQueueNode* node, const Simulation::ProductionRules& rules,
    Simulation::BuildProgressStatus& status, const Simulation::BuildingCompletion* completion) {
    status.finished = false;
    if (!node || node->item.kind != Simulation::ProductionKind::building) return false;
    status.cost = Front() ? Simulation::OrderCost(*this, Front()->item, rules) : 0;
    const auto index = node->GetBuildingType();
    const auto* production = effects.buildings;
    if (production && !Simulation::Valid(production->definitions, index)) return false;
    if (!Simulation::Valid(buildings_q8, index)) return false;
    status.progress_q8 = buildings_q8[index];
    if (status.progress_q8 < Simulation::FromWhole(status.cost)) return false;
    const auto* def = production ? &production->definitions[index] : nullptr;
    if (!completion && def) completion = def->completion;
    if (completion && !completion->buildings.IsPillaged(index) && GetConstructionPlot(index) != -1)
        Simulation::ValidateCompletion(index, *completion, Simulation::WonderFor(*this, index));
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
bool BuildQueue::CheckIfBuildFinished(const Simulation::ProductionRules& rules, Simulation::BuildProgressStatus& status,
    const Simulation::BuildingCompletion* completion) {
    if (!Front()) return false;
    const auto item = Front()->item;
    switch (item.kind) {
    case Simulation::ProductionKind::unit: return CheckIfUnitFinished(rules, status);
    case Simulation::ProductionKind::building: return CheckIfBuildingFinished(rules, status, completion);
    case Simulation::ProductionKind::district: return CheckIfDistrictFinished(rules, status);
    case Simulation::ProductionKind::project: return CheckIfProjectFinished(rules, status);
    }
    return false;
}

// Linux XP2 RVA 0x284e030
bool BuildQueue::AddProgress(const Simulation::ProductionRules& supplied, std::int32_t amount_q8,
    std::int32_t base_q8, bool allow_overflow, const Simulation::BuildingCompletion* completion) {
    auto rules = supplied;
    const auto building = GetCurrentProductionBuilding();
    if (effects.buildings && building != -1) {
        Simulation::ConstructionResults result;
        if (!CanConstruct(building, result, true)) {
            PopFront();
            CheckProduction();
            completion = nullptr;
            if (Front()) {
                if (effects.rules_for) rules = effects.rules_for(*Front());
                else if (Front()->item.kind == Simulation::ProductionKind::building &&
                         Simulation::Valid(effects.buildings->definitions, Front()->item.index))
                    rules = effects.buildings->definitions[Front()->item.index].rules;
                else if (effects.units && effects.units->rules_for) rules = effects.units->rules_for(*Front());
                else if (!(effects.districts && Front()->item.kind == Simulation::ProductionKind::district) &&
                         !(effects.projects && Front()->item.kind == Simulation::ProductionKind::project))
                    throw std::invalid_argument("missing cost and hash after building rejection");
            }
        }
        const auto index = GetCurrentProductionBuilding();
        if (!completion && Simulation::Valid(effects.buildings->definitions, index))
            completion = effects.buildings->definitions[index].completion;
    }
    Simulation::ValidateFront(*this, rules, completion);
    if (entries.empty()) {
        if (allow_overflow) {
            overflow_q8 = Simulation::Add(overflow_q8, base_q8);
        }
        CheckProduction();
        return false;
    }

    const auto front = *Front();
    const auto item = front.item;
    const auto cost = Simulation::FromWhole(Simulation::OrderCost(*this, item, rules));
    const auto remaining = std::max(0, Simulation::Subtract(cost, GetCurrentBuildProgress()));
    Simulation::ProgressUpdateParameters update;
    update.amount_q8 = Simulation::Add(amount_q8, overflow_q8);
    if (item.kind == Simulation::ProductionKind::unit) {
        UpdateUnitProgress(front, rules, update);
    } else if (item.kind == Simulation::ProductionKind::building) {
        UpdateBuildingProgress(front, rules, update, completion);
    } else if (item.kind == Simulation::ProductionKind::district) {
        UpdateDistrictProgress(front, rules, update);
    } else {
        UpdateProjectProgress(front, rules, update);
    }
    ClearOverflow();
    Simulation::BuildProgressStatus status;
    auto current = rules;
    if (Front() && *Front() != front) {
        if (effects.rules_for) current = effects.rules_for(*Front());
        else if (effects.units && effects.units->rules_for) current = effects.units->rules_for(*Front());
        else if (!(effects.districts && Front()->item.kind == Simulation::ProductionKind::district) &&
                 !(effects.projects && Front()->item.kind == Simulation::ProductionKind::project)) {
            throw std::invalid_argument("missing cost and hash for replacement order");
        }
    }
    const bool finished = CheckIfBuildFinished(current, status, completion);
    if (finished && allow_overflow && base_q8 >= remaining) {
        overflow_q8 = std::max(0, Simulation::Subtract(std::min(base_q8, amount_q8), remaining));
    }
    DoNewFrontCheck();
    CheckProduction();
    return finished;
}

// Linux XP2 RVA 0x284e390
bool BuildQueue::AddProgress(const Simulation::ProductionRules& rules, std::int32_t amount_q8,
    const Simulation::BuildingCompletion* completion) {
    return AddProgress(rules, amount_q8, amount_q8, true, completion);
}

// Linux XP2 RVA 0x2850fd0
bool BuildQueue::FinishProgress(const Simulation::ProductionRules& rules, const Simulation::BuildingCompletion* completion) {
    if (entries.empty()) {
        return false;
    }
    const auto cost = Simulation::FromWhole(Simulation::OrderCost(*this, Front()->item, rules));
    return AddProgress(rules, Simulation::Subtract(cost, GetCurrentBuildProgress()), completion);
}

// Linux XP2 RVA 0x2850f40
bool BuildQueue::AddSalvageProgress(const Simulation::ProductionRules& rules, std::int32_t amount_q8,
    Simulation::ProductionOwnerTurn owner_turn, const Simulation::BuildingCompletion* completion) {
    if (owner_turn == Simulation::ProductionOwnerTurn::active) {
        return AddProgress(rules, amount_q8, completion);
    }
    if (owner_turn == Simulation::ProductionOwnerTurn::inactive) {
        salvage_q8 = Simulation::Add(salvage_q8, amount_q8);
    }
    return false;
}

// Linux XP2 RVA 0x284dea0
bool BuildQueue::DoBuilds(const Simulation::ProductionRules& rules, const Simulation::BuildYields& yields,
    const Simulation::BuildingCompletion* completion) {
    const auto selected = yields.calculate(GetCurrentProductionKind());
    const auto generic = yields.calculate(0);
    yields.clear_project();
    return AddProgress(rules, selected.Value(), generic.Value(), true, completion);
}

// Linux XP2 RVA 0x285e1b0
bool BuildQueue::DoTurnActivate(const Simulation::ProductionRules& rules, const Simulation::BuildYields& yields,
    const Simulation::BuildingCompletion* completion) {
    Simulation::ValidateFront(*this, rules, completion);
    if (!yields.calculate || !yields.clear_project) {
        throw std::invalid_argument("missing production yield binding");
    }
    overflow_q8 = Simulation::Add(overflow_q8, salvage_q8);
    salvage_q8 = 0;
    return DoBuilds(rules, yields, completion);
}

// Linux XP2 RVA 0x285e1b0
bool BuildQueue::DoTurnActivate(
    const Simulation::ProductionRules& rules, std::int32_t yield_q8, std::int32_t base_q8,
    const Simulation::BuildingCompletion* completion) {
    // Resolved inputs have no pending project state.
    return DoTurnActivate(rules, Simulation::BuildYields{[=](std::uint32_t kind) {
        return Simulation::GameAttribute{{kind ? yield_q8 : base_q8}};
    }, [] {}}, completion);
}

// Linux XP2 RVA 0x1fe6b80
const std::vector<BuildQueueNode>& BuildQueue::GetQueue() const noexcept {
    return entries;
}

// Linux XP2 RVA 0x1fe6ee0
std::vector<BuildQueueNode>& BuildQueue::GetQueue() noexcept {
    return entries;
}

// Linux XP2 RVA 0x1fe2420
bool BuildQueue::IsEmpty() const noexcept {
    return GetQueue().empty();
}

// Linux XP2 RVA 0x285fe90
bool BuildQueue::IsEmpty() noexcept {
    return GetQueue().empty();
}

// Linux XP2 RVA 0x285e970
std::uint32_t BuildQueue::GetSize() const noexcept {
    return static_cast<std::uint32_t>(entries.size());
}

// Linux XP2 RVA 0x285e980
const BuildQueueNode* BuildQueue::GetAt(std::uint32_t index) const noexcept {
    return index < GetSize() ? &entries[index] : nullptr;
}

// Linux XP2 RVA 0x284dc50
void BuildQueue::OnRemoveFrontEntry() {
    const auto* front = Front();
    if (!front || pending_front || front->item.index == -1) return;
    switch (front->item.kind) {
    case Simulation::ProductionKind::unit:
    case Simulation::ProductionKind::building:
    case Simulation::ProductionKind::project:
        if (!HasProductionProgress(front->item)) RemoveReservedResources(front);
        break;
    default: break;
    }
}

// Linux XP2 RVA 0x284db80
void BuildQueue::JustPopFront() {
    OnRemoveFrontEntry();
    if (!entries.empty()) entries.erase(entries.begin());
    if (!entries.empty()) pending_front = true;
}

// Linux XP2 RVA 0x284db60
void BuildQueue::PopFront() {
    JustPopFront();
    DoNewFrontCheck();
}

// Linux XP2 RVA 0x284dcd0
bool BuildQueue::OnNewFrontEntry() {
    if (!GetSize()) return false;
    const auto kind = static_cast<std::size_t>(Front()->item.kind);
    bool changed;
    if (effects.units && Front()->item.kind == Simulation::ProductionKind::unit) changed = OnNewFrontUnit();
    else if (effects.buildings && Front()->item.kind == Simulation::ProductionKind::building) changed = OnNewFrontBuilding();
    else if (effects.districts && Front()->item.kind == Simulation::ProductionKind::district) changed = OnNewFrontDistrict();
    else if (effects.projects && Front()->item.kind == Simulation::ProductionKind::project) changed = OnNewFrontProject();
    else changed = kind < effects.new_front.size() && effects.new_front[kind] && effects.new_front[kind]();
    return DoNewFrontCheck() || changed;
}

// Linux XP2 RVA 0x284dbc0
bool BuildQueue::DoNewFrontCheck() {
    if (!pending_front || effects.uninitializing) return false;
    pending_front = false;
    if (!GetSize() || !OnNewFrontEntry()) return false;
    if (effects.report) effects.report(Simulation::QueueChange::new_front);
    return true;
}

// Linux XP2 RVA 0x284de20
void BuildQueue::Clear() {
    OnRemoveFrontEntry();
    if (!GetSize()) return;
    entries.clear();
    if (effects.report) effects.report(Simulation::QueueChange::cleared);
}

// Linux XP2 RVA 0x284f6e0
void BuildQueue::CheckProduction() {
    if (!effects.delayed_death && !Front() && effects.choose_production) {
        effects.choose_production();
    }
}

// Linux XP2 RVA 0x1fe5090
const BuildQueueNode* BuildQueue::Front() const noexcept {
    return IsEmpty() ? nullptr : &GetQueue().front();
}

// Linux XP2 RVA 0x1fe48a0
BuildQueueNode* BuildQueue::Front() noexcept {
    return IsEmpty() ? nullptr : &GetQueue().front();
}

// Linux XP2 RVA 0x2850fc0
void BuildQueue::ClearOverflow() noexcept {
    overflow_q8 = 0;
}

} // namespace GameCore::City

namespace Simulation {

// Linux XP2 RVA 0x2822ab0
BuildParameters* CityBuildOperation::EditParameters(GameCore::City::BuildQueueNode* parameters) {
    return static_cast<BuildParameters*>(parameters);
}

// Linux XP2 RVA 0x2822ac0
const BuildParameters* CityBuildOperation::GetParameters(const GameCore::City::BuildQueueNode* parameters) {
    return static_cast<const BuildParameters*>(parameters);
}

}  // namespace Simulation

namespace GameCore::City {

// XP2 pending 0x285ce10
void BuildQueue::RestoreVisualState() {
    /* XP2 assembly
    0x285ce10: ret
    */
    ::xp2::unimplemented(0x285ce10);
}

// Linux XP2 RVA 0x285ce20
void BuildQueue::RestoreVisibility() {}

// XP2 pending 0x285ce30
AutoVariableString BuildQueue::toString() const {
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
    ::xp2::unimplemented(0x285ce30);
}

} // namespace GameCore::City

namespace Simulation {

namespace {
template<class Query>
void FillProductionList(const std::vector<std::int32_t>& progress, int* buffer, unsigned capacity, Query query) {
    if (!buffer) return;
    for (unsigned i = 0; i < capacity && i < progress.size(); ++i)
        buffer[i] = query(static_cast<std::int32_t>(i));
}

void FillResourceCosts(const GameCore::City::BuildQueue& queue, int* buffer, unsigned capacity, int formation) {
    if (!buffer) return;
    // XP2 resolves the roster before testing capacity, then queries the queue for each cost.
    const auto* owner = production_owner(&queue.GetCity());
    if (!owner) throw std::logic_error("Unit resource costs require the city owner");
    (void)owner->GetUnits();
    FillProductionList(queue.units_q8, buffer, capacity,
        [&](int index) { return queue.GetUnitResourceCost(index, formation); });
}
} // namespace

}

namespace GameCore::City {

// Linux XP2 RVA 0x285d290
unsigned int BuildQueue::GetConstructionLocationListSize() const {
    return static_cast<unsigned>(construction_plots.size());
}

// Linux XP2 RVA 0x285d2a0
unsigned int BuildQueue::GetConstructionLocationList(short* buffer, unsigned capacity) const {
    const auto size = static_cast<unsigned>(construction_plots.size());
    if (!buffer) return size;
    const auto count = std::min(size, capacity);
    if (count) std::memcpy(buffer, construction_plots.data(), count * sizeof(short));
    return count;
}

// Linux XP2 RVA 0x285d300
unsigned int BuildQueue::GetUnitListSize() const {
    return static_cast<unsigned>(units_q8.size());
}

// Linux XP2 RVA 0x285d310
void BuildQueue::GetUnitsProgress(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(units_q8, buffer, capacity,
        [&](int index) { return GetProgress({Simulation::ProductionKind::unit, index}); });
}

// Linux XP2 RVA 0x285d370
void BuildQueue::GetUnitsCost(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(units_q8, buffer, capacity,
        [&](int index) { return GetUnitProductionCost(index, 0); });
}

// Linux XP2 RVA 0x285d3d0
void BuildQueue::GetUnitsCorpsCost(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(units_q8, buffer, capacity,
        [&](int index) { return GetUnitCorpsProductionCost(index); });
}

// Linux XP2 RVA 0x285d430
void BuildQueue::GetUnitsArmyCost(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(units_q8, buffer, capacity,
        [&](int index) { return GetUnitArmyProductionCost(index); });
}

// Linux XP2 RVA 0x285d490
void BuildQueue::GetUnitsResourceCost(int* buffer, unsigned capacity) const {
    Simulation::FillResourceCosts(*this, buffer, capacity, 0);
}

// Linux XP2 RVA 0x285d510
void BuildQueue::GetUnitsCorpsResourceCost(int* buffer, unsigned capacity) const {
    Simulation::FillResourceCosts(*this, buffer, capacity, 1);
}

// Linux XP2 RVA 0x285d5a0
void BuildQueue::GetUnitsArmyResourceCost(int* buffer, unsigned capacity) const {
    Simulation::FillResourceCosts(*this, buffer, capacity, 2);
}

// Linux XP2 RVA 0x285d630
unsigned int BuildQueue::GetBuildingListSize() const {
    return static_cast<unsigned>(buildings_q8.size());
}

// Linux XP2 RVA 0x285d640
void BuildQueue::GetBuildingsProgress(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(buildings_q8, buffer, capacity,
        [&](int index) { return GetProgress({Simulation::ProductionKind::building, index}); });
}

// Linux XP2 RVA 0x285d6a0
void BuildQueue::GetBuildingsCost(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(buildings_q8, buffer, capacity,
        [&](int index) { return GetBuildingProductionCost(index, -1); });
}

// Linux XP2 RVA 0x285d700
unsigned int BuildQueue::GetDistrictListSize() const {
    return static_cast<unsigned>(districts_q8.size());
}

// Linux XP2 RVA 0x285d710
void BuildQueue::GetDistrictsProgress(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(districts_q8, buffer, capacity,
        [&](int index) { return GetProgress({Simulation::ProductionKind::district, index}); });
}

// Linux XP2 RVA 0x285d770
void BuildQueue::GetDistrictsCost(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(districts_q8, buffer, capacity,
        [&](int index) { return GetDistrictProductionCost(index, -1); });
}

// Linux XP2 RVA 0x285d7d0
unsigned int BuildQueue::GetProjectListSize() const {
    return static_cast<unsigned>(projects_q8.size());
}

// Linux XP2 RVA 0x285d7e0
void BuildQueue::GetProjectsProgress(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(projects_q8, buffer, capacity,
        [&](int index) { return GetProgress({Simulation::ProductionKind::project, index}); });
}

// Linux XP2 RVA 0x285d840
void BuildQueue::GetProjectsCost(int* buffer, unsigned capacity) const {
    Simulation::FillProductionList(projects_q8, buffer, capacity,
        [&](int index) { return GetProjectProductionCost(index); });
}

} // namespace GameCore::City

namespace Simulation {

// XP2 pending 0x285f5d0
void ProgressUpdateParameters::Destruct() {
    /* XP2 assembly
    0x285f5d0: add    rdi,0x10
    0x285f5d4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x285f5d0);
}

} // namespace Simulation

namespace GameCore::City {

// XP2 pending 0x28608a0
void BuildQueueNode::Destruct() {
    /* XP2 assembly
    0x28608a0: push   rbx
    0x28608a1: mov    rbx,rdi
    0x28608a4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28608a9: mov    rdi,rbx
    0x28608ac: pop    rbx
    0x28608ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x28608a0);
}

// XP2 pending 0x2863730
void Buildings::Destruct() {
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
    ::xp2::unimplemented(0x2863730);
}

// XP2 pending 0x2863c30
GameCore::City::Buildings & Buildings::Assign(const GameCore::City::Buildings & source) {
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
    ::xp2::unimplemented(0x2863c30);
}

// XP2 pending 0x2864f30
void Buildings::RestoreVisualState() {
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
    ::xp2::unimplemented(0x2864f30);
}

// XP2 pending 0x2865260
void Buildings::RestoreVisibility() {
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
    ::xp2::unimplemented(0x2865260);
}

// XP2 pending 0x28682c0
AutoVariableString Buildings::toString() const {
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
    ::xp2::unimplemented(0x28682c0);
}

// XP2 pending 0x2884c70
void Districts::Construct() {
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
    ::xp2::unimplemented(0x2884c70);
}

// XP2 pending 0x2884cb0
void Districts::Destruct() {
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
    ::xp2::unimplemented(0x2884cb0);
}

// XP2 pending 0x2885490
AutoVariableString Districts::toString() const {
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
    ::xp2::unimplemented(0x2885490);
}

// XP2 pending 0x28b0180
GameCore::City::Districts & Districts::Assign(GameCore::City::Districts && other) {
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
    ::xp2::unimplemented(0x28b0180);
}

} // namespace GameCore::City

namespace GameCore::City::Operations {

// XP2 pending 0x28215f0
void BaseHandler::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request & kRequest) {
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
    ::xp2::unimplemented(0x28215f0);
}

// Linux XP2 RVA 0x2822940
BaseHandler::BaseHandler() = default;

// Linux XP2 RVA 0x2821690
BaseHandler::~BaseHandler() = default;

// XP2 pending 0x28216a0
void BaseHandler::DeleteAbstract() {
    /* XP2 assembly
    0x28216a0: ud2
    */
    ::xp2::unimplemented(0x28216a0);
}

// Linux XP2 RVA 0x28216d0
GameCore::SharedParameters::Instance* BaseHandler::EditParameters(GameCore::SharedParameters::Instance* p) const {
    return p;
}

// Linux XP2 RVA 0x28216e0
const GameCore::SharedParameters::Instance* BaseHandler::GetParameters(const GameCore::SharedParameters::Instance* p) const {
    return p;
}

// Linux XP2 RVA 0x2822c80
// Linux XP2 RVA 0x2822cb0
Manager::~Manager() = default;

} // namespace GameCore::City::Operations

namespace Simulation {

// Linux XP2 RVA 0x28218c0
bool BuildParameters::Write(::Data::TypedVariantMap&) const { return false; }

}

namespace GameCore::City::Operations {

// XP2 pending 0x2824260
AutoVariableString Operation::toString() const {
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
    ::xp2::unimplemented(0x2824260);
}

} // namespace GameCore::City::Operations

namespace GameCore::Player {

// XP2 pending 0x2ae08f0
void Districts::Destruct() {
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
    ::xp2::unimplemented(0x2ae08f0);
}

// Linux XP2 RVA 0x2ae1960
int Districts::GetDistrictCreationYield(YieldTypes& yield, DistrictTypes district, const Map::Plot::Instance* plot) const {
    const auto improvement = plot->tile().GetImprovementType();
    yield = YieldTypes{-1};
    for (const auto& row : creation_yields) {
        if (row.district != static_cast<int>(district) ||
            (row.require_improvement && row.improvement != improvement)) continue;
        const int scale = row.per_appeal ? plot->terrain.world.build.yields.GetAppeal(plot->plot) : 1;
        if (scale <= 0) continue;
        const int amount = static_cast<int>(std::int64_t{scale} * row.amount);
        if (amount <= 0) continue;
        yield = YieldTypes{row.yield};
        return amount;
    }
    return 0;
}

// XP2 pending 0x2ae21f0
AutoVariableString Districts::toString() const {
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
    ::xp2::unimplemented(0x2ae21f0);
}

} // namespace GameCore::Player

namespace GameCore::Tag {

// XP2 pending 0x290dfa0
void Repository::Destruct() {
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
    ::xp2::unimplemented(0x290dfa0);
}

} // namespace GameCore::Tag

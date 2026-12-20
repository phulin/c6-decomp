#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/City/Yields.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Unit/Activation.hpp"

#include <algorithm>
#include <stdexcept>
#include <vector>

namespace Simulation {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;
constexpr auto owned = ResourceOwnership::Owned;

Int add(Int a, Int b) {
    return static_cast<Int>(Wide{a} + b);
}

Int subtract(Int a, Int b) {
    return static_cast<Int>(Wide{a} - b);
}

Int q8(Int whole) {
    return static_cast<Int>(Wide{whole} * 256);
}

}  // namespace

// Linux XP2 RVA 0x208e9e0
bool PowerCity::IsValidID(WorkerCityID key) {
    return static_cast<std::uint16_t>(key.owner) != UINT16_MAX && key.id != UINT32_MAX;
}

}

namespace GameCore::City {

// Linux XP2 RVA 0x28c0170
FreePowerSource::FreePowerSource(Simulation::Int amount, Simulation::Int type, Simulation::Int count, Simulation::PlotCoord plot)
    : amount_q8(amount), type(type), count(count), plot(plot) {}

// Linux XP2 RVA 0x28bfc40
bool FreePowerSource::Matches(Simulation::Int kind, Simulation::PlotCoord location) const {
    return type == kind && plot == location;
}

// Linux XP2 RVA 0x28c0200
TemporaryPowerSource::TemporaryPowerSource(Simulation::Int amount, Simulation::Int resource, Simulation::WorkerCityID generator)
    : amount_q8(amount), resource(resource), generator(generator) {}

// Linux XP2 RVA 0x28bfc60
bool TemporaryPowerSource::Matches(Simulation::Int fuel, Simulation::WorkerCityID city) const {
    return resource == fuel && generator == city;
}

// Linux XP2 RVA 0x28c0480
GeneratedPowerSource::GeneratedPowerSource(Simulation::Int amount, Simulation::Int resource, Simulation::Int fuel,
                                           Simulation::WorkerCityID recipient, Simulation::PlotCoord plot)
    : amount_q8(amount), resource(resource), fuel_q8(fuel), recipient(recipient), plot(plot) {}

// Linux XP2 RVA 0x28bfca0
bool GeneratedPowerSource::Matches(Simulation::Int fuel, Simulation::WorkerCityID city, Simulation::PlotCoord location) const {
    return resource == fuel && recipient == city && plot == location;
}

// Linux XP2 RVA 0x28be540
void Power::InitializeLists() {
    free_sources.clear();
    free_sources.reserve(5);
    temporary_sources.clear();
    sources.clear();
    generated_sources.clear();
}

// Linux XP2 RVA 0x28bf570
void Power::ResetTemporaryPower() {
    m_xTemporaryPower.raw = 0;
    for (auto& row : temporary_sources) row.amount_q8 = 0;
    for (auto& row : generated_sources) {
        row.amount_q8 = 0;
        row.fuel_q8 = 0;
    }
}

// Linux XP2 RVA 0x28bee50
void Power::ChangeFreePower(FixedPoint amount, FreePowerSourceTypes sourceType, PlotCoord plot) {
    const auto delta = amount.GetRaw();
    const auto type = static_cast<int>(sourceType);
    if (!delta) return;
    m_xFreePower.raw = std::max(0, Simulation::add(m_xFreePower.raw, delta));
    const auto row = std::ranges::find_if(free_sources, [&](const auto& source) {
        return source.Matches(type, plot);
    });
    if (row == free_sources.end()) {
        free_sources.emplace_back(std::max(0, delta), type, 1, plot);
    } else {
        row->amount_q8 = std::max(0, Simulation::add(row->amount_q8, delta));
        row->count = std::max(0, Simulation::add(row->count, delta > 0 ? 1 : -1));
    }
    const auto& city = GetCity();
    RecalculatePower({city.buildings, city.queue, city.turn.power_rules});
}

// Linux XP2 RVA 0x28bf380
void Power::ChangeGeneratedPower(Simulation::Int delta, Simulation::Int resource, Simulation::Int fuel, Simulation::WorkerCityID recipient, Simulation::PlotCoord plot) {
    if (!Simulation::PowerCity::IsValidID(recipient) || !delta) return;
    for (auto& row : generated_sources) {
        if (!row.Matches(resource, recipient, plot)) continue;
        row.amount_q8 = std::max(0, Simulation::add(row.amount_q8, delta));
        row.fuel_q8 = std::max(0, Simulation::add(row.fuel_q8, fuel));
        return;
    }
    // The insertion path clamps only the delivered power.
    generated_sources.emplace_back(std::max(0, delta), resource, fuel, recipient, plot);
}

// Linux XP2 RVA 0x28bf0a0
void Power::ChangeTemporaryPower(Simulation::Int delta, Simulation::Int resource, Simulation::Int fuel, Simulation::WorkerCityID generator,
                                     Simulation::PlotCoord plot, const Simulation::PowerCity& target, const Simulation::PowerNetwork& network) {
    if (!Simulation::PowerCity::IsValidID(generator) || !plot.IsValid() || !delta) return;
    m_xTemporaryPower.raw = std::max(0, Simulation::add(m_xTemporaryPower.raw, delta));
    const auto row = std::ranges::find_if(temporary_sources, [&](const auto& source) {
        return source.Matches(resource, generator);
    });
    if (row == temporary_sources.end())
        temporary_sources.emplace_back(std::max(0, delta), resource, generator);
    else
        row->amount_q8 = std::max(0, Simulation::add(row->amount_q8, delta));

    const auto city = std::ranges::find(network.cities, generator, &Simulation::PowerCity::key);
    if (city != network.cities.end())
        city->power.ChangeGeneratedPower(delta, resource, fuel, target.key, plot);
    RecalculatePower(target.context);
    if (const auto* roster = network.climate.roster; roster && roster->game_attached)
        roster->signals->city_power_generated_from_resource.Emit(parent.get(), resource);
    if (network.signal) network.signal(target.key, resource);
}

// Linux XP2 RVA 0x28bea80
void Power::CheckNotifications(const Simulation::PowerCity& target, const Simulation::PowerNetwork& network) {
    if (IsFullyPowered(target.context) || !network.turn || *network.turn < Simulation::add(last_notification_turn, 10)) return;
    last_notification_turn = *network.turn;
    if (network.notify)
        network.notify(target.key, GetRequiredPower() >> 8, Simulation::add(GetFreePower(), GetTemporaryPower()) >> 8);
}

} // namespace GameCore::City

namespace GameCore::Governor {

// Linux XP2 RVA 0x242b250
void Instance::ChangeResourcePowerProvidedChange(Simulation::Governors::Int delta) {
    resource_power_change = Simulation::add(resource_power_change, delta);
}

// Linux XP2 RVA 0x2b74f40
Simulation::Int Instance::GetResourcePowerProvidedChange() const {
    return resource_power_change;
}

} // namespace GameCore::Governor



namespace GameCore::Player {

// Linux XP2 RVA 0x21c1450
Simulation::Int Resources::GetPowerResourceDemandPerTurn(Simulation::Int id) const {
    return Valid(id) ? power_demand_[id].raw : 0;
}

// Linux XP2 RVA 0x2b6d6c0
void Resources::ChangePowerResourceDemandPerTurn(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) power_demand_[id].raw = Simulation::add(power_demand_[id].raw, Simulation::q8(delta));
}

// Linux XP2 RVA 0x2b71900
bool Resources::PreferPowerFuel(Simulation::PowerFuel first, Simulation::PowerFuel second) const {
    if (first.power != second.power) return first.power > second.power;
    const auto a = GetResourceAmount(first.resource, Simulation::owned), b = GetResourceAmount(second.resource, Simulation::owned);
    if (a != b) return a > b;
    const auto x = GetResourceAccumulationPerTurn(first.resource);
    const auto y = GetResourceAccumulationPerTurn(second.resource);
    if (x != y) return x > y;
    return first.resource > second.resource;
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b74f10
Resources::ConvertResourceResults::ConvertResourceResults() = default;

// Linux XP2 RVA 0x2b6fac0
Resources::ConvertResourceResults Resources::ConvertAvailableResourceToPowerCity(
    const Simulation::PowerCity& target, const Simulation::PowerCity& generator, Simulation::PlotCoord plot, Simulation::Int resource,
    Simulation::Int surplus_q8, const Simulation::PowerNetwork& network, const Simulation::ResourceEffects& effects) {
    Resources::ConvertResourceResults result;
    result.xPowerRemainder.raw = surplus_q8;
    auto& power = target.power;
    if (power.IsFullyPowered(target.context) || !Valid(resource) || !consumption_[resource]) return result;
    const auto row = network.climate.definitions.find(resource);
    if (row == network.climate.definitions.end() || row->second.power <= 0) return result;

    if (power.GetMissingPower() > 0 && result.xPowerRemainder.raw > 0) {
        const Simulation::Int used = std::min(result.xPowerRemainder.raw, power.GetMissingPower());
        power.ChangeTemporaryPower(used, resource, 0, generator.key, plot, target, network);
        result.xPowerRemainder.raw -= used;
    }
    if (power.GetMissingPower() <= 0) return result;

    Simulation::Int rate = Simulation::q8(row->second.power);
    if (network.governors) {
        if (const auto* governor = network.governors->GetAssignedGovernor(target.key))
            rate = Simulation::add(rate, Simulation::q8(governor->GetResourcePowerProvidedChange()));
    }
    // Fixed-point division truncates to Q8 before Ceil converts to whole fuel.
    if (!rate) throw std::domain_error("zero power per resource after governor adjustment");
    const auto quotient = static_cast<Simulation::Int>(Simulation::Wide{power.GetMissingPower()} * 256 / rate);
    const Simulation::Int requested = (quotient >> 8) + ((quotient & 255) != 0);
    const Simulation::Int used = std::min(requested, GetResourceAmount(resource, Simulation::owned));
    ChangePowerResourceDemandPerTurn(resource, used);
    ChangeResourceAmount(resource, Simulation::owned, Simulation::subtract(0, used), effects);
    network.climate.ConsumeResource(network.owner, resource, used, 0, network.major);

    result.iNumResourcesConverted = used;
    result.xTotalPowerGenerated.raw = Simulation::q8(static_cast<Simulation::Int>(Simulation::Wide{rate >> 8} * used));
    const Simulation::Int delivered = std::min(result.xTotalPowerGenerated.raw, power.GetMissingPower());
    power.ChangeTemporaryPower(delivered, resource, Simulation::q8(used), generator.key, plot, target, network);
    result.xPowerRemainder.raw = std::max(0, Simulation::subtract(result.xTotalPowerGenerated.raw, delivered));
    return result;
}

// Linux XP2 RVA 0x2b6f150
void Resources::SupplementCityPowerWithResources(const Simulation::PowerNetwork& network, const Simulation::ResourceEffects& effects) {
    bool shortage = false;
    for (const auto& city : network.cities) {
        city.power.ResetTemporaryPower();
        if (!city.power.IsFullyPowered(city.context)) shortage = true;
    }
    if (!shortage) return;

    std::vector<Simulation::PowerFuel> fuels;
    for (const auto& [resource, row] : network.climate.definitions) {
        if (row.power > 0 && Valid(resource) && consumption_[resource] && GetResourceAmount(resource, Simulation::owned) > 0)
            fuels.push_back({resource, row.power});
    }
    std::ranges::sort(fuels, [this](Simulation::PowerFuel a, Simulation::PowerFuel b) { return PreferPowerFuel(a, b); });

    if (effects.begin_change_block) effects.begin_change_block();
    for (const auto fuel : fuels) {
        for (const auto& plant : network.plants) {
            if (plant.building < 0 || plant.resource != fuel.resource) continue;
            for (const auto& generator : network.cities) {
                const auto& buildings = generator.context.buildings;
                if (!buildings.HasBuilding(plant.building) || buildings.IsPillaged(plant.building) ||
                    !network.map) continue;
                const auto* plot = network.map->GetPlot(buildings.GetBuildingLocation(plant.building));
                if (!plot || !network.district) continue;
                const auto* district = network.district(plot->index);
                if (!district) continue;

                auto total = ConvertAvailableResourceToPowerCity(generator, generator, plot->location,
                    fuel.resource, 0, network, effects);
                if (plant.regional_range > 0) {
                    const auto range = Simulation::add(plant.regional_range, district->range);
                    for (const auto& target : network.cities) {
                        if (target.key == generator.key ||
                            network.map->GetPlotDistance(target.center, plot->index) > range) continue;
                        ConvertResourceResults result;
                        result = ConvertAvailableResourceToPowerCity(target, generator, plot->location,
                            fuel.resource, total.xPowerRemainder.raw, network, effects);
                        total.iNumResourcesConverted = Simulation::add(total.iNumResourcesConverted, result.iNumResourcesConverted);
                        total.xTotalPowerGenerated += result.xTotalPowerGenerated;
                        total.xPowerRemainder = result.xPowerRemainder;
                    }
                }
                if (total.iNumResourcesConverted > 0 && total.xTotalPowerGenerated.raw > 0 && network.visible &&
                    network.visible(plot->location) && network.report) {
                    const Simulation::Int delivered = std::max(0, Simulation::subtract(total.xTotalPowerGenerated.raw, total.xPowerRemainder.raw));
                    network.report(generator.key, plot->location, fuel.resource, total.iNumResourcesConverted, delivered >> 8);
                }
            }
        }
    }
    if (effects.end_change_block) effects.end_change_block();
    if (!fuels.empty() && network.report_resource) network.report_resource(fuels.front().resource);
    for (const auto& city : network.cities) city.power.CheckNotifications(city, network);
}

// Linux XP2 RVA 0x2b6eeb0
void Resources::DoTurnResourceMaintenance(std::span<const Simulation::BuildingResourceCost> costs,
                                                const Simulation::ResourceEffects& effects, const Simulation::PowerNetwork* power) {
    for (auto& value : power_demand_) value.raw = 0;
    PayResourceMaintenanceCosts(costs, effects, power);
    if (power) SupplementCityPowerWithResources(*power, effects);
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x2b74c30
Resources::ConvertResourceResults& Resources::ConvertResourceResults::operator=(ConvertResourceResults&&) = default;

} // namespace GameCore::Player

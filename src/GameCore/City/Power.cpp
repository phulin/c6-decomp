#include "GameCore/City/Power.hpp"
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
    temporary_q8 = 0;
    for (auto& row : temporary_sources) row.amount_q8 = 0;
    for (auto& row : generated_sources) {
        row.amount_q8 = 0;
        row.fuel_q8 = 0;
    }
}

// Linux XP2 RVA 0x28bee50
void Power::ChangeFreePower(Simulation::Int delta, Simulation::Int type, Simulation::PlotCoord plot, const Simulation::PowerContext& context) {
    if (!delta) return;
    free_q8 = std::max(0, Simulation::add(free_q8, delta));
    const auto row = std::ranges::find_if(free_sources, [&](const auto& source) {
        return source.Matches(type, plot);
    });
    if (row == free_sources.end()) {
        free_sources.emplace_back(std::max(0, delta), type, 1, plot);
    } else {
        row->amount_q8 = std::max(0, Simulation::add(row->amount_q8, delta));
        row->count = std::max(0, Simulation::add(row->count, delta > 0 ? 1 : -1));
    }
    RecalculatePower(context);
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
    temporary_q8 = std::max(0, Simulation::add(temporary_q8, delta));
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
        roster->signals->city_power_generated_from_resource.Emit(parent, resource);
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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce540
bool AdjustChangeResourcePowerProvidedGovernor::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ce5c0
bool AdjustChangeResourcePowerProvidedGovernor::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeResourcePowerProvidedChange(amount);
    return true;
}

// Linux XP2 RVA 0x23ce5e0
bool AdjustChangeResourcePowerProvidedGovernor::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeResourcePowerProvidedChange(Simulation::subtract(0, amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Player {

// Linux XP2 RVA 0x21c1450
Simulation::Int Resources::GetPowerResourceDemandPerTurn(Simulation::Int id) const {
    return Valid(id) ? accounts_[id].power_demand_q8 : 0;
}

// Linux XP2 RVA 0x2b6d6c0
void Resources::ChangePowerResourceDemandPerTurn(Simulation::Int id, Simulation::Int delta) {
    if (Valid(id)) accounts_[id].power_demand_q8 = Simulation::add(accounts_[id].power_demand_q8, Simulation::q8(delta));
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

namespace Simulation {

// Linux XP2 RVA 0x2b74f10
ConvertResourceResults::ConvertResourceResults() : consumed(0), generated_q8(0), surplus_q8(0) {}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b6fac0
Simulation::ConvertResourceResults Resources::ConvertAvailableResourceToPowerCity(
    const Simulation::PowerCity& target, const Simulation::PowerCity& generator, Simulation::PlotCoord plot, Simulation::Int resource,
    Simulation::Int surplus_q8, const Simulation::PowerNetwork& network, const Simulation::ResourceEffects& effects) {
    Simulation::ConvertResourceResults result;
    result.surplus_q8 = surplus_q8;
    auto& power = target.power;
    if (power.IsFullyPowered(target.context) || !Valid(resource) || !consumption_[resource]) return result;
    const auto row = network.climate.definitions.find(resource);
    if (row == network.climate.definitions.end() || row->second.power <= 0) return result;

    if (power.GetMissingPower() > 0 && result.surplus_q8 > 0) {
        const Simulation::Int used = std::min(result.surplus_q8, power.GetMissingPower());
        power.ChangeTemporaryPower(used, resource, 0, generator.key, plot, target, network);
        result.surplus_q8 -= used;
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

    result.consumed = used;
    result.generated_q8 = Simulation::q8(static_cast<Simulation::Int>(Simulation::Wide{rate >> 8} * used));
    const Simulation::Int delivered = std::min(result.generated_q8, power.GetMissingPower());
    power.ChangeTemporaryPower(delivered, resource, Simulation::q8(used), generator.key, plot, target, network);
    result.surplus_q8 = std::max(0, Simulation::subtract(result.generated_q8, delivered));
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
                        const auto result = ConvertAvailableResourceToPowerCity(target, generator, plot->location,
                            fuel.resource, total.surplus_q8, network, effects);
                        total.consumed = Simulation::add(total.consumed, result.consumed);
                        total.generated_q8 = Simulation::add(total.generated_q8, result.generated_q8);
                        total.surplus_q8 = result.surplus_q8;
                    }
                }
                if (total.consumed > 0 && total.generated_q8 > 0 && network.visible &&
                    network.visible(plot->location) && network.report) {
                    const Simulation::Int delivered = std::max(0, Simulation::subtract(total.generated_q8, total.surplus_q8));
                    network.report(generator.key, plot->location, fuel.resource, total.consumed, delivered >> 8);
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
    for (auto& account : accounts_) account.power_demand_q8 = 0;
    PayResourceMaintenanceCosts(costs, effects, power);
    if (power) SupplementCityPowerWithResources(*power, effects);
}

} // namespace GameCore::Player

namespace Simulation {

// XP2 pending 0x2b74c30
ConvertResourceResults & ConvertResourceResults::Assign(ConvertResourceResults &&) {
    /* XP2 assembly
    0x2b74c30: push   r14
    0x2b74c32: push   rbx
    0x2b74c33: push   rax
    0x2b74c34: mov    rbx,rsi
    0x2b74c37: mov    r14,rdi
    0x2b74c3a: mov    eax,DWORD PTR [rbx]
    0x2b74c3c: mov    DWORD PTR [r14],eax
    0x2b74c3f: lea    rdi,[r14+0x4]
    0x2b74c43: lea    rsi,[rbx+0x4]
    0x2b74c47: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b74c4c: lea    rdi,[r14+0x8]
    0x2b74c50: add    rbx,0x8
    0x2b74c54: mov    rsi,rbx
    0x2b74c57: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2b74c5c: mov    rax,r14
    0x2b74c5f: add    rsp,0x8
    0x2b74c63: pop    rbx
    0x2b74c64: pop    r14
    0x2b74c66: ret
    */
    ::xp2::unimplemented(0x2b74c30);
}

} // namespace Simulation

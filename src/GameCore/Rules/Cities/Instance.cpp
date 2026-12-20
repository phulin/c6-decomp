#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"

#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameEffects/Effects/Growth.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x26ac210
Shared::Instance::Instance() = default;

// Linux XP2 RVA 0x26ac590
const GameCore::City::Instance* Shared::Instance::GetNearestPlayerCity(
    const Simulation::DistrictConstruction::World& sites, std::int32_t player, Simulation::PlotCoord location, std::int32_t max_distance) {
    const auto& builder = sites.terrain.builder;
    if (!builder.yields.players.GetValidPlayer(player)) return nullptr;
    const auto it = builder.game.players.find(player);
    if (it == builder.game.players.end()) return nullptr;
    const auto& cities = it->second;
    const GameCore::City::Instance* nearest = nullptr;
    auto best = std::int32_t(std::uint32_t(max_distance) + 1u);
    for (auto city = cities.Begin(); city != cities.End(); ++city) {
        const auto distance = builder.yields.map.GetPlotDistance(city->second.GetLocation(), location);
        if (distance >= best) continue;
        nearest = Simulation::TeleportOperations::FindCity(cities, city->second.key.id);
        best = distance;
    }
    return nearest;
}

// Linux XP2 RVA 0x2bd40d0
Instance* Get(const Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("CITIES")));
}

// Linux XP2 RVA 0x2bd40e0
bool Instance::IsKindOf(std::uint32_t type) const { return type == 0xd65a8912 || type == 0; }

// Linux XP2 RVA 0x2bd4100
bool Instance::IsFinalKindOf(std::uint32_t type) const { return type == 0xd65a8912; }

// Linux XP2 RVA 0x2bd7c30
std::uint32_t Instance::GetID() const { return 0xd65a8912; }

// Linux XP2 RVA 0x2bd4110
Instance::Instance(const Simulation::DistrictConstruction::World& world) : sites(world), last_read_version(0) {}

// Linux XP2 RVA 0x2bd7be0
// Linux XP2 RVA 0x2bd7c10
Instance::~Instance() {
    if (submerged) submerged();
    if (ownership) ownership();
    for (auto& release : superseded) release();
}

// Linux XP2 RVA 0x2bd4180
void Instance::Read(std::istream& input) { Simulation::MessageStream::Read(input, last_read_version); }

// Linux XP2 RVA 0x2bd4190
void Instance::Write(std::ostream&) {}

// Linux XP2 RVA 0x2bd41a0
void Instance::Initialize() {
    last_read_version = 0;
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2bd41b0
void Instance::SubscribeToSignals() {
    auto& signals = sites.terrain.builder.game.grants.game.GetSignals();
    auto next_owner = signals.plot_city_ownership_changed.Subscribe(
        [this](Simulation::PlotCoord location, Simulation::WorkerCityID current, Simulation::WorkerCityID previous) {
            if (auto* climate = sites.terrain.climate)
                climate->OnPlotCityOwnershipChanged(location, current, previous);
        });
    if (ownership) superseded.push_back(std::move(ownership));
    ownership = std::move(next_owner);
    auto next_submerged = signals.plot_submerged_state_changed.Subscribe(
        [this](Simulation::PlotCoord location, bool state) { OnPlotSubmergedStateChanged(location, state); });
    if (submerged) superseded.push_back(std::move(submerged));
    submerged = std::move(next_submerged);
}

// Linux XP2 RVA 0x2bd4320
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bd4330
void Instance::Uninitialize() {
    UnsubscribeFromSignals();
    ReleaseInstance();
}

// Linux XP2 RVA 0x2bd4360
void Instance::UnsubscribeFromSignals() {
    if (ownership) std::exchange(ownership, {})();
    if (submerged) std::exchange(submerged, {})();
}

// Linux XP2 RVA 0x2bd68e0
void Instance::OnPlotSubmergedStateChanged(const Simulation::PlotCoord& location, bool) {
    if (sites.terrain.shutting_down) return;
    const auto& builder = sites.terrain.builder;
    const auto& map = builder.yields.map;
    const auto* plot = map.GetPlot(location);
    if (!plot) return;
    const auto key = Simulation::TeleportOperations::GetOwningCity(builder.yields.plots.at(plot->index));
    const auto* city = Simulation::GrowthEffects::EditCity(builder, key);
    if (!city) return;
    const auto& queue = city->queue;
    auto definitions = builder.game.grants.game.GetSignals().buildings;
    if (definitions.empty() && queue.effects.buildings) definitions = queue.effects.buildings->definitions;
    for (std::int32_t i = 0; i < std::ssize(definitions); ++i) {
        const auto site = queue.GetConstructionPlot(i);
        if (site < 0 || !definitions[i].blocks_coastal_flooding) continue;
        if (auto* climate = sites.terrain.climate; climate && climate->effects.report_coastal)
            climate->effects.report_coastal(Simulation::BuildingEvent::coastal_removed, {int(key.GetOwner()), key.GetID()},
                                            i, map.GetPlotXY(site), location, 0);
    }
}

// Linux XP2 RVA 0x2bd5f10
std::int32_t Instance::GetCanalWonderDirection(const GameCore::Map::IInstance::Plot& site) const {
    const auto& builder = sites.terrain.builder;
    const auto& rules = builder.yields;
    const auto& center = rules.plots.at(site.index);
    if (center.owner == -1) return -1;
    const auto canal = sites.GetCanalDistrict();
    if (canal == -1 || center.IsWater(rules.defs) || sites.hill_terrains.contains(center.terrain))
        return -1;

    for (int d = 0; d < 6; ++d) {
        const auto* p = rules.map.GetAdjacentPlot(site.location, d);
        if (!p) continue;
        const auto& tile = rules.plots.at(p->index);
        const auto type = tile.GetDistrictType();
        if (type == -1 || tile.owner == -1) continue;
        const auto key = Simulation::TeleportOperations::GetOwningCity(tile);
        if (!key.IsValid() || !rules.players.GetValidPlayer(int(key.GetOwner()))) continue;
        const auto player = builder.game.players.find(int(key.GetOwner()));
        if (player == builder.game.players.end()) continue;
        const auto* city = Simulation::TeleportOperations::FindCity(player->second, key.GetID());
        const auto* districts = city ? city->queue.effects.districts : nullptr;
        if (districts && districts->GetDistrictAt(p->location) && type == canal) return -1;
    }

    using Plot = GameCore::Map::IInstance::Plot;
    const auto shallow = [&](const Plot& p) {
        const auto& tile = rules.plots.at(p.index);
        return tile.IsWater(rules.defs) && sites.terrain.shallow_terrains.contains(tile.terrain);
    };
    const auto city = [&](const Plot& p) { return rules.plots.at(p.index).IsCity(rules.defs); };
    const auto endpoint = [&](const Plot* p) {
        return p && (shallow(*p) || (rules.plots.at(p->index).owner == center.owner &&
            (city(*p) || sites.CanHaveCanal(p, &site, false))));
    };
    const auto blocked = [&](int start) {
        const auto* a = rules.map.GetAdjacentPlot(site.location, start % 6);
        const auto* b = rules.map.GetAdjacentPlot(site.location, (start + 1) % 6);
        return a && b && (shallow(*a) || city(*a)) && (shallow(*b) || city(*b));
    };
    const auto navigable = [&](const Plot& p) {
        return city(p) && (builder.game.plots.at(p.index).valid_domains & 1);
    };
    const auto outlet = [&](const Plot& end, int start) {
        for (int i = 0; i < 3; ++i) {
            const auto* p = rules.map.GetAdjacentPlot(end.location, (start + i) % 6);
            if (p && (shallow(*p) || navigable(*p))) return true;
        }
        return false;
    };

    for (int d = 0; d < 3; ++d) {
        const auto* a = rules.map.GetAdjacentPlot(site.location, d);
        if (!endpoint(a)) continue;
        const auto* b = rules.map.GetAdjacentPlot(site.location, d + 3);
        if (!endpoint(b)) continue;
        if ((city(*a) || shallow(*a)) && (city(*b) || shallow(*b))) continue;
        if (blocked(d + 1) || blocked(d + 4)) continue;
        if (shallow(*a) || shallow(*b) || navigable(*a) || navigable(*b) ||
            outlet(*a, d + 5) || outlet(*b, d + 2)) return d;
    }
    return -1;
}

} // namespace GameCore::Rules::Cities

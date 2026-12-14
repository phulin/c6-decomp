#include "c6/requirements/requirements_city_has_counterspy.hpp"
#include "c6/initialization/player_events.hpp"

namespace c6::requirements {
namespace ev = c6::modifiers::events;

// Linux XP2 RVA 0x2375820
void CityHasCounterspy::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x25007f0
CityHasCounterspy::CityHasCounterspy(ev::SocietyBindings& data) : data_(data) {}

// Linux XP2 RVA 0x2375970
// Linux XP2 RVA 0x23759f0
CityHasCounterspy::~CityHasCounterspy() { Disconnect(); }

void CityHasCounterspy::Disconnect() {
    if (auto stop = std::exchange(m_OnUnitDestroyedHandle, {})) stop();
    if (auto stop = std::exchange(m_OnUnitMovedHandle, {})) stop();
}

// Linux XP2 RVA 0x2375830
bool CityHasCounterspy::OnInitialize(const Parameters&) {
    Disconnect();
    m_OnUnitDestroyedHandle = data_.Signals().unit_destroyed.Subscribe(
        // Linux XP2 RVA 0x23fde60
        [this](const ev::Unit* unit) { OnUnitDestroyed(unit); });
    m_OnUnitMovedHandle = data_.Signals().unit_moved.Subscribe(
        // Linux XP2 RVA 0x23fdf40
        [this](ev::Unit* unit, const PlotCoord& from, const PlotCoord& to) { OnUnitMoved(unit, from, to); });
    return true;
}

// Linux XP2 RVA 0x2375a10
State CityHasCounterspy::Test() {
    const auto subject = data_.Resolve(GetSubject());
    const auto* player_ref = dynamic_cast<const ev::PlayerInterface*>(subject.get());
    const auto* city_ref = dynamic_cast<const ev::CityInterface*>(subject.get());
    if (!player_ref || !city_ref) return NotMet;
    const auto* player = player_ref->GetPlayer();
    const auto* city = city_ref->GetCity();
    const auto& world = data_.objects.world;
    const auto* map = world.grants.game.map;
    if (!player || !city || !map) return NotMet;
    const auto it = world.grants.players.find(player->GetID());
    if (it == world.grants.players.end()) return NotMet;
    for (const auto& [id, unit] : it->second.units) {
        const auto* definition = unit.GetDefinition(world.grants);
        if (!definition || !definition->spy || unit.operations.IsDelayedDeath()) continue;
        const auto* plot = unit.GetPlot(*map);
        if (plot && world.plots.at(plot->index).purchased == city->key) return Met;
    }
    return NotMet;
}

const found_city::Record* CityHasCounterspy::SpyCity(const ev::Unit* unit) const {
    if (!unit) return nullptr;
    const auto* ref = dynamic_cast<const ev::CityInterface*>(data_.Resolve(GetSubject()).get());
    const auto* city = ref ? ref->GetCity() : nullptr;
    if (!city || unit->GetOwner() != city->GetOwner()) return nullptr;
    const auto* definition = unit->GetDefinition(data_.objects.world.grants);
    return definition && definition->spy ? city : nullptr;
}

// Linux XP2 RVA 0x2375ba0
void CityHasCounterspy::OnUnitDestroyed(const ev::Unit* unit) {
    if (SpyCity(unit)) Invalidate();
}

// Linux XP2 RVA 0x2375c30
void CityHasCounterspy::OnUnitMoved(const ev::Unit* unit, const PlotCoord& from, const PlotCoord& to) {
    const auto* city = SpyCity(unit);
    const auto& world = data_.objects.world;
    const auto* map = world.grants.game.map;
    if (!city || !map) return;
    const auto* start = map->GetPlot(from);
    const auto* end = map->GetPlot(to);
    if (!start || !end || (world.plots.at(start->index).purchased == city->key) !=
                         (world.plots.at(end->index).purchased == city->key))
        Invalidate();
}

} // namespace c6::requirements

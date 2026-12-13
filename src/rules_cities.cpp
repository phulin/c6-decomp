#include "c6/rules_cities.hpp"

#include "c6/district_placement.hpp"
#include "c6/teleport_operations.hpp"

namespace c6::rules::cities {

// Linux XP2 RVA 0x2bd5f10
std::int32_t Instance::GetCanalWonderDirection(const Map::Plot& site) const {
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
        const auto key = teleport_operations::GetOwningCity(tile);
        if (!key.IsValid() || !rules.players.GetValidPlayer(key.owner)) continue;
        const auto player = builder.game.players.find(key.owner);
        if (player == builder.game.players.end()) continue;
        const auto* city = teleport_operations::FindCity(player->second, key.id);
        const auto* districts = city ? city->queue.effects.districts : nullptr;
        if (districts && districts->GetDistrictAt(p->location) && type == canal) return -1;
    }

    using Plot = Map::Plot;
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

} // namespace c6::rules::cities

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Instance
// XP2 pending 0x2bd7be0
GameCore::Rules::Cities::Instance::~Instance() {
    throw "TODO: reconstruct 0x2bd7be0";
}
// XP2 pending 0x2bd7c10
GameCore::Rules::Cities::Instance::~Instance() {
    throw "TODO: reconstruct 0x2bd7c10";
}
// XP2 pending 0x2bd4110
GameCore::Rules::Cities::Instance::Instance() {
    throw "TODO: reconstruct 0x2bd4110";
}
// XP2 pending 0x2bd40e0
bool GameCore::Rules::Cities::Instance::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bd40e0";
}
// XP2 pending 0x2bd4100
bool GameCore::Rules::Cities::Instance::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bd4100";
}
// XP2 pending 0x2bd7c30
uint GameCore::Rules::Cities::Instance::GetID() const {
    throw "TODO: reconstruct 0x2bd7c30";
}
// XP2 pending 0x2bd41a0
void GameCore::Rules::Cities::Instance::Initialize() {
    throw "TODO: reconstruct 0x2bd41a0";
}
// XP2 pending 0x2bd4320
void GameCore::Rules::Cities::Instance::InitializePostLoad() {
    throw "TODO: reconstruct 0x2bd4320";
}
// XP2 pending 0x2bd4330
void GameCore::Rules::Cities::Instance::Uninitialize() {
    throw "TODO: reconstruct 0x2bd4330";
}
// XP2 pending 0x2bd68e0
void GameCore::Rules::Cities::Instance::OnPlotSubmergedStateChanged(const GameCore::PlotCoord & kLocation, bool bState) {
    throw "TODO: reconstruct 0x2bd68e0";
}
// XP2 pending 0x2bd4180
void GameCore::Rules::Cities::Instance::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bd4180";
}
// XP2 pending 0x2bd4190
void GameCore::Rules::Cities::Instance::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bd4190";
}
// XP2 pending 0x2bd41b0
void GameCore::Rules::Cities::Instance::SubscribeToSignals() {
    throw "TODO: reconstruct 0x2bd41b0";
}
// XP2 pending 0x2bd4360
void GameCore::Rules::Cities::Instance::UnsubscribeFromSignals() {
    throw "TODO: reconstruct 0x2bd4360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Shared::Instance
// XP2 pending 0x26ac210
GameCore::Rules::Cities::Shared::Instance::Instance() {
    throw "TODO: reconstruct 0x26ac210";
}
// XP2 pending 0x26ac590
const GameCore::City::Instance * GameCore::Rules::Cities::Shared::Instance::GetNearestPlayerCity(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord kLocation, int iMaxDistance) {
    throw "TODO: reconstruct 0x26ac590";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
// XP2 pending 0x2bd40d0
GameCore::Rules::Cities::Instance & GameCore::Rules::Cities::Get() {
    throw "TODO: reconstruct 0x2bd40d0";
}
#endif // XP2 scaffold

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Definition/Resource_ValidFeature.hpp"
#include "Simulation/PlotYield/ReferenceIndices.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d0cbf0
bool Resource::IsNoRiver() const { return no_river; }

// Linux XP2 RVA 0x2d0cc00
bool Resource::IsLakeEligible() const { return lake_eligible; }

// Linux XP2 RVA 0x2d0cc10
bool Resource::IsRequiresRiver() const { return requires_river; }

// Linux XP2 RVA 0x2d0cc20
bool Resource::IsAdjacentToLand() const { return adjacent_land; }

// Linux XP2 RVA 0x2d0cc30
bool Feature::IsNoResource() const { return no_resource; }

// Linux XP2 RVA 0x2d0cc60
const char* Resource_ValidFeature::GetResourceType() const { return resource.c_str(); }

// Linux XP2 RVA 0x2d0cc70
const char* Resource_ValidFeature::GetFeatureType() const { return feature.c_str(); }

} // namespace GameCore::Definition

namespace GameCore::Map::Resource {

Builder::Builder(Simulation::Initialization::Initializer& game, GameCore::Map::Player::Visibility::Manager& sight, GameCore::Map::Improvement::Yields& rules)
    : game(game), sight(sight), rules(rules) {
    rules.visibility = &sight;
}

// Linux XP2 RVA 0x2d0c8b0
bool Builder::RestoreVisibility(const Simulation::ResourceReveal::Plot& plot) const {
    if (sight.AreVisibilityUpdateMessagesDisabled() || rules.plots.at(plot.index).resource == -1)
        return true;
    if (sight.GetRevealedResourceType(game.local_observer, plot.index) == -1) {
        if (report) report(0x265857f7, plot.location, std::nullopt);
    } else if (report) {
        report(0x195088c7, plot.location, std::nullopt);
        const auto state = sight.GetVisibility(game.local_observer).GetRevealedState(plot.index);
        report(0x9aea8529, plot.location, static_cast<Simulation::ResourceReveal::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2d0c9c0
bool Builder::RestoreVisibility() const {
    for (Simulation::ResourceReveal::Hash i = 0; i < rules.map.GetPlotCount(); ++i)
        RestoreVisibility(*rules.map.GetPlotUnchecked(Simulation::ResourceReveal::Id(i)));
    return true;
}

// Linux XP2 RVA 0x2d0ca10
bool Builder::SwapVisibility(Simulation::ResourceReveal::Id previous) const {
    if (previous == -1) return RestoreVisibility();
    const Simulation::ResourceReveal::Id observer = game.local_observer;
    if (observer == previous) return true;
    const auto& current = sight.GetVisibility(observer);
    const auto& old = sight.GetVisibility(previous);
    for (Simulation::ResourceReveal::Hash i = 0; i < rules.map.GetPlotCount(); ++i) {
        const Simulation::ResourceReveal::Id type = sight.GetRevealedResourceType(observer, i);
        const Simulation::ResourceReveal::Id before = sight.GetRevealedResourceType(previous, i);
        if (type == -1 && before == -1) continue;
        const auto old_state = old.GetRevealedState(i);
        const auto state = current.GetRevealedState(i);
        if ((type != before || old_state != state) && report)
            report(0x9aea8529, rules.map.GetPlotXY(i), static_cast<Simulation::ResourceReveal::Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2d0c230
bool Builder::UpdateRevealedAt(const Simulation::ResourceReveal::Plot* plot, Simulation::ResourceReveal::Id player) {
    const auto& players = game.processor.players;
    if (player == -1 || (player != 1000 && (Simulation::ResourceReveal::Hash(player) >= players.size() ||
        !players[player].valid || !players[player].alive))) return false;
    const auto state = sight.GetVisibility(player).GetRevealedState(plot->index);
    if (state == Simulation::Visibility::State::unknown) return false;

    const auto& tile = rules.plots.at(plot->index);
    const auto visible = rules.GetVisibleResource(player, tile.resource);
    const bool changed = sight.SetRevealedResourceType(player, plot->index, visible);
    if (player != 1000) {
        const auto resource = tile.resource;
        game.GetSignals().tile_resource_visibility_changed.Emit(game.GetPlayer(player), resource);
        if (resource_revealed) resource_revealed(player, resource);
    }
    if (game.local_observer != player || sight.AreVisibilityUpdateMessagesDisabled() || !changed)
        return false;

    // Read the raw plot again after synchronous listeners. The state is the original one.
    if (report) {
        if (tile.resource == -1) {
            report(0x265857f7, plot->location, -1);
        } else {
            report(0x195088c7, plot->location, std::nullopt);
            report(0x9aea8529, plot->location, static_cast<Simulation::ResourceReveal::Id>(state));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2cc9eb0
bool Builder::IsStartingPlot(const Simulation::ResourceReveal::Plot& plot) const {
    return game.starts.starting_plots.contains(plot.index);
}

// Linux XP2 RVA 0x2d0c530
bool Builder::CanHaveResource(const Simulation::ResourceReveal::Plot* plot, Simulation::ResourceReveal::Id resource, bool replace,
                              const Simulation::Wonders::World& land) const {
    if (resource == -1) return true;
    const auto& tile = rules.plots.at(plot->index);
    const auto& defs = rules.defs;
    if ((tile.resource != -1 && !replace) || tile.IsCity(defs) || IsStartingPlot(*plot) ||
        Simulation::ResourceReveal::Hash(resource) >= defs.resources.size()) return false;
    const auto& type = defs.resources[resource];
    if ((type.IsNoRiver() && tile.river) || (!type.IsLakeEligible() && land.IsLake(*plot)) ||
        (type.IsRequiresRiver() && !tile.river)) return false;
    if (type.IsAdjacentToLand()) {
        bool adjacent = false;
        for (Simulation::ResourceReveal::Id dir = 0; dir < 6; ++dir) {
            const auto* other = rules.map.GetAdjacentPlot(plot->location, dir);
            if (other && !rules.plots.at(other->index).IsWater(defs)) {
                adjacent = true;
                break;
            }
        }
        if (!adjacent) return false;
    }
    for (Simulation::ResourceReveal::Id dir = 0; dir < 6; ++dir) {
        const auto* other = rules.map.GetAdjacentPlot(plot->location, dir);
        if (!other) continue;
        const Simulation::ResourceReveal::Id feature = rules.plots.at(other->index).feature;
        if (feature != -1 && defs.features.at(feature).IsNoResource()) return false;
    }

    if (tile.feature != -1) {
        const auto hash = defs.features.at(tile.feature).hash;
        for (const auto* row : defs.resource_features) {
            if (!std::strcmp(row->GetResourceType(), type.GetResourceType()) &&
                GameCore::Utilities::MakeHash(row->GetFeatureType()) == hash) return true;
        }
        return false;
    }
    const auto valid = Simulation::PlotYield::indices(type.GetValidTerrains(), type.valid_terrains);
    return Simulation::ResourceReveal::Hash(tile.terrain) < defs.terrains.size() &&
        std::ranges::find(valid, tile.terrain) != valid.end();
}

} // namespace GameCore::Map::Resource

namespace Simulation::ResourceReveal {

// Linux XP2 RVA 0x2b6c980
void Resources::RevealResourceOnVisibleTiles(Id resource) {
    const auto& view = reveal.sight.GetVisibility(player);
    const auto& rules = reveal.rules;
    const auto count = static_cast<Id>(rules.map.GetPlotCount());
    for (Id index = 0; index < count; ++index) {
        const auto* plot = rules.map.GetPlot(index);
        const auto& tile = rules.plots.at(index);
        if (tile.resource == -1 || tile.resource != resource) continue;
        reveal.UpdateRevealedAt(plot, player);
        const auto state = view.GetRevealedState(index);
        if (state == Visibility::State::unknown) continue;
        reveal.sight.RefreshVisibility(player, index, state, 4);
        if (build.GetResourceExtractableAt(player, plot) == resource) {
            auto& account = build.players.at(player);
            if (!account.stock) throw std::logic_error("missing resource account for reveal");
            account.stock->ChangeResourceAmount(resource, ResourceOwnership::Owned,
                build.tiles.at(index).resource_count, account.effects);
        }
        reveal.game.GetSignals().player_resources_plot_visibility_changed.Emit(
            reveal.game.GetPlayer(player), resource, plot);
        if (found) found(player, resource, *plot);
        if (tile.owner == player && Hash(resource) < rules.defs.resources.size() && notify)
            notify(player, 0x36460f2d, plot->location, resource);
    }
}

void Resources::unlock(Id resource) {
    if (reveal.game.game_attached && unlocked) unlocked(player, resource);
    RevealResourceOnVisibleTiles(resource);
}

// Linux XP2 RVA 0x2b6c8d0
void Resources::SetFreeResourceVisibility(Id resource) {
    if (Hash(resource) >= viewer.unlocked.size() || viewer.unlocked[resource]) return;
    viewer.unlocked[resource] = true;
    unlock(resource);
}

// Linux XP2 RVA 0x2b704f0
void Resources::OnPlayerTechResearched(Id source, Id tech) {
    if (source == -1 || source != player) return;
    const auto& rules = reveal.rules;
    for (Id id = 0; Hash(id) < rules.defs.resources.size(); ++id) {
        const auto& row = rules.defs.resources[id];
        // An index-only fixture represents both a name and its resolved reference.
        if (!row.GetPrereqTech() && row.tech == -1) continue;
        if (tech == -1 || row.TechIndex() != tech) continue;
        const auto civic = row.CivicIndex();
        if (civic != -1 && !viewer.culture->HasCivic(*rules.culture, civic)) continue;
        unlock(id);
    }
}

// Linux XP2 RVA 0x2b70650
void Resources::OnPlayerCivicCulturevated(Id source, Id civic) {
    if (source == -1 || source != player) return;
    const auto& rules = reveal.rules;
    for (Id id = 0; Hash(id) < rules.defs.resources.size(); ++id) {
        const auto& row = rules.defs.resources[id];
        if (!row.GetPrereqCivic() && row.civic == -1) continue;
        if (civic == -1 || row.CivicIndex() != civic) continue;
        const auto tech = row.TechIndex();
        if (tech != -1 && !viewer.techs->HasTech(*rules.techs, tech)) continue;
        unlock(id);
    }
}

} // namespace Simulation::ResourceReveal

namespace GameCore::Map::Resource {

// XP2 pending 0x2d0c760
bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot) {
    /* XP2 assembly
    0x2d0c760: push   rbp
    0x2d0c761: push   r15
    0x2d0c763: push   r14
    0x2d0c765: push   rbx
    0x2d0c766: sub    rsp,0x18
    0x2d0c76a: mov    rbx,rsi
    0x2d0c76d: call   1e80330 <GameCore::Context::Globals::EditPlayerVisibility()@plt>
    0x2d0c772: mov    r14,rax
    0x2d0c775: mov    rdi,rbx
    0x2d0c778: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d0c77d: cmp    eax,0xffffffff
    0x2d0c780: je     2d0c7a5
    0x2d0c782: mov    rdi,rbx
    0x2d0c785: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d0c78a: mov    ebp,eax
    0x2d0c78c: mov    rdi,rbx
    0x2d0c78f: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x2d0c794: mov    esi,0x3e8
    0x2d0c799: mov    rdi,r14
    0x2d0c79c: mov    edx,ebp
    0x2d0c79e: mov    ecx,eax
    0x2d0c7a0: call   1e3c210 <GameCore::Map::Player::Visibility::Manager::SetRevealedResourceType(GameCore::PlayerTypes, int, GameCore::ResourceTypes)@plt>
    0x2d0c7a5: mov    rdi,r14
    0x2d0c7a8: call   1e538a0 <GameCore::Map::Player::Visibility::Manager::AreVisibilityUpdateMessagesDisabled() const@plt>
    0x2d0c7ad: test   al,al
    0x2d0c7af: jne    2d0c850
    0x2d0c7b5: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x2d0c7ba: mov    ebp,eax
    0x2d0c7bc: mov    rdi,rbx
    0x2d0c7bf: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d0c7c4: mov    rdi,r14
    0x2d0c7c7: mov    esi,ebp
    0x2d0c7c9: mov    edx,eax
    0x2d0c7cb: call   1ea1080 <GameCore::Map::Player::Visibility::Manager::GetRevealedResourceType(GameCore::PlayerTypes, int) const@plt>
    0x2d0c7d0: cmp    eax,0xffffffff
    0x2d0c7d3: je     2d0c850
    0x2d0c7d5: lea    rdi,[rsp+0x10]
    0x2d0c7da: mov    esi,0x195088c7
    0x2d0c7df: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d0c7e4: lea    rbp,[rsp+0x8]
    0x2d0c7e9: mov    rdi,rbp
    0x2d0c7ec: mov    rsi,rbx
    0x2d0c7ef: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d0c7f4: mov    rdi,QWORD PTR [rsp+0x10]
    0x2d0c7f9: mov    rsi,rbp
    0x2d0c7fc: call   1ed12f0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&)@plt>
    0x2d0c801: mov    rdi,rsp
    0x2d0c804: mov    esi,0x9aea8529
    0x2d0c809: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2d0c80e: lea    r15,[rsp+0x8]
    0x2d0c813: mov    rdi,r15
    0x2d0c816: mov    rsi,rbx
    0x2d0c819: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2d0c81e: call   1f6be70 <GameCore::Context::Globals::GetLocalObserver()@plt>
    0x2d0c823: mov    rdi,r14
    0x2d0c826: mov    esi,eax
    0x2d0c828: call   1fa8930 <GameCore::Map::Player::Visibility::Manager::GetVisibility(GameCore::PlayerTypes) const@plt>
    0x2d0c82d: mov    rbp,rax
    0x2d0c830: mov    rdi,rbx
    0x2d0c833: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x2d0c838: mov    rdi,rbp
    0x2d0c83b: mov    esi,eax
    0x2d0c83d: call   1e2b620 <GameCore::Map::Player::Visibility::Instance::GetRevealedState(unsigned int) const@plt>
    0x2d0c842: mov    rdi,QWORD PTR [rsp]
    0x2d0c846: mov    rsi,r15
    0x2d0c849: mov    edx,eax
    0x2d0c84b: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2d0c850: mov    al,0x1
    0x2d0c852: add    rsp,0x18
    0x2d0c856: pop    rbx
    0x2d0c857: pop    r14
    0x2d0c859: pop    r15
    0x2d0c85b: pop    rbp
    0x2d0c85c: ret
    */
    ::xp2::unimplemented(0x2d0c760);
}

// XP2 pending 0x2d0c860
bool Builder::RestoreVisualState() {
    /* XP2 assembly
    0x2d0c860: push   rbp
    0x2d0c861: push   rbx
    0x2d0c862: push   rax
    0x2d0c863: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2d0c868: mov    rbx,rax
    0x2d0c86b: mov    rdi,rbx
    0x2d0c86e: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d0c873: test   eax,eax
    0x2d0c875: jle    2d0c8a2
    0x2d0c877: xor    ebp,ebp
    0x2d0c879: nop    DWORD PTR [rax+0x0]
    0x2d0c880: mov    rax,QWORD PTR [rbx]
    0x2d0c883: mov    rdi,rbx
    0x2d0c886: mov    esi,ebp
    0x2d0c888: call   QWORD PTR [rax+0x58]
    0x2d0c88b: mov    rsi,rax
    0x2d0c88e: call   1ed46f0 <GameCore::Map::Resource::Builder::RestoreVisualState(GameCore::Map::Plot::Instance const*)@plt>
    0x2d0c893: add    ebp,0x1
    0x2d0c896: mov    rdi,rbx
    0x2d0c899: call   1f5e000 <GameCore::Map::IInstance::GetPlotCount() const@plt>
    0x2d0c89e: cmp    ebp,eax
    0x2d0c8a0: jl     2d0c880
    0x2d0c8a2: mov    al,0x1
    0x2d0c8a4: add    rsp,0x8
    0x2d0c8a8: pop    rbx
    0x2d0c8a9: pop    rbp
    0x2d0c8aa: ret
    */
    ::xp2::unimplemented(0x2d0c860);
}

} // namespace GameCore::Map::Resource

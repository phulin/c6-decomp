#include "c6/resource_reveal.hpp"
#include "c6/player_events.hpp"

#include "c6/wonders.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>

namespace c6::plot_yield {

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
const char* ResourceFeature::GetResourceType() const { return resource.c_str(); }

// Linux XP2 RVA 0x2d0cc70
const char* ResourceFeature::GetFeatureType() const { return feature.c_str(); }

} // namespace c6::plot_yield

namespace c6::resource_reveal {

Builder::Builder(initialization::Initializer& game, visibility::Manager& sight, plot_yield::Rules& rules)
    : game(game), sight(sight), rules(rules) {
    rules.visibility = &sight;
}

// Linux XP2 RVA 0x2d0c8b0
bool Builder::RestoreVisibility(const Plot& plot) const {
    if (sight.AreVisibilityUpdateMessagesDisabled() || rules.plots.at(plot.index).resource == -1)
        return true;
    if (sight.GetRevealedResourceType(game.local_observer, plot.index) == -1) {
        if (report) report(0x265857f7, plot.location, std::nullopt);
    } else if (report) {
        report(0x195088c7, plot.location, std::nullopt);
        const auto state = sight.GetVisibility(game.local_observer).GetRevealedState(plot.index);
        report(0x9aea8529, plot.location, static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2d0c9c0
bool Builder::RestoreVisibility() const {
    for (Hash i = 0; i < rules.map.GetPlotCount(); ++i)
        RestoreVisibility(*rules.map.GetPlotUnchecked(Id(i)));
    return true;
}

// Linux XP2 RVA 0x2d0ca10
bool Builder::SwapVisibility(Id previous) const {
    if (previous == -1) return RestoreVisibility();
    const Id observer = game.local_observer;
    if (observer == previous) return true;
    const auto& current = sight.GetVisibility(observer);
    const auto& old = sight.GetVisibility(previous);
    for (Hash i = 0; i < rules.map.GetPlotCount(); ++i) {
        const Id type = sight.GetRevealedResourceType(observer, i);
        const Id before = sight.GetRevealedResourceType(previous, i);
        if (type == -1 && before == -1) continue;
        const auto old_state = old.GetRevealedState(i);
        const auto state = current.GetRevealedState(i);
        if ((type != before || old_state != state) && report)
            report(0x9aea8529, rules.map.GetPlotXY(i), static_cast<Id>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2d0c230
bool Builder::UpdateRevealedAt(const Plot* plot, Id player) {
    const auto& players = game.processor.players;
    if (player == -1 || (player != 1000 && (Hash(player) >= players.size() ||
        !players[player].valid || !players[player].alive))) return false;
    const auto state = sight.GetVisibility(player).GetRevealedState(plot->index);
    if (state == visibility::State::unknown) return false;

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
            report(0x9aea8529, plot->location, static_cast<Id>(state));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2cc9eb0
bool Builder::IsStartingPlot(const Plot& plot) const {
    return game.starts.starting_plots.contains(plot.index);
}

// Linux XP2 RVA 0x2d0c530
bool Builder::CanHaveResource(const Plot* plot, Id resource, bool replace,
                              const wonders::World& land) const {
    if (resource == -1) return true;
    const auto& tile = rules.plots.at(plot->index);
    const auto& defs = rules.defs;
    if ((tile.resource != -1 && !replace) || tile.IsCity(defs) || IsStartingPlot(*plot) ||
        Hash(resource) >= defs.resources.size()) return false;
    const auto& type = defs.resources[resource];
    if ((type.IsNoRiver() && tile.river) || (!type.IsLakeEligible() && land.IsLake(*plot)) ||
        (type.IsRequiresRiver() && !tile.river)) return false;
    if (type.IsAdjacentToLand()) {
        bool adjacent = false;
        for (Id dir = 0; dir < 6; ++dir) {
            const auto* other = rules.map.GetAdjacentPlot(plot->location, dir);
            if (other && !rules.plots.at(other->index).IsWater(defs)) {
                adjacent = true;
                break;
            }
        }
        if (!adjacent) return false;
    }
    for (Id dir = 0; dir < 6; ++dir) {
        const auto* other = rules.map.GetAdjacentPlot(plot->location, dir);
        if (!other) continue;
        const Id feature = rules.plots.at(other->index).feature;
        if (feature != -1 && defs.features.at(feature).IsNoResource()) return false;
    }

    if (tile.feature != -1) {
        const auto hash = defs.features.at(tile.feature).hash;
        for (const auto& row : defs.resource_features) {
            if (!std::strcmp(row.GetResourceType(), type.GetResourceType()) &&
                initialization::MakeHash(row.GetFeatureType()) == hash) return true;
        }
        return false;
    }
    return Hash(tile.terrain) < defs.terrains.size() &&
        std::ranges::find(type.GetValidTerrains(), tile.terrain) != type.GetValidTerrains().end();
}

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
        if (state == visibility::State::unknown) continue;
        reveal.sight.RefreshVisibility(player, index, state, 4);
        if (build.GetResourceExtractableAt(player, plot) == resource) {
            auto& account = build.players.at(player);
            if (!account.stock) throw std::logic_error("missing resource account for reveal");
            account.stock->ChangeResourceAmount(resource, ResourceOwnership::Owned,
                build.tiles.at(index).resource_count, account.effects);
        }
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

} // namespace c6::resource_reveal

#if 0 // XP2 scaffold
// GameCore::Map::Resource::Builder
// XP2 pending 0x2d0c860
bool c6::resource_reveal::Builder::RestoreVisualState() {
    throw "TODO: reconstruct 0x2d0c860";
}
// XP2 pending 0x2d0c760
bool c6::resource_reveal::Builder::RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2d0c760";
}
#endif // XP2 scaffold

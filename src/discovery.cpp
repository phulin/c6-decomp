#include "c6/discovery.hpp"
#include "c6/contact.hpp"
#include "c6/relics.hpp"

#include <stdexcept>

namespace c6::initialization {

// Linux XP2 RVA 0x2b31dd0
bool Player::HasFoundContinent(Id continent) const {
    return static_cast<Hash>(continent) < found_continents.size() && found_continents[continent];
}

// Linux XP2 RVA 0x2b31e10
void Player::SetHasFoundContinent(Id continent, bool value) {
    if (static_cast<Hash>(continent) < found_continents.size()) found_continents[continent] = value;
}

// Linux XP2 RVA 0x2b31e60
bool Player::GetRevealedFeature(Id feature) const {
    return static_cast<Hash>(feature) < revealed_features.size() && revealed_features[feature];
}

// Linux XP2 RVA 0x2b31ea0
void Player::SetRevealedFeature(Id feature, bool value) {
    if (static_cast<Hash>(feature) < revealed_features.size()) revealed_features[feature] = value;
}

// Linux XP2 RVA 0x2b31f30
bool Player::HasEncountered(Id unit) const {
    return encountered_units.at(unit);
}

// Linux XP2 RVA 0x2b31f50
void Player::SetHasEncountered(Id unit, bool value) {
    encountered_units.at(unit) = value;
}

// Linux XP2 RVA 0x242d2b0
bool Player::HasCircumnavigatedWorld() const {
    return circumnavigated;
}

// Linux XP2 RVA 0x2bc5860
void Player::SetHasCircumnavigatedWorld(bool value) {
    circumnavigated = value;
}

// Linux XP2 RVA 0x2a4e530
Id UnitContainer::GetLayerCount() const {
    return static_cast<Id>(layers.size());
}

// Linux XP2 RVA 0x2424230
std::span<const Occupant> UnitContainer::GetUnitsByIndex(PlotCoord location, Id index) const {
    return GetUnitsByIndex(location.x, location.y, index);
}

// Linux XP2 RVA 0x2a4e770
std::span<const Occupant> UnitContainer::GetUnitsByIndex(Id x, Id y, Id index) const {
    if (index >= 0 && index < GetLayerCount()) {
        if (const auto* found = layers[index].Get({x, y})) return *found;
    }
    return {};
}

} // namespace c6::initialization

namespace c6::plot_yield {

// Linux XP2 RVA 0x20f3320
Index Plot::GetContinentType() const {
    return continent;
}

// Linux XP2 RVA 0x2bca550
bool Plot::IsGoodyNotify(const Definitions& defs) const {
    if (improvement < 0 || improvement >= std::ssize(defs.improvements)) return false;
    const auto& row = defs.improvements[improvement];
    return row.goody && row.goody_notify;
}

} // namespace c6::plot_yield

namespace c6::religion {

// Linux XP2 RVA 0x2bc5850
Id PlayerReligion::GetNaturalWonderRelic() const {
    return natural_wonder_relic;
}

} // namespace c6::religion

namespace c6::visibility {

// Linux XP2 RVA 0x2c15810
std::optional<TurnUnit> Discovery::GetUnit(NotificationTarget target) const {
    if (!target.IsValid() || static_cast<Index>(target.owner) >= units.game.players.size() ||
        !units.game.processor.players[target.owner].valid) return {};
    const auto owner = units.players.find(target.owner);
    if (owner == units.players.end()) return {};
    auto& roster = owner->second;
    const auto found = roster.units.find(target.id);
    if (found == roster.units.end()) return {};
    auto& unit = found->second;
    return TurnUnit{roster.movement.units.at(unit.id), unit.health, unit.operations,
                    {}, nullptr, unit.operations.location, unit.type, -1, units.game.IsHuman(unit.owner)};
}

// Linux XP2 RVA 0x2bf4940
void Discovery::ViewUnit(Id viewer, const TurnUnit& unit) {
    auto& game = units.game;
    if (static_cast<Index>(viewer) >= game.players.size() || !game.processor.players[viewer].valid) return;
    auto& player = game.players[viewer];
    if (player.HasEncountered(unit.type)) return;
    player.SetHasEncountered(unit.type, true);
    if (encountered) encountered(viewer, unit.type);
}

// Linux XP2 RVA 0x2bf49d0
void Discovery::ViewUnit(Id viewer, const TurnUnit& unit, Id origin, bool) {
    ViewUnit(viewer, unit);
    if (unit.health.owner == viewer || !units.game.IsBarbarian(viewer) || !clans_active) return;
    if (const auto* plot = tiles.map.GetPlot(origin); plot && clan_sighting) clan_sighting(unit, *plot);
}

// Linux XP2 RVA 0x2bc3790
void Manager::ViewPlotContents(Id id, Id index, Id origin, bool first, State state,
                               NotificationTarget source) {
    if (!game_.map) return;
    if (!discovery) throw std::logic_error("missing discovery rules");
    auto& rules = *discovery;
    const auto* plot = game_.map->GetPlot(index);
    if (!plot) throw std::out_of_range("invalid discovery plot");
    const auto& tile = rules.tiles.plots.at(index);
    auto& player = game_.players.at(id);
    const auto scout = rules.GetUnit(source);
    if (rules.contacts) rules.contacts->ViewPlot(id, plot, origin, first, state, source);
    else if (rules.view_plot) rules.view_plot(id, plot, origin, first, state, source);
    if (state == State::visible) {
        const auto& occupants = rules.units.occupants;
        for (Id i = 0; i < occupants.GetLayerCount(); ++i) {
            const auto list = occupants.GetUnitsByIndex(plot->location, i);
            for (const auto& entry : list) {
                if (entry.owner == id) continue;
                auto unit = rules.GetUnit({static_cast<std::int16_t>(entry.owner), 0, entry.id});
                if (!unit) continue;
                if (rules.contacts) rules.contacts->ViewUnit(id, &*unit, plot, origin, first, source);
                else if (rules.view_unit) rules.view_unit(id, &*unit, plot, origin, first, source);
                rules.ViewUnit(id, *unit, origin, first);
            }
        }
        const auto continent = tile.GetContinentType();
        if (continent != -1 && !player.HasFoundContinent(continent)) {
            player.SetHasFoundContinent(continent, true);
            if (rules.found_continent) rules.found_continent(id, continent);
            if (scout && rules.unit_continent) rules.unit_continent(*scout, tile.GetContinentType());
            if (rules.notify) rules.notify(id, 0x342afde6, plot->location);
        }
    }

    if (first && state != State::unknown) {
        const auto& defs = rules.tiles.defs;
        if (tile.IsGoodyNotify(defs) && rules.notify) rules.notify(id, 0xe5cc5a74, plot->location);
        if (tile.IsNaturalWonder(defs) && !player.GetRevealedFeature(tile.feature)) {
            player.SetRevealedFeature(tile.feature, true);
            if (rules.found_wonder) rules.found_wonder(id, tile.feature, plot->location);
            if (scout && rules.unit_wonder) rules.unit_wonder(*scout, tile.feature, plot->location);
            if (rules.notify) rules.notify(id, 0xb1c06f51, plot->location);
            const auto& faith = rules.units.State(id).religion;
            if (faith.GetNaturalWonderRelic() > 0 && player.capital) {
                const auto capital = *player.capital;
                for (Id n = 0; n < faith.GetNaturalWonderRelic(); ++n) {
                    if (const auto* recipient = rules.relic_players.at(id))
                        recipient->CreateRelic(capital, relics::natural_wonder);
                    else if (rules.create_relic) rules.create_relic(id, capital, relics::natural_wonder);
                    else throw std::logic_error("missing relic creation");
                }
            }
        }
    }
    if (state != State::visible || !first || player.HasCircumnavigatedWorld()) return;
    const auto& view = GetVisibility(id);
    for (Id x = 0; x < game_.map->GetGridWidth(); ++x) {
        Id y = 0;
        while (y < game_.map->GetGridHeight() && !view.IsRevealed(x, y)) ++y;
        if (y == game_.map->GetGridHeight()) return;
    }
    player.SetHasCircumnavigatedWorld(true);
    if (rules.circumnavigated) rules.circumnavigated(id, plot->location);
}

} // namespace c6::visibility

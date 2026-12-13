#include "c6/heroes.hpp"
#include "c6/discovery.hpp"
#include "c6/player_events.hpp"
#include "c6/contact.hpp"
#include "c6/relics.hpp"

#include "c6/capabilities.hpp"
#include "c6/npc.hpp"

#include <algorithm>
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

namespace c6 {

// Linux XP2 RVA 0x1fe4df0
std::int32_t initialization::StartingUnit::GetBarbarianTribeIndex() const {
    return barbarian_tribe;
}

// Linux XP2 RVA 0x263d340
NpcPlayer* BarbarianManager::GetPlayer() const {
    return player;
}

// Linux XP2 RVA 0x282eec0
bool BarbarianManager::IsPlotBarbarianCamp(const Map::Plot* plot) const {
    return plot && player->world.plots.at(plot->index).improvement == improvement;
}

// Linux XP2 RVA 0x20a8e70
PlotCoord BarbarianTribe::GetCampLocation() const {
    return camp;
}

// Linux XP2 RVA 0x2830fe0
const BarbarianTribe* BarbarianManager::GetTribe(std::int32_t index) const {
    return index >= 0 && index < std::ssize(tribes) ? &tribes[index] : nullptr;
}

// Linux XP2 RVA 0x2831020
BarbarianTribe* BarbarianManager::EditTribe(std::int32_t index) {
    return index >= 0 && index < std::ssize(tribes) ? &tribes[index] : nullptr;
}

// Linux XP2 RVA 0x263cf10
BarbarianTribe* BarbarianManager::GetTribe(std::int32_t index) {
    return EditTribe(index);
}

// Linux XP2 RVA 0x2831070
const BarbarianTribe* BarbarianManager::GetTribeByCampLocation(PlotCoord at) const {
    if (at.IsValid())
        for (const auto& tribe : tribes)
            if (tribe.GetCampLocation() == at) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x28310f0
BarbarianTribe* BarbarianManager::EditTribeByCampLocation(PlotCoord at) {
    if (at.IsValid())
        for (auto& tribe : tribes)
            if (tribe.GetCampLocation() == at) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x263d2a0
BarbarianTribe* BarbarianManager::GetTribeByCampLocation(PlotCoord at) {
    return EditTribeByCampLocation(at);
}

// Linux XP2 RVA 0x282cbc0
bool HigherInciteWeight(const InciteTargets::value_type& a, const InciteTargets::value_type& b) {
    return a.second > b.second;
}

// Linux XP2 RVA 0x2829c60
void StableSortItems(InciteTargets& targets) {
    std::stable_sort(targets.begin(), targets.end(), HigherInciteWeight);
}

// Linux XP2 RVA 0x2708fc0
InciteTargets BarbarianTribe::GetInciteTargets() const {
    return incite_targets;
}

// Linux XP2 RVA 0x2828810
void BarbarianTribe::AddInciteTarget(std::int32_t player) {
    auto found = std::find_if(incite_targets.begin(), incite_targets.end(),
                              [player](auto entry) { return entry.first == player; });
    if (found == incite_targets.end()) incite_targets.emplace_back(player, 1);
    else found->second = static_cast<std::int32_t>(found->second + 1u);
    StableSortItems(incite_targets);
}

// Linux XP2 RVA 0x2828880
InciteTargets BarbarianTribe::GetAvailableInciteTargetsForPlayer(
        std::int32_t player, const diplomacy::DiplomaticRelations& relations) const {
    InciteTargets result;
    if (player == -1 || !relations.valid(player)) return result;
    const auto& diplomacy = relations.player(player);
    for (auto target : incite_targets)
        if (target.first != player && diplomacy.HasMet(target.first, relations))
            result.push_back(target);
    return result;
}

// Linux XP2 RVA 0x2828950
std::int32_t BarbarianTribe::SelectInciteTarget(
        std::int32_t player, const diplomacy::DiplomaticRelations& relations) const {
    auto choices = GetAvailableInciteTargetsForPlayer(player, relations);
    return choices.empty() ? -1 : choices.front().first;
}

// Linux XP2 RVA 0x2637890
bool Clans::IsActive(const capabilities::Manager& rules) {
    return rules.HasCapability(0x6e293fcc);
}

// Linux XP2 RVA 0x2639ab0
void Clans::OnForeignUnitMovedNearCamp(BarbarianManager& manager, bool active, const TurnUnit* unit,
                                       const Map::Plot* plot) {
    if (!active || !unit || !plot) return;
    auto* tribe = manager.GetTribeByCampLocation(plot->location);
    if (tribe && unit->movement.owner != manager.GetPlayer()->id)
        tribe->AddInciteTarget(unit->movement.owner);
}

// Linux XP2 RVA 0x2639930
void Clans::OnViewForeignUnit(BarbarianManager& manager, bool active, const TurnUnit* unit,
                              const Map::Plot* origin, const initialization::StartingGrants& units) {
    if (!active || !unit) return;
    const auto barbarian = manager.GetPlayer()->id;
    const auto owner = unit->movement.owner;
    const auto& occupants = units.occupants;
    for (std::int32_t layer = 0; layer < occupants.GetLayerCount(); ++layer) {
        for (auto entry : occupants.GetUnitsByIndex(origin->location, layer)) {
            const auto& source = units.players.at(entry.owner).units.at(entry.id);
            if (source.owner != barbarian) continue;
            const auto index = source.GetBarbarianTribeIndex();
            if (index < 0) continue;
            auto* tribe = manager.GetTribe(index);
            if (owner != barbarian && tribe) tribe->AddInciteTarget(owner);
        }
    }
}

} // namespace c6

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
    if (units.hero_manager && units.hero_manager->IsActive())
        units.hero_manager->OnEncounterUnit(viewer, unit.type);
    if (encountered) encountered(viewer, unit.type);
}

// Linux XP2 RVA 0x2bf49d0
void Discovery::ViewUnit(Id viewer, const TurnUnit& unit, Id origin, bool) {
    ViewUnit(viewer, unit);
    if (unit.movement.owner == viewer || !units.game.IsBarbarian(viewer) || !active_clans()) return;
    if (const auto* plot = tiles.map.GetPlot(origin)) {
        if (barbarians) Clans::OnViewForeignUnit(*barbarians, active_clans(), &unit, plot, units);
        else if (clan_sighting) clan_sighting(unit, *plot);
    }
}

bool Discovery::active_clans() const {
    const auto* caps = units.game.capability_manager;
    return caps ? Clans::IsActive(*caps) : clans_active;
}

// Linux XP2 RVA 0x2bf53f0
void Discovery::VisitCamp(const TurnUnit& unit, const Map::Plot* plot) {
    if (barbarians->IsPlotBarbarianCamp(plot))
        Clans::OnForeignUnitMovedNearCamp(*barbarians, active_clans(), &unit, plot);
}

// Linux XP2 RVA 0x2bf4a70
void Discovery::UnitMoved(const TurnUnit& unit, PlotCoord) {
    const auto location = unit.location;
    if (!location.IsValid()) return;
    auto& game = units.game;
    const auto owner = unit.movement.owner;
    for (Id viewer : game.lists.alive) {
        if (viewer == owner) continue;
        if (game.visibility->GetVisibility(viewer).IsVisible(location)) ViewUnit(viewer, unit);
        if (game.IsBarbarian(viewer) && active_clans()) {
            if (!barbarians) throw std::logic_error("clan movement needs a barbarian manager");
            tiles.map.IterateNeighbors(unit.location.x, unit.location.y, 1,
                [&](const Map::Plot* plot) { VisitCamp(unit, plot); });
        }
    }
}

void Discovery::after_placement(Id owner, Index id, PlotCoord previous) {
    if (auto unit = GetUnit({static_cast<std::int16_t>(owner), 0, id})) {
        if (contacts) contacts->UnitMoved(*unit, previous);
        UnitMoved(*unit, previous);
    }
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
            if (auto* heroes = rules.units.hero_manager; heroes && heroes->IsActive())
                heroes->OnFindNewContinent(id, continent);
            game_.GetSignals().find_new_continent.Emit(id, continent);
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
            if (auto* heroes = rules.units.hero_manager; heroes && heroes->IsActive())
                heroes->OnFindWonder(id, tile.feature);
            game_.GetSignals().find_wonder.Emit(id, tile.feature, plot->location);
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
    game_.GetSignals().world_circumnavigated.Emit(id, plot->location);
    if (rules.circumnavigated) rules.circumnavigated(id, plot->location);
}

} // namespace c6::visibility

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>
// XP2 pending 0x2709000
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedVector(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &) {
    throw "TODO: reconstruct 0x2709000";
}
// XP2 pending 0x282b5c0
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> & GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::operator=(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1> &) {
    throw "TODO: reconstruct 0x282b5c0";
}
// XP2 pending 0x28292e0
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedVector() {
    throw "TODO: reconstruct 0x28292e0";
}
// XP2 pending 0x26a6180
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::~WeightedVector() {
    throw "TODO: reconstruct 0x26a6180";
}
// XP2 pending 0x2829c20
unsigned int GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::push_back(const GameCore::PlayerTypes & element, int iWeight) {
    throw "TODO: reconstruct 0x2829c20";
}
// XP2 pending 0x28293c0
void GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::clear() {
    throw "TODO: reconstruct 0x28293c0";
}
// XP2 pending 0x26a6170
int GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::size() const {
    throw "TODO: reconstruct 0x26a6170";
}
// XP2 pending 0x2829c00
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::begin() {
    throw "TODO: reconstruct 0x2829c00";
}
// XP2 pending 0x2708f60
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::begin() const {
    throw "TODO: reconstruct 0x2708f60";
}
// XP2 pending 0x2829c10
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::iterator GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::end() {
    throw "TODO: reconstruct 0x2829c10";
}
// XP2 pending 0x2708f70
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::const_iterator GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::end() const {
    throw "TODO: reconstruct 0x2708f70";
}
// XP2 pending 0x282b670
void GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x282b670";
}
// XP2 pending 0x282a230
void GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x282a230";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement
// XP2 pending 0x282b7b0
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x282b7b0";
}
// XP2 pending 0x2708f80
GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x2708f80";
}
// XP2 pending 0x282b7c0
void GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x282b7c0";
}
// XP2 pending 0x282a350
void GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x282a350";
}
#endif // XP2 scaffold

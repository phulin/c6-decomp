#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/City/Buildings/Relics.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31dd0
bool Instance::HasFoundContinent(Simulation::Initialization::Id continent) const {
    return static_cast<Simulation::Initialization::Hash>(continent) < found_continents.size() && found_continents[continent];
}

// Linux XP2 RVA 0x2b31e10
void Instance::SetHasFoundContinent(Simulation::Initialization::Id continent, bool value) {
    if (static_cast<Simulation::Initialization::Hash>(continent) < found_continents.size()) found_continents[continent] = value;
}

// Linux XP2 RVA 0x2b31e60
bool Instance::GetRevealedFeature(Simulation::Initialization::Id feature) const {
    return static_cast<Simulation::Initialization::Hash>(feature) < revealed_features.size() && revealed_features[feature];
}

// Linux XP2 RVA 0x2b31ea0
void Instance::SetRevealedFeature(Simulation::Initialization::Id feature, bool value) {
    if (static_cast<Simulation::Initialization::Hash>(feature) < revealed_features.size()) revealed_features[feature] = value;
}

// Linux XP2 RVA 0x2b31f30
bool Instance::HasEncountered(Simulation::Initialization::Id unit) const {
    return encountered_units.at(unit);
}

// Linux XP2 RVA 0x2b31f50
void Instance::SetHasEncountered(Simulation::Initialization::Id unit, bool value) {
    encountered_units.at(unit) = value;
}

// Linux XP2 RVA 0x242d2b0
bool Instance::HasCircumnavigatedWorld() const {
    return circumnavigated;
}

// Linux XP2 RVA 0x2bc5860
void Instance::SetHasCircumnavigatedWorld(bool value) {
    circumnavigated = value;
}

} // namespace GameCore::Player

namespace GameCore::Map {

// Linux XP2 RVA 0x2a4e530
Simulation::Initialization::Id UnitContainer::GetLayerCount() const {
    return static_cast<Simulation::Initialization::Id>(layers.size());
}

// Linux XP2 RVA 0x2424230
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnitsByIndex(Simulation::PlotCoord location, Simulation::Initialization::Id index) const {
    return GetUnitsByIndex(location.x, location.y, index);
}

// Linux XP2 RVA 0x2a4e770
std::span<const Simulation::Initialization::Occupant> UnitContainer::GetUnitsByIndex(Simulation::Initialization::Id x, Simulation::Initialization::Id y, Simulation::Initialization::Id index) const {
    if (index >= 0 && index < GetLayerCount()) {
        if (const auto* found = layers[index].Get({x, y})) return *found;
    }
    return {};
}

} // namespace GameCore::Map

namespace Simulation::PlotYield {

// Linux XP2 RVA 0x20f3320
Index Plot::GetContinentType() const {
    return continent;
}

// Linux XP2 RVA 0x2bca550
bool Plot::IsGoodyNotify(const GameCore::AI::ValueManager& defs) const {
    if (improvement < 0 || improvement >= std::ssize(defs.improvements)) return false;
    const auto& row = defs.improvements[improvement];
    return row.goody && row.goody_notify;
}

} // namespace Simulation::PlotYield

namespace GameCore::Player {

// Linux XP2 RVA 0x2bc5850
Simulation::Religion::Id Religion::GetNaturalWonderRelic() const {
    return natural_wonder_relic;
}

} // namespace GameCore::Player

namespace GameCore::Unit {

// Linux XP2 RVA 0x1fe4df0
std::int32_t Instance::GetBarbarianTribeIndex() const {
    return barbarian_tribe;
}

} // namespace GameCore::Unit

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263d340
Simulation::NpcPlayer* Manager::GetPlayer() const {
    return player;
}

// Linux XP2 RVA 0x282eec0
bool Manager::IsPlotBarbarianCamp(const GameCore::Map::IInstance::Plot* plot) const {
    return plot && player->world.plots.at(plot->index).improvement == improvement;
}

// Linux XP2 RVA 0x20a8e70
Simulation::PlotCoord Instance::GetCampLocation() const {
    return camp;
}

// Linux XP2 RVA 0x2830fe0
const Instance* Manager::GetTribe(std::int32_t index) const {
    return index >= 0 && index < std::ssize(tribes) ? &tribes[index] : nullptr;
}

// Linux XP2 RVA 0x2831020
Instance* Manager::EditTribe(std::int32_t index) {
    return index >= 0 && index < std::ssize(tribes) ? &tribes[index] : nullptr;
}

// Linux XP2 RVA 0x263cf10
Instance* Manager::GetTribe(std::int32_t index) {
    return EditTribe(index);
}

// Linux XP2 RVA 0x2831070
const Instance* Manager::GetTribeByCampLocation(Simulation::PlotCoord at) const {
    if (at.IsValid())
        for (const auto& tribe : tribes)
            if (tribe.GetCampLocation() == at) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x28310f0
Instance* Manager::EditTribeByCampLocation(Simulation::PlotCoord at) {
    if (at.IsValid())
        for (auto& tribe : tribes)
            if (tribe.GetCampLocation() == at) return &tribe;
    return nullptr;
}

// Linux XP2 RVA 0x263d2a0
Instance* Manager::GetTribeByCampLocation(Simulation::PlotCoord at) {
    return EditTribeByCampLocation(at);
}

} // namespace GameCore::Barbarian

namespace Simulation {

// Linux XP2 RVA 0x282cbc0
bool HigherInciteWeight(const InciteTargets::value_type& a, const InciteTargets::value_type& b) {
    return a.second > b.second;
}

// Linux XP2 RVA 0x2829c60
void StableSortItems(InciteTargets& targets) {
    std::stable_sort(targets.begin(), targets.end(), HigherInciteWeight);
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2708fc0
Simulation::InciteTargets Instance::GetInciteTargets() const {
    return incite_targets;
}

// Linux XP2 RVA 0x2828810
void Instance::AddInciteTarget(std::int32_t player) {
    auto found = std::find_if(incite_targets.begin(), incite_targets.end(),
                              [player](auto entry) { return entry.first == player; });
    if (found == incite_targets.end()) incite_targets.emplace_back(player, 1);
    else found->second = static_cast<std::int32_t>(found->second + 1u);
    Simulation::StableSortItems(incite_targets);
}

// Linux XP2 RVA 0x2828880
Simulation::InciteTargets Instance::GetAvailableInciteTargetsForPlayer(
        std::int32_t player, const GameCore::Game::DiplomaticRelations& relations) const {
    Simulation::InciteTargets result;
    if (player == -1 || !relations.valid(player)) return result;
    const auto& diplomacy = relations.player(player);
    for (auto target : incite_targets)
        if (target.first != player && diplomacy.HasMet(target.first, relations))
            result.push_back(target);
    return result;
}

// Linux XP2 RVA 0x2828950
std::int32_t Instance::SelectInciteTarget(
        std::int32_t player, const GameCore::Game::DiplomaticRelations& relations) const {
    auto choices = GetAvailableInciteTargetsForPlayer(player, relations);
    return choices.empty() ? -1 : choices.front().first;
}

// Linux XP2 RVA 0x2637890
bool ClansManager::IsActive(const GameCore::Game::Capabilities::Manager& rules) {
    return rules.HasCapability(0x6e293fcc);
}

// Linux XP2 RVA 0x2639ab0
void ClansManager::OnForeignUnitMovedNearCamp(Manager& manager, bool active, const Simulation::TurnUnit* unit,
                                       const GameCore::Map::IInstance::Plot* plot) {
    if (!active || !unit || !plot) return;
    auto* tribe = manager.GetTribeByCampLocation(plot->location);
    if (tribe && unit->movement.owner != manager.GetPlayer()->id)
        tribe->AddInciteTarget(unit->movement.owner);
}

// Linux XP2 RVA 0x2639930
void ClansManager::OnViewForeignUnit(Manager& manager, bool active, const Simulation::TurnUnit* unit,
                              const GameCore::Map::IInstance::Plot* origin, const Simulation::Initialization::StartingGrants& units) {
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

} // namespace GameCore::Barbarian

namespace Simulation::Visibility {

// Linux XP2 RVA 0x2c15810
std::optional<TurnUnit> Discovery::GetUnit(GameCore::Player::ComponentID target) const {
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
    game.GetSignals().encounter_unit.Emit(viewer, unit.type);
    if (encountered) encountered(viewer, unit.type);
}

// Linux XP2 RVA 0x2bf49d0
void Discovery::ViewUnit(Id viewer, const TurnUnit& unit, Id origin, bool) {
    ViewUnit(viewer, unit);
    if (unit.movement.owner == viewer || !units.game.IsBarbarian(viewer) || !active_clans()) return;
    if (const auto* plot = tiles.map.GetPlot(origin)) {
        if (barbarians) GameCore::Barbarian::ClansManager::OnViewForeignUnit(*barbarians, active_clans(), &unit, plot, units);
        else if (clan_sighting) clan_sighting(unit, *plot);
    }
}

bool Discovery::active_clans() const {
    const auto* caps = units.game.capability_manager;
    return caps ? GameCore::Barbarian::ClansManager::IsActive(*caps) : clans_active;
}

// Linux XP2 RVA 0x2bf53f0
void Discovery::VisitCamp(const TurnUnit& unit, const GameCore::Map::IInstance::Plot* plot) {
    if (barbarians->IsPlotBarbarianCamp(plot))
        GameCore::Barbarian::ClansManager::OnForeignUnitMovedNearCamp(*barbarians, active_clans(), &unit, plot);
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
                [&](const GameCore::Map::IInstance::Plot* plot) { VisitCamp(unit, plot); });
        }
    }
}

void Discovery::after_placement(Id owner, Index id, PlotCoord previous) {
    if (auto unit = GetUnit({static_cast<std::int16_t>(owner), 0, id})) {
        if (contacts) contacts->UnitMoved(*unit, previous);
        UnitMoved(*unit, previous);
    }
}

}

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bc3790
void Manager::ViewPlotContents(Simulation::Visibility::Id id, Simulation::Visibility::Id index, Simulation::Visibility::Id origin, bool first, Simulation::Visibility::State state,
                               GameCore::Player::ComponentID source) {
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
    if (state == Simulation::Visibility::State::visible) {
        const auto& occupants = rules.units.occupants;
        for (Simulation::Visibility::Id i = 0; i < occupants.GetLayerCount(); ++i) {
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
            game_.GetSignals().find_new_continent.Emit(id, continent);
            if (rules.found_continent) rules.found_continent(id, continent);
            if (scout) game_.GetSignals().unit_find_new_continent.Emit(
                rules.units.players.at(source.owner).FindByID(source.id), tile.GetContinentType());
            if (scout && rules.unit_continent) rules.unit_continent(*scout, tile.GetContinentType());
            if (rules.notify) rules.notify(id, 0x342afde6, plot->location);
        }
    }

    if (first && state != Simulation::Visibility::State::unknown) {
        const auto& defs = rules.tiles.defs;
        if (tile.IsGoodyNotify(defs) && rules.notify) rules.notify(id, 0xe5cc5a74, plot->location);
        if (tile.IsNaturalWonder(defs) && !player.GetRevealedFeature(tile.feature)) {
            player.SetRevealedFeature(tile.feature, true);
            game_.GetSignals().find_wonder.Emit(id, tile.feature, plot->location);
            if (rules.found_wonder) rules.found_wonder(id, tile.feature, plot->location);
            if (scout) game_.GetSignals().unit_find_wonder.Emit(
                rules.units.players.at(source.owner).FindByID(source.id), tile.feature, plot->location);
            if (scout && rules.unit_wonder) rules.unit_wonder(*scout, tile.feature, plot->location);
            if (rules.notify) rules.notify(id, 0xb1c06f51, plot->location);
            const auto& faith = rules.units.State(id).religion;
            if (faith.GetNaturalWonderRelic() > 0 && player.capital) {
                const auto capital = *player.capital;
                for (Simulation::Visibility::Id n = 0; n < faith.GetNaturalWonderRelic(); ++n) {
                    if (const auto* recipient = rules.relic_players.at(id))
                        recipient->CreateRelic(capital, Simulation::Relics::natural_wonder);
                    else if (rules.create_relic) rules.create_relic(id, capital, Simulation::Relics::natural_wonder);
                    else throw std::logic_error("missing relic creation");
                }
            }
        }
    }
    if (state != Simulation::Visibility::State::visible || !first || player.HasCircumnavigatedWorld()) return;
    const auto& view = GetVisibility(id);
    for (Simulation::Visibility::Id x = 0; x < game_.map->GetGridWidth(); ++x) {
        Simulation::Visibility::Id y = 0;
        while (y < game_.map->GetGridHeight() && !view.IsRevealed(x, y)) ++y;
        if (y == game_.map->GetGridHeight()) return;
    }
    player.SetHasCircumnavigatedWorld(true);
    game_.GetSignals().world_circumnavigated.Emit(id, plot->location);
    if (rules.circumnavigated) rules.circumnavigated(id, plot->location);
}

} // namespace GameCore::Map::Player::Visibility

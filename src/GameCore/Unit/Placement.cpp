#include "GameCore/Unit/Placement.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "Simulation/UnitPlacement.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c41520
Placement::PLACEMENT_RESULT Placement::Set(Instance* unit, const PlotCoord& where, unsigned int options,
                                          unsigned int validation) {
    if (!unit->roster) throw std::invalid_argument("unit placement requires a roster");
    auto& grants = *unit->roster;
    const auto initial = unit->GetLocation();
    auto destination = where;
    auto result = VALID_LOCATION;
    if (options & PLACEMENT_VALIDATE_LOCATION) {
        auto alternate = PlotCoord::Default();
        result = static_cast<PLACEMENT_RESULT>(
            grants.IsValidLocation(*unit, destination, validation, &alternate, INT32_MAX));
        if (result == INVALID_LOCATION) return result;
        if (result == VALID_ALTERNATE_LOCATION) destination = alternate;
    }
    Simulation::Initialization::UnitPlacement(grants, *unit).Apply(initial, destination, options);
    return result;
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

Id UnitPlacement::DefaultLayer(const StartingGrants& grants, const GameCore::Unit::Instance& unit) {
    // Retain a supplied nonzero layer on synthetic definitions.
    const auto layer = grants.types.at(unit.GetType()).layer;
    return layer ? layer : GameCore::Rules::Placement::Instance::GetDefaultMapLayer(grants, &unit);
}

UnitPlacement::UnitPlacement(StartingGrants& world, GameCore::Unit::Instance& subject)
    : key(UnitLifetime::GetComponentID(subject)), operations(subject.operations), grants(&world), unit(&subject) {}

UnitPlacement::UnitPlacement(GameCore::Unit::Operations::Manager& member, SkipTurn::MoveServices& world,
                             StartingGrants* live)
    : rules(world.placement_rules), key{GameCore::PlayerTypes(member.context.owner), member.context.unit_id, GameCore::Player::ComponentID::UNIT},
      operations(member.operations), grants(live ? live : world.ordinary.grants),
      actor(&member), services(&world) {}

void UnitPlacement::Signal(GrantStep step, Id prior) const {
    if (grants && grants->dispatch) grants->dispatch(step, int(key.GetOwner()), unit, prior);
}

Id UnitPlacement::LocalVisibility(Simulation::Movement::Unit& moving, PlotCoord location, bool arriving) const {
    if (services && services->ordinary.visibility_state)
        return services->ordinary.visibility_state(*actor, location, arriving);
    if (!grants) return 0;
    const auto& game = grants->game;
    if (grants->locally_visible) {
        if (!grants->locally_visible(*unit, location, arriving)) return 0;
        const auto& revealed = grants->placement.revealed_state;
        return arriving && revealed ? revealed(location) : 2;
    }
    auto* manager = game.visibility;
    const auto local = game.processor.local_player;
    const auto viewer = local == -1 ? game.local_observer : local;
    if (!manager) return 0;
    if (arriving && local != -1) {
        if (local == int(key.GetOwner())) return 2;
        const auto& owner = manager->GetVisibility(int(key.GetOwner()));
        if (owner.HasOutgoingVisibilityTo(local) && !owner.HasOutgoingVisibilityBlocker(local)) return 2;
    }
    if (viewer != 1000 && !manager->IsValid(viewer)) return 0;
    const auto& sight = manager->GetVisibility(viewer);
    TurnUnit view{moving, unit->health, operations, {}, nullptr, location, unit->type,
                  unit->hero_class, unit->IsHuman(game)};
    return sight.IsVisible(location) && sight.IsVisible(&view)
        ? static_cast<Id>(sight.GetRevealedState(location)) : 0;
}

void UnitPlacement::Report(const PlacementReport& report) const {
    if (services && services->ordinary.report) services->ordinary.report(*actor, report);
    else if (grants && grants->placement.report) grants->placement.report(*unit, report);
}

void UnitPlacement::CityChanged(const GameCore::Map::IInstance::Plot& p, bool arrival) const {
    if (!grants || !grants->plot) return;
    const auto& placement = grants->placement;
    if (!placement.report && !placement.city_unit_changed && !(services && services->ordinary.report)) return;
    const auto attributes = grants->plot(*unit, p);
    if (!attributes.city && !attributes.district) return;
    if (placement.city_unit_changed && attributes.owning_city.IsValid())
        placement.city_unit_changed(attributes.owning_city);
    const Hash event = attributes.city ? (arrival ? 0x89facdc3u : 0x8ee31e6fu)
                                       : (arrival ? 0xc1f57315u : 0x4ce3627au);
    Report({.event = event, .location = p.location,
            .target = attributes.city ? attributes.owning_city : attributes.district_id});
}

Id UnitPlacement::Set(PlotCoord destination, Hash options, Hash validation) {
    const auto initial = operations.location;
    Id status = 1;
    if (options & 1) {
        PlotCoord alternate = invalid;
        status = rules
            ? rules->IsValidLocation(actor->unit, destination, validation, &alternate, INT32_MAX, {})
            : services
            ? services->validate(actor->unit, destination, validation, &alternate, INT32_MAX, {})
            : grants->IsValidLocation(*unit, destination, validation, &alternate, INT32_MAX);
        if (!status) return 0;
        if (status == 2) destination = alternate;
    }
    Apply(initial, destination, options);
    return status;
}

void UnitPlacement::Apply(PlotCoord initial, PlotCoord destination, Hash options) {
    using enum GameCore::Unit::Placement::PLACEMENT_OPTIONS;
    const auto from = operations.location;
    if (!actor && !grants->game.map) {
        operations.SetLocation(destination);
        grants->game.GetSignals().unit_moved.Emit(unit, from, destination);
        Signal(GrantStep::entry_effects, -1);
        return;
    }
    if (actor && !actor->context.map) throw std::invalid_argument("missing operation map");
    const auto& map = actor ? *actor->context.map : *grants->game.map;
    const auto* dest = map.GetPlot(destination);
    if (destination.IsValid() && (!dest || (!actor && !grants->plot)))
        throw std::invalid_argument("missing placement destination");
    if (actor && (!map.IsPlot(from) || !map.IsPlot(destination)))
        throw std::invalid_argument("operation placement requires deployed units");

    auto* effects = services ? &services->ordinary : nullptr;
    auto* roster = bases ? bases->roster : nullptr;
    auto* occupants = bases ? &bases->occupants : nullptr;
    auto* counts = bases ? &bases->layer_zero_counts : nullptr;
    if (grants) {
        roster = actor ? &grants->players.at(int(key.GetOwner())) : &grants->State(int(key.GetOwner()));
        occupants = &grants->occupants;
        counts = &grants->layer_zero_counts;
    }
    auto& moving = actor ? actor->unit : roster->movement.units.at(key.GetID());
    if (actor && roster) {
        unit = &roster->units.at(key.GetID());
        if (&unit->operations != &operations || &roster->movement.units.at(key.GetID()) != &moving)
            throw std::invalid_argument("placement requires the live roster");
    }
    auto* sight = effects ? effects->unit_sight : nullptr;
    if (!sight && grants) sight = grants->unit_sight;
    const Id prior = from.IsValid() ? map.GetPlotIndex(from) : -1;
    const bool was_embarked = moving.IsEmbarked();
    const bool was_visible = from.IsValid() && LocalVisibility(moving, from, false);
    Id layer = -1;
    if (from.IsValid()) {
        if (occupants) layer = occupants->RemoveUnit(key, from, -1);
        else effects->remove(*actor, from);
        if (layer == 0) {
            --(*counts)[prior];
            if (turn && !bases->owner.units) std::erase(bases->owner.plots[prior].layer_zero, turn);
        }
        if (layer != -1 && !destination.IsValid()) {
            if (sight) sight->UpdateMap(*unit, from, false);
            else Signal(GrantStep::remove_sight, prior);
        }
    }
    operations.SetLocation(destination);
    auto* formation = grants ? unit->EditFormation(*grants)
        : roster && moving.formation ? roster->movement.formations.Find(*moving.formation) : nullptr;
    if (formation) formation->location = destination;
    if (actor && actor->formation && &actor->formation->formation != formation)
        actor->formation->location = destination;
    if (unit) unit->trade.plot = dest ? dest->index : -1;
    if (!destination.IsValid()) return;
    if (turn) {
        turn->location = destination;
        turn->plot = bases->end_plot ? bases->end_plot(dest->index) : nullptr;
    }

    bool open_water = false;
    if (rules) {
        const auto& tile = rules->plot(destination);
        open_water = tile.water && !(tile.has_city_attributes && tile.IsDomainValid(moving.GetDomain()));
    } else if (grants && grants->plot) {
        const auto tile = grants->plot(*unit, *dest);
        open_water = tile.water && !tile.city_domain_valid;
    } else if (services && services->water) {
        open_water = services->water(destination);
    }
    const bool transition = open_water
        ? !was_embarked && (rules ? rules->CanEmbark(moving) : moving.can_embark) : was_embarked;
    if (occupants) {
        if (layer == -1) layer = grants ? DefaultLayer(*grants, *unit) : moving.layer;
        moving.layer = layer;
        if (unit) unit->layer = layer;
        occupants->AddUnit(key, destination, layer, map);
        if (layer == 0) {
            ++(*counts)[map.GetPlotIndex(destination)];
            if (turn && !bases->owner.units) bases->owner.plots[dest->index].layer_zero.push_back(turn);
        }
    } else effects->add(*actor, destination);

    const Hash transition_type = !transition ? none : open_water ? 0x0fbb4f61u : 0x23c8f020u;
    if (!from.IsValid() && grants && grants->placement.report) {
        const auto& game = grants->game;
        const Id observer = game.local_observer;
        const bool team = !grants->types.at(unit->type).team_visibility ||
            (static_cast<Hash>(observer) <= Initializer::scratch_id && game.GetPlayer(observer) &&
             game.GetPlayer(int(key.GetOwner())) && (observer == int(key.GetOwner()) ||
             (game.GetTeam(observer) != -1 && game.GetTeam(observer) == game.GetTeam(int(key.GetOwner())))));
        Report({.event = 0xb8515a41, .location = destination, .transition = transition_type,
            .charges = std::max(unit->build_charges, unit->GetReligion().GetSpreadCharges()),
            .first_placement = true, .team_visible = team});
    }
    const auto complete = [&] {
        if (actor) return actor->CompleteMovement();
        if (!operations.GetNeedsMovementCompletion()) return;
        operations.SetNeedsMovementCompletion(false);
        Signal(GrantStep::movement_completed, prior);
    };
    const Id visibility_state = LocalVisibility(moving, destination, true);
    const bool visible = visibility_state != 0;
    auto* visibility = grants ? grants->game.visibility : nullptr;
    const auto visibility_changed = [&] {
        complete();
        if (!(visibility && visibility->AreVisibilityUpdateMessagesDisabled()))
            Report({.event = 0xc1300ee7, .location = destination, .visible = visible,
                .was_visible = was_visible, .visibility_state = visibility_state, .first_placement = !from.IsValid()});
    };
    if (!was_visible && visible) visibility_changed();
    if (transition) {
        complete();
        if (moving.IsEmbarked() != open_water) {
            moving.embarked = open_water;
            if (unit) unit->health.embarked = open_water;
            if (turn) turn->health.embarked = open_water;
            if (effects && effects->embark_changed) effects->embark_changed(*actor, open_water, from.IsValid());
            else if (grants && grants->embark_changed) grants->embark_changed(*unit, open_water, from.IsValid());
            GameCore::Rules::Placement::Instance::EmbarkedStateChange(
                services ? services->player : roster->movement, key.GetID(), open_water, from.IsValid(),
                services ? services->reports : grants->reports);
        }
    }
    const bool air = moving.GetDomain() == 1;
    const bool defer = from.IsValid() && ((options & PLACEMENT_MOVEMENT_IS_JUMP) || ((options & PLACEMENT_ADJACENT_IS_MOVE) &&
        (air || map.GetPlotDistance(prior, dest->index) == 1)));
    if (defer) {
        operations.SetNeedsMovementCompletion(true);
        PlacementReport moved{!air && (options & PLACEMENT_MOVEMENT_IS_JUMP) ? 0xcc6f2070u : 0xbe121408u,
                              operations.location, transition_type, visible, was_visible};
        if (air && (options & PLACEMENT_MOVEMENT_IS_CHILD)) {
            if (grants && grants->placement.parent) moved.parent = grants->placement.parent(key);
            else if (bases) moved.parent = bases->owner.pairing.GetParent(
                {key.GetOwner(), key.GetID(), GameCore::Player::ComponentID::UNIT});
        }
        if (moved.parent && !moved.parent->IsValid()) moved.parent.reset();
        moved.moved.emplace(GameCore::Player::UnitID{key.GetOwner(), key.GetID()},
                            moved.location, was_visible, visible, transition_type,
                            moved.parent.value_or(GameCore::Player::ComponentID{}));
        GameCore::Reporting::Event::Send(moved.event, moved.moved->Get());
        Report(moved);
    } else {
        complete();
        Report({0x9deb82e7, operations.location});
    }
    if (effects && effects->report_move) effects->report_move(*actor, from);
    if (was_visible && !visible) visibility_changed();
    else if (transition) complete();

    if (sight) {
        auto& subject = unit ? *unit : sight->units.State(int(key.GetOwner())).units.at(key.GetID());
        sight->UpdateMap(subject, destination, true);
    } else if (effects && effects->update_sight) effects->update_sight(*actor, destination);
    else Signal(GrantStep::sight, prior);
    if (effects && effects->entry) effects->entry->placed(int(key.GetOwner()), key.GetID(), from);
    else if (grants && grants->entry) grants->entry->UnitMoved(*unit, from);
    else if (effects && effects->improvement_moved) effects->improvement_moved(*actor, from);
    else Signal(GrantStep::improvement_moved, prior);
    Fortify::SetFortifyTurns(operations, 0);
    PlacementPlot tile;
    if (grants && grants->plot) tile = grants->plot(*unit, *dest);
    if (tile.improvement || tile.fortification != 0) {
        if (!tile.improvement_pillaged && tile.fortification > 0)
            Fortify::SetFortifyTurns(operations, tile.fortification);
    } else {
        if (effects && effects->fortification_grants)
            tile.building_fortification = effects->fortification_grants(destination);
        for (const auto turns : tile.building_fortification)
            if (turns > 0) Fortify::SetFortifyTurns(operations, turns);
    }
    if (grants && unit) grants->game.GetSignals().unit_moved.Emit(unit, from, destination);
    if (effects && effects->aftermath) effects->aftermath(*actor, initial, from);
    else Signal(GrantStep::entry_effects, prior);
    CityChanged(*dest, true);
    if (grants && grants->check_siege) grants->check_siege(operations.location, int(key.GetOwner()));
    if (const auto* old = map.GetPlot(from)) CityChanged(*old, false);
    auto* placement = grants ? &grants->placement : nullptr;
    // XP2 vtable relocations 0x3ae3ab0 and 0x3ae3ab8.
    if (placement && placement->rule_60) placement->rule_60(*unit, destination); // AwardPostMoveBonuses
    if (placement && placement->rule_68) placement->rule_68(*unit, destination); // NotifyBarbarianApproach
    auto* discovery = effects ? effects->discovery : nullptr;
    if (!discovery && visibility) discovery = visibility->discovery;
    if (discovery) discovery->after_placement(int(key.GetOwner()), key.GetID(), from);
    else if (placement) {
        if (placement->diplomacy) placement->diplomacy(*unit, from);
        if (placement->units) placement->units(*unit, from);
    }
}

} // namespace Simulation::Initialization

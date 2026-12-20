#include "GameCore/Unit/Placement.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Rebase.hpp"
#include "Simulation/ClanBribes.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/TurnUnit.hpp"
#include "Simulation/UnitPlacement.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {

using GameCore::Unit::Placement;
using Geometry = GameCore::Map::IInstance::Plot;

const GameCore::Map::Instance* placementMap(const StartingGrants& grants) {
    const auto* map = grants.game.GetMap();
    return map && &map->grid == grants.game.map ? map : nullptr;
}

PlacementPlot placementTile(const StartingGrants& grants, const GameCore::Unit::Instance& unit, const Geometry& target) {
    auto tile = grants.plot ? grants.plot(unit, target) : PlacementPlot{};
    if (const auto* world = placementMap(grants)) {
        const auto& yields = world->build.yields;
        const auto& current = yields.plots.at(target.index);
        tile.impassable = current.impassable;
        if (current.GetTerrainType() != -1) {
            tile.terrain = current.GetTerrainType();
            tile.water = current.IsWater(yields.defs);
        }
        tile.owner = current.GetOwner();
        tile.district = current.GetDistrictType() != -1;
    }
    return tile;
}

const GameCore::Game::DiplomaticRelations* placementRelations(const StartingGrants& grants, Id a, Id b) {
    const auto* state = grants.game.player_lifecycle.diplomacy;
    if (!state) return nullptr;
    const auto& relations = state->contacts.relations;
    return relations.valid(a) && relations.valid(b) ? &relations : nullptr;
}

const Movement::Unit* selectDefender(const auto& list, Id defender_owner, Id attacker_owner,
                                     const Movement::Unit* attacker, Hash flags, auto resolve,
                                     auto delayed_death, auto atWar, auto visible) {
    const bool bypass = (flags & 0x20) && attacker && attacker->bypass_combat;
    const Movement::Unit* best = nullptr;
    for (const auto& entry : list) {
        const auto* other = resolve(entry);
        if (!other || delayed_death(*other) ||
            (defender_owner != -1 && defender_owner != other->owner) ||
            other->owner == attacker_owner ||
            ((flags & 1) && attacker_owner != -1 && !atWar(other->owner, attacker_owner)) ||
            (!(flags & 8) && !bypass && !Fortify::IsCombat(*other)) || other == attacker ||
            !visible(*other) ||
            ((flags & 4) && (!other->CanMove() || other->IsCargo())) ||
            ((flags & 0x10) && other->domain == 1)) {
            continue;
        }
        if ((attacker && attacker->religious_strength > 0 && other->religious_strength > 0)
            || (bypass && (other->formation_class == 1 ||
                           (other->embarked && !other->fight_while_embarked)))) {
            return other;
        }
        if (Movement::IsBetterDefenderThan(other, best)) {
            best = other;
        }
    }
    return best;
}

const Movement::Unit* rosterDefender(const StartingGrants& grants, const GameCore::Unit::Instance& unit,
                                     const Movement::Unit& moving, PlotCoord location, Hash flags,
                                     const PlacementPlot& tile) {
    // 0x28c9eb6..0x28c9eda forwards even the off-map layer unchanged.
    const auto layer = unit.GetLocationLayer(grants.occupants);
    const auto* sight = grants.game.visibility;
    const bool check = sight && sight->IsValid(unit.owner);
    return selectDefender(grants.occupants.GetUnits(location, layer), -1, unit.owner, &moving, flags,
        [&](const auto& key) -> const Movement::Unit* {
            const auto it = grants.players.find(int(key.GetOwner()));
            if (it == grants.players.end() || !it->second.units.contains(key.GetID())) return nullptr;
            return &it->second.movement.units.at(key.GetID());
        },
        [&](const auto& other) {
            return grants.players.at(other.owner).units.at(other.combat_unit_id).operations.IsDelayedDeath();
        },
        [&](Id other, Id subject) {
            if (const auto* relations = placementRelations(grants, other, subject))
                return grants.game.processor.players.at(subject).alive && relations->IsAtWar(other, subject);
            return other == tile.owner && tile.war;
        },
        [&](const auto& other) {
            if (!check) return true;
            // Both placement flag combinations bypass fog but retain the unit visibility gate.
            const auto& record = grants.players.at(other.owner).units.at(other.combat_unit_id);
            const auto* def = record.GetDefinition(grants);
            return record.GetLocation().IsValid() && def && !def->team_visibility;
        });
}

bool occupied(const StartingGrants& grants, const GameCore::Unit::Instance& unit, PlotCoord location, Id layer) {
    for (const auto& other : grants.occupants.GetUnits(location, layer)) {
        if (int(other.GetOwner()) != unit.owner) return true;
        if (other.GetID() != unit.id &&
            grants.AreUnitsOfSameType(unit, grants.players.at(unit.owner).units.at(other.GetID()), false)) return true;
    }
    return false;
}

const Geometry* search(const StartingGrants& grants, const GameCore::Unit::Instance& unit, PlotCoord center,
                       Id range, bool skip_center, auto valid) {
    if (!grants.game.map || (!grants.plot && !placementMap(grants)))
        throw std::logic_error("alternate placement requires map queries");
    const auto& map = *grants.game.map;
    const auto* world = placementMap(grants);
    const auto* sight = grants.game.visibility;
    const auto* viewer = sight && sight->IsValid(unit.owner) ? &sight->GetVisibility(unit.owner) : nullptr;
    Id layer = unit.GetLocationLayer(grants.occupants);
    if (layer == -1) layer = UnitPlacement::DefaultLayer(grants, unit);
    const auto* origin = map.GetPlot(center);
    if (!origin) return nullptr;
    const auto areaOf = [&](const Geometry& p) {
        if (world && Hash(p.index) < world->build.tiles.size()) {
            if (const auto* area = world->BorrowPlot(p.index)->GetArea()) return area->first;
        }
        return grants.plot ? grants.plot(unit, p).area : -1;
    };
    Id area = areaOf(*origin);
    const auto& moving = grants.players.at(unit.owner).movement.units.at(unit.id);
    if (moving.GetDomain() == 0 && !placementTile(grants, unit, *origin).water) {
        const auto closest = world ? world->GetTerrainBuilder().GetClosestWater(center, 31, -1)
            : grants.closest_water ? grants.closest_water(center, 31, -1) : invalid;
        if (const auto* water = map.GetPlot(closest)) area = areaOf(*water);
    }
    Id score = INT32_MAX;
    const Geometry* best = nullptr;
    for (std::int64_t q = -std::int64_t{range}; q <= range; ++q) {
        for (std::int64_t r = -std::int64_t{range}; r <= range; ++r) {
            const auto* candidate = map.GetPlotFromDeltaWithRangeCheck(center, q, r, range);
            if (!candidate || (skip_center && q == 0 && r == 0)) continue;
            const auto location = candidate->location;
            if (!valid(location)) continue;
            if (!(viewer ? viewer->IsRevealed(location) : grants.plot && grants.plot(unit, *candidate).revealed)) continue;
            if (occupied(grants, unit, location, layer)) continue;
            const auto distance = map.GetPlotDistance(center, location);
            const Id cost = areaOf(*candidate) == area ? distance : static_cast<Id>(3u * distance);
            if (cost < score) {
                score = cost;
                best = candidate;
            }
        }
    }
    return best;
}

// Movement and starting-state queries expose different plot and definition stores.
// Keep all rejection gates, including mandatory calls after rejection, in one order.
struct LocationCheck {
    const Movement::Unit& moving;
    const StartingGrants* grants;
    const GameCore::Unit::Instance* live;
    const GameCore::Rules::Players::Shared::Instance* rules;
    const Movement::UnitDefinition* definition;

    bool accepts(const Geometry& target, Hash flags, auto filter) const {
        const auto location = target.location;
        const auto* p = rules ? &rules->plot(location) : nullptr;
        const auto tile = rules ? PlacementPlot{} : placementTile(*grants, *live, target);
        const auto* type = rules ? nullptr : live->GetDefinition(*grants);
        const auto* world = live ? placementMap(*grants) : nullptr;
        const auto* native = world && GameCore::Context::Globals::GetMap() == world &&
            GameCore::Context::Globals::GetDefinitions()
            ? GameCore::Definitions::GetUnitDefinitions().At(live->GetType()) : nullptr;
        const bool spy = native ? native->m_Spy : type ? type->spy : definition && definition->spy;
        const bool trader = native ? native->m_MakeTradeRoute : type ? type->trader : definition && definition->trader;
        const bool district = p ? p->district_type != -1 : tile.district;
        const auto domain = moving.GetDomain();
        const bool water = p ? p->water : tile.water;
        bool rejected = p ? p->impassable : tile.impassable;
        rejected |= moving.GetInvalidTerrain(p ? p->terrain : tile.terrain);
        if ((domain == 0 && !water && !(flags & 0x80)) ||
            (domain == 2 && water && !(rules ? rules->CanEmbark(moving) : moving.can_embark))) {
            rejected |= p ? !p->has_city_attributes || !p->IsDomainValid(domain) : !tile.city_domain_valid;
        }
        rejected |= spy && !district;
        const auto territory = p ? p->owner : tile.owner;
        const auto subject = moving.owner;
        const bool foreign = territory != -1 && territory != subject;
        if (!rejected && foreign) {
            const auto* host = live && Hash(territory) < grants->game.players.size()
                ? grants->game.players[territory].GetDiplomacy() : nullptr;
            rejected = host && Hash(moving.type) < host->blocked_entry.size()
                ? host->blocked_entry[moving.type]
                : rules ? rules->players.at(territory).IsBlockedEntry(moving.type) : tile.blocked_entry;
        }
        const Hash options = 0x108 | ((flags >> 3) & 1);
        std::optional<bool> defender;
        if (rules) {
            if (const auto* other = rules->GetBestDefender(location, -1, subject, &moving, options))
                defender = other->IsEmbarked();
        } else if (grants->defender) defender = grants->defender(*live, location, options);
        else if (const auto* other = rosterDefender(*grants, *live, moving, location, options, tile))
            defender = other->IsEmbarked();
        else if (tile.defender) defender = tile.defender_embarked;
        if (defender && (!(flags & 1) || (moving.IsEmbarked() && *defender))) rejected = true;
        rejected |= filter(target, p, type, native);
        if (rejected || !foreign || !(native || type || definition) || spy || trader) return !rejected;

        const auto* relations = live ? placementRelations(*grants, subject, territory) : nullptr;
        const bool war = relations ? grants->game.processor.players.at(territory).alive && relations->IsAtWar(subject, territory)
            : rules ? rules->IsAtWarWith(subject, territory) : tile.war;
        if (war) {
            if (p ? p->district && p->district->defensible : tile.defensible)
                rejected = moving.ranged_combat > moving.combat || moving.bombard_combat > moving.combat ||
                    (flags & 0x40) || (Fortify::IsCombat(moving) && !(flags & 1));
        } else if ((flags & 3) != 3) {
            if (!moving.IsEnterForeignLands()) {
                if (relations) {
                    rejected = !relations->player(subject).open_borders_from.at(territory) &&
                        !relations->IsAllied(subject, territory) && !relations->IsPermanentlyAllied(subject, territory) &&
                        relations->player(territory).enforce_borders;
                } else rejected = rules
                    ? !rules->HasOpenBordersFrom(subject, territory) && rules->players.at(territory).enforces()
                    : tile.borders_closed;
            }
            rejected |= district && (p ? p->district && p->district->base_defense_q8 > 0 : tile.district_defense_q8 > 0);
        }
        if (live) rejected |= ClanBribes::blocksPlacement(*grants, *live, territory);
        else {
            const auto* player = rules->players.at(subject).player;
            if (!player) throw std::invalid_argument("foreign placement requires a unit owner");
            if (player->civilization_level == 0xd959ec24 && moving.tribe >= 0 && rules->clans_active) {
                const auto turns = rules->bribe_turns(moving.tribe, territory);
                rejected |= turns && *turns > 0 && !rules->clan_excludes(moving.type);
            }
        }
        return !rejected;
    }

    Placement::PLACEMENT_RESULT validate(const GameCore::Map::IInstance& map, PlotCoord location, Hash flags,
                                         PlotCoord* output, Id range, auto filter, auto alternate) const {
        const auto* target = map.GetPlot(location);
        if (target && !(flags & 0x20) && accepts(*target, flags, filter)) {
            if (output) *output = target->location;
            return Placement::VALID_LOCATION;
        }
        if (flags & 0x30) {
            const auto* best = alternate(range == INT32_MAX ? 10 : range);
            if (output && best) {
                *output = best->location;
                return Placement::VALID_ALTERNATE_LOCATION;
            }
        }
        return Placement::INVALID_LOCATION;
    }
};

LocationCheck rosterCheck(const StartingGrants& grants, const GameCore::Unit::Instance& unit) {
    if (!grants.game.map || (!grants.plot && !placementMap(grants)))
        throw std::logic_error("placement requires map queries");
    return {grants.players.at(unit.owner).movement.units.at(unit.id), &grants, &unit, nullptr, nullptr};
}

} // namespace

bool StartingGrants::Conflict(const GameCore::Unit::Instance& unit, PlotCoord location, Id layer) const {
    return occupied(*this, unit, location, layer);
}

const Geometry* StartingGrants::FindAlternateLocation(const GameCore::Unit::Instance& unit, PlotCoord center,
                                                        Id range, bool skip_center, LocationFilter filter) const {
    if (unit.roster == this && !filter && placementMap(*this)) {
        const auto* best = Placement::FindAlternateLocation(&unit, center, range, skip_center, {});
        return best ? &best->plot : nullptr;
    }
    return search(*this, unit, center, range, skip_center, [&](PlotCoord at) {
        return IsValidLocation(unit, at, 0x40, nullptr, INT32_MAX, filter);
    });
}

Id StartingGrants::IsValidLocation(const GameCore::Unit::Instance& unit, PlotCoord location, Hash flags,
                                    PlotCoord* result, Id range, LocationFilter filter) const {
    if (unit.roster == this && !filter) return Placement::IsValidLocation(&unit, location, flags, result, range, {});
    const auto check = rosterCheck(*this, unit);
    return check.validate(*game.map, location, flags, result, range,
        [&](const Geometry& target, auto*, const UnitType* type, auto*) { return filter && filter(&target, &unit, type); },
        [&](Id radius) { return FindAlternateLocation(unit, location, radius, true, filter); });
}

} // namespace Simulation::Initialization

namespace GameCore::Rules::Players::Shared {

// Linux XP2 RVA 0x28c9e70
const Simulation::Movement::Unit* Instance::GetBestDefender(Simulation::PlotCoord dest, int32_t defender_owner,
        int32_t attacker_owner, const Simulation::Movement::Unit* attacker, uint32_t flags) const {
    auto layer = attacker ? attacker->layer : 0;
    if (attacker && unit_layer && attacker->combat_unit_id != UINT32_MAX)
        layer = unit_layer(attacker->owner, attacker->combat_unit_id, location(*attacker));
    const auto list = occupants(dest, layer);
    const bool check = attacker_owner != -1 && players.at(attacker_owner).visibility;
    return Simulation::Initialization::selectDefender(list, defender_owner, attacker_owner, attacker, flags,
        [](const auto* other) { return other; },
        [&](const auto& other) { return delayed_death(other); },
        [&](int other, int subject) { return IsAtWarWith(other, subject); },
        [&](const auto& other) { return !check || IsUnitVisible(attacker_owner, &other, flags); });
}

int32_t Instance::IsValidLocation(const Simulation::Movement::Unit& unit, Simulation::PlotCoord dest, uint32_t options,
        Simulation::PlotCoord* result, int32_t range, Simulation::Movement::PlacementFilter filter) const {
    const auto* roster = unit.movement_owner;
    const auto* grants = roster ? roster->grants : nullptr;
    const auto id = unit.combat_unit_id;
    const auto* live = grants && id != UINT32_MAX && roster->units.contains(id) &&
        &roster->movement.units.at(id) == &unit ? &roster->units.at(id) : nullptr;
    Simulation::Initialization::LocationCheck check{unit, grants, live, this, Definition(unit.type)};
    return check.validate(map(), dest, options, result, range,
        [&](const auto&, auto* p, auto*, auto*) { return filter && filter(p, &unit, check.definition); },
        [&](int radius) -> const GameCore::Map::IInstance::Plot* {
            if (live && grants->game.map == &map() && (grants->plot || Simulation::Initialization::placementMap(*grants))) {
                return Simulation::Initialization::search(*grants, *live, dest, radius, true, [&](PlotCoord at) {
                    return IsValidLocation(unit, at, 0x40, nullptr, INT32_MAX, filter);
                });
            }
            const auto* other = find_alternate(unit, dest, radius, true, filter);
            return other ? map().GetPlot(other->location) : nullptr;
        });
}

} // namespace GameCore::Rules::Players::Shared

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c424c0
Placement::PLACEMENT_RESULT Placement::IsValidLocation(const Instance* unit, const PlotCoord& location, unsigned flags,
                                                       PlotCoord* result, int range, TerritoryCheckFunc filter) {
    if (!unit->roster) throw std::invalid_argument("unit placement requires a roster");
    const auto& grants = *unit->roster;
    const auto* world = Simulation::Initialization::placementMap(grants);
    if (filter && !world) throw std::logic_error("territory check requires live map plots");
    const auto check = Simulation::Initialization::rosterCheck(grants, *unit);
    return check.validate(*grants.game.map, location, flags, result, range,
        [&](const auto& target, auto*, auto*, const Definition::Unit* type) {
            return filter && filter(world->BorrowPlot(target.index), unit, type);
        },
        [&](int radius) -> const Map::IInstance::Plot* {
            if (!world) return grants.FindAlternateLocation(*unit, location, radius, true);
            const auto* best = FindAlternateLocation(unit, location, radius, true, filter);
            return best ? &best->plot : nullptr;
        });
}

// Linux XP2 RVA 0x2c42d70
const Map::Plot::Instance* Placement::FindAlternateLocation(const Instance* unit, const PlotCoord& center,
                                                          int range, bool skip_center, TerritoryCheckFunc filter) {
    if (!unit->roster) throw std::invalid_argument("unit placement requires a roster");
    const auto* world = Simulation::Initialization::placementMap(*unit->roster);
    if (!world) throw std::logic_error("alternate placement requires live map plots");
    const auto* best = Simulation::Initialization::search(*unit->roster, *unit, center, range, skip_center,
        [&](PlotCoord at) { return IsValidLocation(unit, at, 0x40, nullptr, INT32_MAX, filter); });
    return best ? world->BorrowPlot(best->index) : nullptr;
}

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
        result = IsValidLocation(unit, destination, validation, &alternate, INT32_MAX, {});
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
    if (destination.IsValid() && (!dest || (!actor && !grants->plot && !placementMap(*grants))))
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
    } else if (grants && (grants->plot || placementMap(*grants))) {
        const auto tile = placementTile(*grants, *unit, *dest);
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

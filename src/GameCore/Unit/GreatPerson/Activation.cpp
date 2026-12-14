#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/GreatPerson/Activation.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::GreatPeople {
namespace {

bool valid(const auto& entries, Int index) { return Hash(index) < entries.size(); }

Q8 price(Int gold) { return Q8(Hash(gold) << 8); }

const ActivationSite& site(const GreatActivation& state, Int index) {
    static const ActivationSite empty;
    const auto it = state.sites.find(index);
    return it == state.sites.end() ? empty : it->second;
}

GameCore::City::Instance* owning_city(GameCore::City::Placement& world, const GameCore::Map::IInstance::Plot* plot) {
    if (!plot) return nullptr;
    const auto key = world.plots.at(plot->index).purchased;
    if (!key) return nullptr;
    const auto player = world.players.find(key->owner);
    if (player == world.players.end()) return nullptr;
    auto it = player->second.cities.find(key->id);
    return it == player->second.cities.end() ? nullptr : &it->second;
}

Relics::Buildings& work_slots(const GreatActivation& state, const GameCore::City::Instance& city) {
    for (auto& slots : state.relic_players.at(city.key.owner)->cities)
        if (&slots.buildings == &city.buildings) return slots;
    throw std::logic_error("missing Great Work city binding");
}

Int build_district(const GreatActivation& state, Int player, Int type) {
    const auto it = state.districts.find(player);
    return it == state.districts.end() ? type : it->second->GetBuildDistrict(type);
}

template<class Predicate>
bool has_unit(const GameCore::City::Placement& world, PlotCoord location, Predicate matches) {
    const auto& roster = world.grants;
    for (const auto key : roster.occupants.GetUnits(location, 0)) {
        auto it = roster.players.find(key.owner);
        if (it == roster.players.end()) continue;
        const auto& owner = it->second;
        auto unit = owner.units.find(key.id);
        if (unit != owner.units.end() && matches(unit->second, owner.movement.units.at(key.id))) return true;
    }
    return false;
}

bool tagged(const GreatActivation& state, const GameCore::Map::IInstance::Plot& plot, Int player, Hash tag) {
    return has_unit(state.world, plot.location, [&](const Unit& unit, const Simulation::Movement::Unit&) {
        return unit.owner == player && valid(state.world.grants.types, unit.type)
            && state.types.at(unit.type).tags.contains(tag);
    });
}

} // namespace

// Linux XP2 RVA 0x242a2f0
Int GreatActivation::GetIndividual(const Unit& unit) { return unit.GetGreatPerson().individual; }

// Linux XP2 RVA 0x2429d50
Int GreatActivation::GetClass(const Unit& unit) { return unit.GetGreatPerson().person_class; }

// Linux XP2 RVA 0x2c19650
const Individual* GreatActivation::GetIndividualDefinition(const Unit& unit) const {
    const Int index = GetIndividual(unit);
    return valid(people.individuals, index) ? &people.individuals[index] : nullptr;
}

// Linux XP2 RVA 0x2c19680
const PersonClass* GreatActivation::GetClassDefinition(const Unit& unit) const {
    const Int index = GetClass(unit);
    return valid(people.classes, index) ? &people.classes[index] : nullptr;
}

// Linux XP2 RVA 0x2883150
Int ActivationCity::GetExpendedGreatPersonTiles() const {
    return city.GetCulture().expended_person_tiles;
}

// Linux XP2 RVA 0x241f8c0
void ActivationCity::ChangeExpendedGreatPersonTiles(Int delta) {
    auto& tiles = city.EditCulture().expended_person_tiles;
    tiles = Int(Hash(tiles) + Hash(delta));
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343d90
bool AddExpendedGreatPersonTiles::Initialize(std::optional<Simulation::GreatPeople::Q8> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2343e10
bool AddExpendedGreatPersonTiles::Apply(Simulation::GreatPeople::ActivationCity& target) const {
    target.ChangeExpendedGreatPersonTiles(amount);
    return true;
}

// Linux XP2 RVA 0x2343e30
bool AddExpendedGreatPersonTiles::Remove(Simulation::GreatPeople::ActivationCity& target) const {
    target.ChangeExpendedGreatPersonTiles(Simulation::GreatPeople::Int(0u - Simulation::GreatPeople::Hash(amount)));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::GreatPeople {

// Linux XP2 RVA 0x28823a0
void ActivationCity::OnGreatPersonExpended(GameCore::City::Placement& world, const Unit& unit, Int) {
    const auto index = world.religions.map.GetPlotIndex(unit.operations.location);
    const auto key = world.plots.at(index).purchased;
    if (key && key->id == city.key.id && key->owner == unit.owner && GetExpendedGreatPersonTiles() > 0)
        world.AcquirePlots(city, GetExpendedGreatPersonTiles(), false);
}

// Linux XP2 RVA 0x2899800
void ActivationCity::OnActivation(GameCore::City::Placement& world, const Unit* unit, Int person) {
    if (unit && unit->owner == city.key.owner) OnGreatPersonExpended(world, *unit, person);
}

// Linux XP2 RVA 0x29785d0
bool GreatActivation::CanAddGreatWork(Int person) const {
    if (!valid(people.individuals, person)) return false;
    for (const auto type : actions.at(person).works)
        if (type != none && !culture.HasGreatWorkBeenCreated(type)) return true;
    return false;
}

// The final object argument is unused. Lookup follows global definition order.
// Linux XP2 RVA 0x29793c0
Int GreatActivation::GetFreeGreatWorkForSlot(Int person, Int slot, Int) const {
    const auto& definitions = culture.rules.definitions;
    for (Int i = 0; valid(definitions, i); ++i) {
        if (culture.HasGreatWorkBeenCreated(i)) continue;
        const auto& def = definitions[i];
        if (def.person && GameCore::Utilities::MakeHash(def.person->c_str()) == actions.at(person).type
            && culture.IsValidObjectForSlot(slot, def.object)) return i;
    }
    return none;
}

// Linux XP2 RVA 0x28683a0
bool GreatActivation::HasGreatWorkInTile(const Relics::Buildings& city, Int person, PlotCoord location) const {
    const auto index = world.religions.map.GetPlotIndex(location);
    const auto& definitions = culture.rules.definitions;
    for (const auto& row : city.works) {
        if (city.buildings.GetBuildingLocation(row.building) != index) continue;
        for (const auto& slot : row.slots) {
            if (slot.work == none) continue;
            const auto type = culture.works.at(slot.work).type;
            if (!valid(definitions, type) || !definitions[type].person) continue;
            const auto hash = GameCore::Utilities::MakeHash(definitions[type].person->c_str());
            const auto author = std::ranges::find(actions, hash, &Action::type);
            if (author != actions.end() && author - actions.begin() == person) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2865fe0
bool GreatActivation::CanAddGreatWorkToBuilding(const Relics::Buildings& city, Int person,
                                                PlotCoord location) const {
    const auto index = world.religions.map.GetPlotIndex(location);
    for (const auto& row : city.works) {
        if (city.buildings.GetBuildingLocation(row.building) != index) continue;
        for (const auto& slot : row.slots)
            if (slot.work == none && GetFreeGreatWorkForSlot(person, slot.type) != none) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28660c0
Int GreatActivation::AddGreatWorkToBuilding(Relics::Buildings& city, Int person, PlotCoord location,
                                            Int& building) {
    const auto index = world.religions.map.GetPlotIndex(location);
    for (auto& row : city.works) {
        if (city.buildings.GetBuildingLocation(row.building) != index) continue;
        for (auto& slot : row.slots) {
            if (slot.work != none) continue;
            const Int type = GetFreeGreatWorkForSlot(person, slot.type);
            if (type == none) continue;
            slot.work = Int(culture.works.size());
            building = row.building;
            city.city.great_works = city.GetNumGreatWorks(culture);
            return type;
        }
    }
    return none;
}

// Linux XP2 RVA 0x29786b0
bool GreatActivation::CanAddGreatWorkToTile(Int player, Int person, PlotCoord location) const {
    if (!CanAddGreatWork(person)) return false;
    auto* city = owning_city(world, world.religions.map.GetPlot(location));
    if (!city || city->key.owner != player) return true;
    return CanAddGreatWorkToBuilding(work_slots(*this, *city), person, location);
}

// Linux XP2 RVA 0x2978860
void GreatActivation::AddGreatWorkToTile(const Unit& unit, Int person, PlotCoord location) {
    if (!CanAddGreatWorkToTile(unit.owner, person, location)) return;
    auto* city = owning_city(world, world.religions.map.GetPlot(location));
    if (!city || city->key.owner != unit.owner) return;
    auto& slots = work_slots(*this, *city);
    Int building = none;
    const Int type = AddGreatWorkToBuilding(slots, person, location, building);
    culture.works.emplace_back(type, unit.owner, unit_name ? unit_name(unit) : std::string{}, culture.current_turn);
    slots.CheckForThemedBuilding(building, culture);
    if (culture.report)
        culture.report({unit.owner, unit.id, city->identity.location, building, Int(culture.works.size() - 1)});
}

// Linux XP2 RVA 0x2c1b3a0
void GreatActivation::InspectOwner(const GameCore::Map::IInstance::Plot* plot, Int player, bool& found) const {
    if (plot && world.plots.at(plot->index).owner == player) found = true;
}

// Linux XP2 RVA 0x2c1b490
void GreatActivation::InspectTagA(const GameCore::Map::IInstance::Plot& plot, Int player, Hash tag, bool& found) const {
    if (tagged(*this, plot, player, tag)) found = true;
}

// Linux XP2 RVA 0x2c1b670
void GreatActivation::InspectTagB(const GameCore::Map::IInstance::Plot& plot, Int player, Hash tag, bool& found) const {
    if (tagged(*this, plot, player, tag)) found = true;
}

// Linux XP2 RVA 0x2c1b850
void GreatActivation::InspectLandUnit(const GameCore::Map::IInstance::Plot& plot, Int player, bool& found) const {
    if (has_unit(world, plot.location, [&](const Unit& unit, const Simulation::Movement::Unit& move) {
        return move.domain == 2 && Fortify::IsCombat(move) && unit.owner == player;
    })) found = true;
}

// Despite the requirement name, this visitor tests diplomacy without an IsCombat gate.
// Linux XP2 RVA 0x2c1ba00
void GreatActivation::InspectEnemy(const GameCore::Map::IInstance::Plot& plot, Int player, bool& found) const {
    if (has_unit(world, plot.location, [&](const Unit& unit, const Simulation::Movement::Unit&) {
        return unit.owner != player && at_war(player, unit.owner);
    })) found = true;
}

// Linux XP2 RVA 0x2c19aa0
bool GreatActivation::CanActivate(Int person, Int player, bool founder, PlotCoord location,
                                  ActivationResults& result) const {
    if (!location.IsValid()) return true;
    const auto& map = world.religions.map;
    const auto* plot = map.GetPlot(location);
    if (!plot || world.plots.at(plot->index).impassable) {
        result.hidden = true;
        return false;
    }
    const auto& units = world.grants;
    bool allowed = true;
    const auto fail = [&](bool& field) {
        field = true;
        allowed = false;
    };
    if (founder) {
        if (!units.faith.players.at(player).HasCreatedPantheon()) fail(result.no_pantheon);
        if (units.players.at(player).religion.HasCreatedReligion(world.religions)) allowed = false;
        if (!founding) throw std::logic_error("missing holy city rules");
        if (!founding->GetEligibleHolyCity(player, plot)) {
            result.district = build_district(*this, player, holy_site);
            allowed = false;
        }
        return result.allowed = allowed;
    }
    if (!valid(people.individuals, person)) return false;

    const auto& rule = actions.at(person);
    const auto& tile = world.plots.at(plot->index);
    const Int owner = tile.owner;
    if (rule.owned && owner != player) fail(result.owned);
    if (rule.unowned && owner != none) fail(result.unowned);
    if (rule.enemy && (owner == none || !at_war(player, owner))) fail(result.enemy);
    if (rule.non_hostile && (owner == none || owner == player || at_war(player, owner)))
        fail(result.non_hostile);
    if (rule.city_state && (owner == none || !units.game.IsMinor(owner))) fail(result.city_state);
    if (rule.suzerain && (owner == none || !units.game.IsMinor(owner) || suzerain(owner) != player))
        fail(result.suzerain);
    if (rule.adjacent_owned) {
        bool found = false;
        map.IterateRing(location.x, location.y, 1, [&](const GameCore::Map::IInstance::Plot* p) { InspectOwner(p, player, found); });
        if (!found) fail(result.adjacent_owned);
    }

    const auto& details = site(*this, plot->index);
    const auto* district = details.district;
    const Int type = district ? district->GetType() : tile.district;
    auto* city = owning_city(world, plot);
    if (rule.incomplete_wonder && wonder_district != none) {
        result.incomplete_wonder = type != build_district(*this, player, wonder_district)
            || details.wonder_complete || !city || city->queue.GetCurrentProductionBuilding() != details.wonder;
        if (result.incomplete_wonder) allowed = false;
    }
    if (rule.space_project && city) {
        const Int project = city->queue.GetCurrentProduction(ProductionKind::project);
        if (project == none || !space_projects.contains(project)) fail(result.space_project);
    }
    const auto domain = [&] {
        const auto& def = people.classes.at(people.individuals[person].person_class);
        return units.types.at(def.unit).domain;
    };
    if (rule.visible_luxury) {
        result.visible_luxury = (type != none && owner != player) || !visible_luxury(player, plot->index)
            || (domain() == 0 && !tile.water);
        if (result.visible_luxury) allowed = false;
    }
    if (rule.district != none) {
        const auto replacement = build_district(*this, player, rule.district);
        if ((type != replacement && type != rule.district) || !district || !district->state.complete
            || district->IsPillaged()) {
            result.district = replacement;
            allowed = false;
        }
    }
    if (rule.gold) {
        const auto balance = units.players.at(player).treasury.GetGoldBalance();
        const auto cost = price(*rule.gold);
        if (balance < cost) {
            result.gold_shortfall = Q8(Hash(cost) - Hash(balance));
            allowed = false;
        }
    }
    if (rule.military_domain) {
        bool matched = false;
        const bool eligible = has_unit(world, location, [&](const Unit& unit, const Simulation::Movement::Unit& move) {
            if (move.domain != *rule.military_domain || !Fortify::IsCombat(move) || unit.owner != player)
                return false;
            matched = true;
            return !rule.gain_experience || can_earn_experience(unit);
        });
        if (!matched) {
            fail(result.military);
            result.domain = *rule.military_domain;
        }
        if (!eligible && rule.gain_experience) fail(result.experience);
    }
    if (rule.no_military && has_unit(world, location, [&](const Unit&, const Simulation::Movement::Unit& move) {
        return Fortify::IsCombat(move) && move.domain == domain();
    })) fail(result.no_military);
    const auto adjacent = [&](auto match) {
        for (Int i = 0; i < 6; ++i) {
            const auto* p = map.GetAdjacentPlot(location, i);
            if (p && match(*p)) return true;
        }
        return false;
    };
    if (rule.adjacent_barbarian) {
        bool found = false;
        for (Int i = 0; i < 6; ++i) {
            const auto* p = map.GetAdjacentPlot(location, i);
            if (!p) continue;
            for (const auto key : units.occupants.GetUnits(p->location, 0)) {
                if (units.game.IsBarbarian(key.owner)) {
                    found = true;
                    break;
                }
            }
        }
        if (!found) fail(result.adjacent_barbarian);
    }
    if (rule.military_formation && !has_unit(world, location, [&](const Unit& unit, const Simulation::Movement::Unit& move) {
        if (unit.military_formation != *rule.military_formation || !Fortify::IsCombat(move)
            || unit.owner != player) return false;
        if (!valid(units.types, unit.type)) return true;
        const auto& def = types.at(unit.type);
        return def.can_form && !def.max_melee_trained;
    })) {
        fail(result.military);
        result.formation = *rule.military_formation;
    }

    bool a = false, b = false;
    if (rule.tag_a) map.IterateNeighbors(location.x, location.y, 2, [&](const GameCore::Map::IInstance::Plot* p) {
        InspectTagA(*p, player, *rule.tag_a, a);
    });
    if (rule.tag_b) map.IterateNeighbors(location.x, location.y, 2, [&](const GameCore::Map::IInstance::Plot* p) {
        InspectTagB(*p, player, *rule.tag_b, b);
    });
    if ((rule.tag_a || rule.tag_b) && !(a || b)) fail(result.nearby);
    const auto in_range = [&](std::optional<Int> distance, auto inspect) {
        if (!distance || *distance < 0) return;
        bool found = false;
        map.IterateNeighbors(location.x, location.y, std::min(*distance, 8), [&](const GameCore::Map::IInstance::Plot* p) {
            (this->*inspect)(*p, player, found);
        });
        if (!found) fail(result.nearby);
    };
    in_range(rule.land_range, &GreatActivation::InspectLandUnit);
    in_range(rule.enemy_range, &GreatActivation::InspectEnemy);
    if (rule.adjacent_mountain && !adjacent([&](const auto& p) { return site(*this, p.index).mountain; }))
        fail(result.mountain);
    if (rule.natural_wonder && !adjacent([&](const auto& p) { return site(*this, p.index).natural_wonder; })
        && !details.natural_wonder) fail(result.natural_wonder);
    if (rule.feature && (*rule.feature == none || (tile.feature != *rule.feature &&
        !adjacent([&](const auto& p) { return world.plots.at(p.index).feature == *rule.feature; })))) {
        result.feature = *rule.feature;
        allowed = false;
    }
    if (rule.work_object && (*rule.work_object == none ||
        (city && work_slots(*this, *city).GetNumGreatWorks(culture, *rule.work_object) <= 0))) {
        result.work_object = *rule.work_object;
        allowed = false;
    }
    if (rule.relic_slot) {
        Int building = none, slot = none;
        if (!relic_players.at(player)->GetNearestRelicSlot(Initialization::invalid, building, slot))
            fail(result.relic_slot);
    }
    if (rule.missing_building != none && city && city->buildings.HasBuilding(rule.missing_building)) {
        result.building = rule.missing_building;
        allowed = false;
    }
    if (!rule.works.empty() && !CanAddGreatWorkToTile(player, person, location)) fail(result.work_slot);
    return result.allowed = allowed;
}

// Linux XP2 RVA 0x2c19960
bool GreatActivation::CanActivate(const Unit& unit, PlotCoord location, ActivationResults& result) const {
    if (!unit.operations.IsDelayedDeath() && unit.IsGreatPerson() && valid(world.grants.types, unit.type)) {
        const bool founder = types.at(unit.type).found_religion;
        if (unit.GetGreatPersonActionCharges() > 0 || CanAddGreatWork(GetIndividual(unit)) || founder)
            return CanActivate(GetIndividualDefinition(unit) ? GetIndividual(unit) : none,
                               unit.owner, founder, location, result);
    }
    result.hidden = true;
    return false;
}

// Linux XP2 RVA 0x2c1afb0
void GreatActivation::InspectActivationPlot(const GameCore::Map::IInstance::Plot* plot, Int person, Int player, bool founder,
                                            ActivationResults& results, std::vector<Hash>& out) const {
    if (!plot) return;
    const auto* visibility = world.grants.game.visibility;
    if (!visibility) throw std::logic_error("missing player visibility");
    if (visibility->GetVisibility(player).IsRevealed(plot->location)
        && CanActivate(person, player, founder, plot->location, results)) out.push_back(plot->index);
}

// Linux XP2 RVA 0x2c1ae90
void GreatActivation::GetActivationPlots(Int person, Int player, std::vector<Hash>& out) const {
    const auto& map = world.religions.map;
    out.clear();
    out.reserve(map.GetPlotCount());
    const auto& type = people.classes.at(people.individuals.at(person).person_class);
    const bool founder = type.max_player_instances.value_or(0) > 0;
    ActivationResults results;
    for (Hash i = 0; i < map.GetPlotCount(); ++i)
        InspectActivationPlot(map.GetPlot(i), person, player, founder, results, out);
}

}

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7c220
ActivateGreatPerson::ActivateGreatPerson(Simulation::GreatPeople::GreatActivation& state) : BaseHandler(Simulation::GreatPeople::activate_great_person), game(state) {}

// Linux XP2 RVA 0x2d7c1e0
std::unique_ptr<ActivateGreatPerson> ActivateGreatPerson::Create(Simulation::GreatPeople::GreatActivation& state) {
    return std::make_unique<ActivateGreatPerson>(state);
}

// Linux XP2 RVA 0x2d7c160
void ActivateGreatPerson::Register(GameCore::XP2::Unit::Commands::Manager& manager, Simulation::GreatPeople::GreatActivation& state) {
    manager.Register(Create(state));
}

// Linux XP2 RVA 0x2d7c240
bool ActivateGreatPerson::CanStart(const Simulation::UnitCommands::Actor& actor, const Command&,
                                   bool preview, Simulation::UnitCommands::Values*) {
    const auto& manager = actor.operations;
    const auto& unit = actor.unit;
    const auto location = unit.operations.location;
    if (!manager.unit.formation || !manager.context.has_plot || !game.world.religions.map.GetPlot(location)
        || !unit.IsGreatPerson() || !manager.unit.CanMove() || !Simulation::GreatPeople::valid(game.world.grants.types, unit.type)
        || game.types.at(unit.type).found_religion
        || manager.FormationFriendlyCount() > manager.context.plot_unit_limit) return false;
    Simulation::GreatPeople::ActivationResults result;
    return game.CanActivate(unit, location, result) || (preview && !result.hidden);
}

// Linux XP2 RVA 0x2d7cce0
void ActivateGreatPerson::Start(Simulation::UnitCommands::Actor& actor, const Command& command) {
    using Event = Simulation::SkipTurn::EventType;
    auto& unit = actor.unit;
    auto& manager = actor.operations;
    auto& units = game.world.grants;
    auto& player = units.players.at(unit.owner);
    if (!game.people.grants || &game.people.grants->units != &units)
        throw std::logic_error("Great Person activation requires the granting roster");
    manager.Send({Event(0x0379681d), 0, game.GetClass(unit), game.GetIndividual(unit)});
    bool expend;
    if (unit.GetGreatPersonActionCharges() > 0) {
        if (game.GetIndividualDefinition(unit)) {
            const auto cost = game.actions.at(game.GetIndividual(unit)).gold;
            if (cost) player.treasury.ChangeGoldBalance(Simulation::GreatPeople::Q8(0u - Simulation::GreatPeople::Hash(Simulation::GreatPeople::price(*cost))));
        }
        game.people.grants->ChangeActionCharges(unit, -1);
        expend = unit.GetGreatPersonActionCharges() <= 0;
    } else {
        game.AddGreatWorkToTile(unit, game.GetIndividual(unit), unit.operations.location);
        expend = !game.CanAddGreatWork(game.GetIndividual(unit));
    }
    if (game.people.has_game) {
        const auto person = game.GetIndividual(unit);
        units.game.GetSignals().great_person_activated.Emit(&unit, person);
        if (game.activated) game.activated(unit, person);
    }
    const auto location = unit.operations.location;
    if (game.observer_can_see && game.observer_can_see(unit.owner))
        manager.Send({Event(0xb6b48d9c), 0, location.x, location.y});
    if (game.visible_to_local && game.visible_to_local(unit.operations.location))
        manager.Send({Event(0x981a9186), 0x124a351f});
    if (expend) {
        manager.Send({Event(0xc1300ee7), 0, 0});
        game.world.DelayedDestroy(&unit);
    } else {
        player.movement.FinishUnitMoves(unit.id, units.reports);
    }
    BaseHandler::Start(actor, command);
}

// XP2 pending 0x2d7d070
GameCore::Unit::Commands::Request ActivateGreatPerson::MakeRequest() {
    /* XP2 assembly
    0x2d7d070: push   r14
    0x2d7d072: push   rbx
    0x2d7d073: push   rax
    0x2d7d074: mov    rbx,rdi
    0x2d7d077: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2d7d07c: call   1f0af00 <GameCore::Unit::Commands::Manager::Get()@plt>
    0x2d7d081: mov    rcx,QWORD PTR [rax]
    0x2d7d084: mov    esi,0x165502d8
    0x2d7d089: mov    rdi,rax
    0x2d7d08c: call   QWORD PTR [rcx+0x90]
    0x2d7d092: mov    DWORD PTR [rbx],eax
    0x2d7d094: mov    rax,rbx
    0x2d7d097: add    rsp,0x8
    0x2d7d09b: pop    rbx
    0x2d7d09c: pop    r14
    0x2d7d09e: ret
    0x2d7d09f: mov    r14,rax
    0x2d7d0a2: mov    rdi,rbx
    0x2d7d0a5: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2d7d0aa: mov    rdi,r14
    0x2d7d0ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2d7d070);
}

// Linux XP2 RVA 0x2d7d1d0
ActivateGreatPerson::~ActivateGreatPerson() = default;

} // namespace GameCore::Unit::Commands

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343d70
const char* AddExpendedGreatPersonTiles::GetTypeName() { return "EFFECT_ADD_EXPENDED_GREAT_PERSON_TILES"; }

// Linux XP2 RVA 0x2343d80
void AddExpendedGreatPersonTiles::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2469ab0
void AddExpendedGreatPersonTiles::Construct() {
    /* XP2 assembly
    0x2469ab0: push   rbx
    0x2469ab1: mov    rbx,rdi
    0x2469ab4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2469ab9: mov    rax,QWORD PTR [rip+0x16a5fd0]        # 3b0fa90 <vtable for GameEffects::Effects::AddExpendedGreatPersonTiles+0xd5fb8>
    0x2469ac0: add    rax,0x10
    0x2469ac4: mov    QWORD PTR [rbx],rax
    0x2469ac7: pop    rbx
    0x2469ac8: ret
    */
    ::xp2::unimplemented(0x2469ab0);
}

} // namespace GameEffects::Effects

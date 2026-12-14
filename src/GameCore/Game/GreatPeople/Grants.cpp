#include "GameCore/Game/GreatPeople/Grants.hpp"

#include "GameCore/Game/Eras.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c19570
void Instance::ResetGreatPerson() {
    great_person_individual = great_person_class = -1;
    great_person_charges = 0;
}

// The embedded fields and GetGreatPerson view bind the parent by construction.
// Linux XP2 RVA 0x2c19580
void Instance::InitializeGreatPerson() {
    ResetGreatPerson();
}

} // namespace GameCore::Unit

namespace Simulation::Initialization {

// Linux XP2 RVA 0x203b890
bool GreatPerson::IsGreatPerson() const {
    return individual != -1 && person_class != -1;
}

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x203b880
Simulation::Initialization::GreatPerson Instance::GetGreatPerson() const {
    return {great_person_individual, great_person_class, great_person_charges};
}

// Linux XP2 RVA 0x213ccb0
bool Instance::IsGreatPerson() const {
    return GetGreatPerson().IsGreatPerson();
}

// Linux XP2 RVA 0x213ccd0
Simulation::Initialization::Id Instance::GetActionCharges() const {
    return action_charges;
}

// Linux XP2 RVA 0x2803530
Simulation::Initialization::Id Instance::GetGreatPersonActionCharges() const {
    return GetGreatPerson().charges;
}

} // namespace GameCore::Unit

namespace Simulation::GreatPeople {
namespace {

bool valid(const auto& rows, Int id) {
    return id >= 0 && std::size_t(id) < rows.size();
}

Int player_era(const GreatGrants& grants, const GreatGrants::Unit& unit) {
    return grants.units.game.players.at(unit.owner).era;
}

void dispatch_created(GreatGrants& grants, GreatGrants::Unit& unit) {
    grants.units.game.GetSignals().unit_initialized.Emit(&unit, nullptr);
    if (grants.created) grants.created(unit);
}

void dispatch_person(GreatGrants& grants, GreatGrants::Unit& unit, Int player, Simulation::Movement::Id id,
                     Int person, Int type, Int yield, Int percent) {
    grants.units.game.GetSignals().great_person_created.Emit(&unit, person, yield, percent);
    if (grants.granted) grants.granted(unit, person, yield, percent);
    if (!grants.HasPassiveEffect(unit) || grants.GetGreatPersonEra(unit) == none ||
        Int(std::int64_t{grants.GetGreatPersonEraChronologyIndex(unit)} + 1) <
            grants.units.game.players.at(player).era) {
        if (grants.manage_person) grants.manage_person(player, id);
    }
    if (grants.report_grant) grants.report_grant(unit, type, person);
}

} // namespace

// Linux XP2 RVA 0x29d3b60
NewPersonInitializationParameters::NewPersonInitializationParameters()
    : finish_moves(false), outside_timeline(false), yield(none), percent(0) {}

// Linux XP2 RVA 0x29ce4b0
GuaranteeEntry::GuaranteeEntry() : person_class(none), player(none), era(none) {}

// Linux XP2 RVA 0x29ce4c0
GuaranteeEntry::GuaranteeEntry(Int type, Int recipient, Int required_era)
    : person_class(type), player(recipient), era(required_era) {}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x29d0a00
Simulation::PlotCoord GreatPeople::GetBestSpawnLocation(Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int player) const {
    using Simulation::Initialization::invalid;
    if (!grants || !Simulation::GreatPeople::valid(classes, type)) return Simulation::Initialization::invalid;
    const auto& rule = classes[type];
    const auto& units = grants->units;
    if (!rule.has_unit || !Simulation::GreatPeople::valid(units.types, rule.unit) ||
        !Simulation::GreatPeople::valid(grants->defs.districts, rule.district)) return Simulation::Initialization::invalid;
    const auto domain = units.types[rule.unit].domain;
    const auto& locations = grants->locations.at(player);
    Simulation::GreatPeople::Int population = std::numeric_limits<Simulation::GreatPeople::Int>::min();
    Simulation::PlotCoord best = Simulation::Initialization::invalid;
    if (domain == 2) {
        for (const auto& row : locations.cities) {
            if (!row.plots.HasDistrict(grants->defs, rule.district, true, false) ||
                row.city.GetPopulation() <= population) continue;
            population = row.city.GetPopulation();
            if (!units.game.map) throw std::logic_error("missing Great Person spawn map");
            const auto* center = units.game.map->GetPlot(row.plots.center);
            best = center ? center->location : Simulation::Initialization::invalid;
        }
        if (best.IsValid()) return best;
        const auto& owner = units.game.players.at(player);
        return owner.capital.value_or(owner.location);
    }
    if (domain != 0) return Simulation::Initialization::invalid;
    Simulation::PlotCoord fallback = Simulation::Initialization::invalid;
    const auto* roster = units.game.players.at(player).GetDistricts();
    if (!roster || !units.game.map) return Simulation::Initialization::invalid;
    for (const auto& [id, district] : *roster) {
        if (!district) continue;
        const auto* plot = district->GetPlot(*units.game.map);
        const auto* definition = district->GetDefinition(grants->zoning);
        if (!plot || !definition || definition->internal || !Simulation::GreatPeople::valid(locations.plots, plot->index)) continue;
        const auto* attributes = locations.plots[plot->index];
        if (!attributes || !attributes->IsDomainMaskValid(1)) continue;
        const Simulation::City* city = nullptr;
        if (roster->sites) {
            if (const auto* record = district->GetCity(*roster->sites)) city = &record->city;
        } else {
            const Simulation::WorkerCityID key{player, district->GetCityID()};
            const auto row = std::ranges::find_if(locations.cities,
                [&](const Simulation::GreatPeople::SpawnCity& entry) { return entry.plots.key == key; });
            if (row != locations.cities.end()) city = &row->city;
        }
        if (!city) continue;
        if (district->GetMilitaryDomain(definition) != 0) {
            fallback = plot->location;
        } else if (city->GetPopulation() > population) {
            population = city->GetPopulation();
            best = plot->location;
        }
    }
    if (best.IsValid()) return best;
    return fallback.IsValid() ? fallback : Simulation::Initialization::invalid;
}

} // namespace GameCore::Game

namespace Simulation::GreatPeople {

// Linux XP2 RVA 0x2c19790
void GreatGrants::Set(Unit& unit, Int person, Int type, Int charges) const {
    unit.great_person_individual = person;
    unit.great_person_class = type;
    unit.great_person_charges = charges;
    if (report_unit) report_unit(unit);
}

// Linux XP2 RVA 0x2c195c0
void GreatGrants::ChangeActionCharges(Unit& unit, Int delta) const {
    const auto charges = Int(std::int64_t{unit.great_person_charges} + delta);
    if (charges < 0) return;
    unit.great_person_charges = charges;
    if (report_unit) report_unit(unit);
}

// Linux XP2 RVA 0x2c19610
bool GreatGrants::HasUsedActionCharges(const Unit& unit) const {
    const auto& people = eras.people.individuals;
    const auto person = unit.great_person_individual;
    return valid(people, person) && unit.GetGreatPersonActionCharges() < people[person].action_charges;
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x29d2040
bool GreatPeople::HasPassiveEffect(Simulation::GreatPeople::Int person) const {
    return has_game && Simulation::GreatPeople::valid(individuals, person) && has_game_effects && individuals[person].birth_modifiers;
}

} // namespace GameCore::Game

namespace Simulation::GreatPeople {

// Linux XP2 RVA 0x2c196b0
bool GreatGrants::HasPassiveEffect(const Unit& unit) const {
    return eras.people.has_game && eras.people.HasPassiveEffect(unit.great_person_individual);
}

// Linux XP2 RVA 0x2c197e0
Int GreatGrants::GetGreatPersonEra(const Unit& unit) const {
    const auto& people = eras.people;
    const auto person = unit.great_person_individual;
    if (!valid(people.individuals, person)) return none;
    if (units.types.at(unit.type).class_all_eras && player_era(*this, unit) != none)
        return player_era(*this, unit);
    const auto era = people.individuals[person].era;
    return valid(people.eras, era) ? era : none;
}

// Linux XP2 RVA 0x2c198a0
Int GreatGrants::GetGreatPersonEraChronologyIndex(const Unit& unit) const {
    const auto& people = eras.people;
    const auto person = unit.great_person_individual;
    if (!valid(people.individuals, person)) return none;
    auto era = people.individuals[person].era;
    if (!valid(people.eras, era)) return none;
    if (units.types.at(unit.type).class_all_eras && player_era(*this, unit) != none)
        era = player_era(*this, unit);
    return people.eras.at(era).chronology;
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x29cfb30
bool GreatPeople::GrantPerson(Simulation::GreatPeople::Entry& entry, Simulation::GreatPeople::Int player, Simulation::GreatPeople::NewPersonInitializationParameters parameters) {
    if (!entry.IsValid() || !has_game) return false;
    if (!grants) throw std::logic_error("missing Great Person roster");
    entry.player = player;
    entry.turn = turn;
    if (!Simulation::GreatPeople::valid(individuals, entry.individual)) return false;
    const auto& definition = individuals[entry.individual];
    if (!Simulation::GreatPeople::valid(classes, definition.person_class)) return false;
    const auto& rule = classes[definition.person_class];
    auto& units = grants->units;
    if (!rule.has_unit || !Simulation::GreatPeople::valid(units.types, rule.unit)) return false;
    const auto location = GetBestSpawnLocation(entry.person_class, player);
    if (!location.IsValid()) return false;
    auto* unit = units.InitUnit(player, rule.unit, Simulation::Initialization::invalid);
    if (!unit) return false;
    const auto person = entry.individual, type = entry.person_class;
    grants->Set(*unit, person, type, definition.action_charges);
    // Placement's return code is ignored. Even a blocked unit gets the signals.
    units.Set(*unit, location, true);
    if (parameters.finish_moves) units.State(player).movement.FinishUnitMoves(unit->id, units.reports);
    Simulation::GreatPeople::dispatch_created(*grants, *unit);
    const auto id = unit->GetID();
    if (parameters.outside_timeline) past.timeline.push_back(entry);
    else RemoveAndReplacePerson(entry);
    Simulation::GreatPeople::dispatch_person(*grants, *unit, player, id, person, type, parameters.yield, parameters.percent);
    if (report_timeline) report_timeline();
    CheckGuarantees(Simulation::GreatPeople::none, Simulation::GreatPeople::none);
    return true;
}

// Linux XP2 RVA 0x29d3060
bool GreatPeople::CreatePerson(Simulation::GreatPeople::Int player, std::uint32_t key, const Simulation::PlotCoord& location) {
    const auto person = GetIndividualIndex(key);
    if (person == Simulation::GreatPeople::none) return false;
    const auto* definition = IndividualAt(person);
    if (!definition || !Simulation::GreatPeople::valid(classes, definition->person_class)) return false;
    const auto type = definition->person_class;
    const auto& rule = classes[type];
    if (!rule.has_unit || rule.unit == Simulation::GreatPeople::none) return false;
    if (!grants) throw std::logic_error("missing Great Person roster");
    auto& units = grants->units;
    if (!Simulation::GreatPeople::valid(units.types, rule.unit)) return false;
    auto* unit = units.InitUnit(player, rule.unit, Simulation::Initialization::invalid);
    if (!unit) return false;
    grants->Set(*unit, person, type, definition->action_charges);
    if (!units.Set(*unit, location, 1, 0)) {
        auto* manager = grants->lifetime;
        if (!manager && units.game.components)
            manager = GameCore::Unit::Manager::Edit(*units.game.components);
        if (!manager || &manager->world.grants != &units)
            throw std::logic_error("failed Great Person placement requires the roster's unit manager");
        manager->DestroyUnit(unit, false);
        return false;
    }
    const auto id = unit->GetID();
    Simulation::GreatPeople::dispatch_created(*grants, *unit);
    Simulation::GreatPeople::dispatch_person(*grants, *unit, player, id, person, type, Simulation::GreatPeople::none, 0);
    return true;
}

// Linux XP2 RVA 0x29d04c0
bool GreatPeople::AwardFreePersonByClass(Simulation::GreatPeople::Int player, Simulation::GreatPeople::Int type) {
    auto* entry = EditAvailablePersonForClass(type);
    return entry && entry->IsValid() && GrantPerson(*entry, player);
}

// Linux XP2 RVA 0x29d0570
void GreatPeople::AddGuarantee(Simulation::GreatPeople::Int player, Simulation::GreatPeople::Int type, Simulation::GreatPeople::Int era) {
    if (player != Simulation::GreatPeople::none && type != Simulation::GreatPeople::none) guarantees.emplace_back(type, player, era);
}

// Linux XP2 RVA 0x29cf630
void GreatPeople::CheckGuarantees(Simulation::GreatPeople::Int era, Simulation::GreatPeople::Int player) {
    // A successful grant checks guarantees recursively. It can see only the
    // records already restored to the live list during this pass.
    const auto pending = guarantees;
    guarantees.clear();
    for (const auto& row : pending) {
        const auto type = row.person_class;
        if (row.era == era && (player == Simulation::GreatPeople::none || row.player == player)) {
            if (era == Simulation::GreatPeople::none && past.CountPeopleReceivedByPlayer(type, row.player) > 0) continue;
            if (IsClassAvailable(type)) {
                if (GetMaximumPeopleAllowedInTimeline(type, false) == CountPeopleAnywhereInTimeline(type)
                    && AwardFreePersonByClass(row.player, type)) continue;
            } else {
                if (!grants) throw std::logic_error("missing Great Person guarantee rules");
                if (grants->obsolete_religion && Simulation::GreatPeople::valid(classes, type) && classes[type].found_religion)
                    continue;
                auto entry = RollNewPerson(type, grants->eras.GetFirstEra(), true, row.player);
                if (entry.IsValid()) {
                    Simulation::GreatPeople::NewPersonInitializationParameters parameters;
                    parameters.outside_timeline = true;
                    if (GrantPerson(entry, row.player, parameters)) continue;
                }
            }
        }
        guarantees.push_back(row);
    }
}

} // namespace GameCore::Game

namespace Simulation::History {

// Linux XP2 RVA 0x29e1950
GameCore::Message::Handle OnGreatPersonCreated::SubscribeToSignal() const {
    auto& events = grants.units.game.GetSignals();
    return events.great_person_created.SubscribeHandle(
        [listener = *this](const GameCore::Unit::Instance* unit, Id person, Id yield, Id percent) {
            listener.HandleSignal(unit, person, yield, percent);
        });
}

// Linux XP2 RVA 0x29e19c0
void OnGreatPersonCreated::HandleSignal(const GameCore::Unit::Instance* unit, Id, Id yield, Id percent) const {
    if (!grants.units.game.game_attached || !unit) return;
    const auto& people = grants.eras.people;
    const auto person = unit->GetGreatPerson().individual;
    const auto* row = people.IndividualAt(person);
    if (!row || Hash(row->era) >= people.eras.size() || Hash(row->person_class) >= people.classes.size()
        || !people.classes[row->person_class].available_in_timeline) return;
    Hash type;
    if (percent >= 50 && yield == grants.defs.types.faith) type = 0x3434e197;
    else if (percent >= 50 && yield == grants.defs.types.gold) type = 0x26d374e9;
    else if (GreatPeople::GetMaxEra(people.eras, grants.eras.GetCurrentEra(), row->era) == row->era)
        type = 0xa5b11314;
    else type = 0xb793f6ff;
    handle_moment(type, unit->GetOwner(), unit->GetLocation(), 0xe6d72764, person);
}

// Linux XP2 RVA 0x29e1b50
void OnGreatPersonCreated::UnsubscribeFromSignal(GameCore::Message::Handle handle) const {
    if (grants.units.game.IsInstanced()) handle.Unsubscribe();
    handle.clear();
}

} // namespace Simulation::History

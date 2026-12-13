#include "c6/great_grants.hpp"

#include "c6/eras.hpp"
#include "c6/player_events.hpp"
#include "c6/training.hpp"

#include <limits>
#include <stdexcept>

namespace c6::initialization {

// Linux XP2 RVA 0x2c19570
void StartingUnit::ResetGreatPerson() {
    great_person_individual = great_person_class = -1;
    great_person_charges = 0;
}

// The embedded fields and GetGreatPerson view bind the parent by construction.
// Linux XP2 RVA 0x2c19580
void StartingUnit::InitializeGreatPerson() {
    ResetGreatPerson();
}

// Linux XP2 RVA 0x203b890
bool GreatPerson::IsGreatPerson() const {
    return individual != -1 && person_class != -1;
}

// Linux XP2 RVA 0x203b880
GreatPerson StartingUnit::GetGreatPerson() const {
    return {great_person_individual, great_person_class, great_person_charges};
}

// Linux XP2 RVA 0x213ccb0
bool StartingUnit::IsGreatPerson() const {
    return GetGreatPerson().IsGreatPerson();
}

// Linux XP2 RVA 0x213ccd0
Id StartingUnit::GetActionCharges() const {
    return action_charges;
}

// Linux XP2 RVA 0x2803530
Id StartingUnit::GetGreatPersonActionCharges() const {
    return GetGreatPerson().charges;
}

} // namespace c6::initialization

namespace c6::great_people {
namespace {

bool valid(const auto& rows, Int id) {
    return id >= 0 && std::size_t(id) < rows.size();
}

Int player_era(const GreatGrants& grants, const GreatGrants::Unit& unit) {
    return grants.units.game.players.at(unit.owner).era;
}

} // namespace

// Linux XP2 RVA 0x29d3b60
NewPersonInitializationParameters::NewPersonInitializationParameters()
    : finish_moves(false), outside_timeline(false), yield(none), percent(0) {}

// Linux XP2 RVA 0x29ce4c0
GuaranteeEntry::GuaranteeEntry(Int type, Int recipient, Int required_era)
    : person_class(type), player(recipient), era(required_era) {}

// Linux XP2 RVA 0x29d0a00
PlotCoord GreatPeople::GetBestSpawnLocation(Int type, Int player) const {
    using initialization::invalid;
    if (!grants || !valid(classes, type)) return invalid;
    const auto& rule = classes[type];
    const auto& units = grants->units;
    if (!rule.has_unit || !valid(units.types, rule.unit) ||
        !valid(grants->defs.districts, rule.district)) return invalid;
    const auto domain = units.types[rule.unit].domain;
    const auto& locations = grants->locations.at(player);
    Int population = std::numeric_limits<Int>::min();
    PlotCoord best = invalid;
    if (domain == 2) {
        for (const auto& row : locations.cities) {
            if (!row.plots.HasDistrict(grants->defs, rule.district, true, false) ||
                row.city.GetPopulation() <= population) continue;
            population = row.city.GetPopulation();
            if (!units.game.map) throw std::logic_error("missing Great Person spawn map");
            const auto* center = units.game.map->GetPlot(row.plots.center);
            best = center ? center->location : invalid;
        }
        if (best.IsValid()) return best;
        const auto& owner = units.game.players.at(player);
        return owner.capital.value_or(owner.location);
    }
    if (domain != 0) return invalid;
    PlotCoord fallback = invalid;
    for (const auto& row : locations.districts) {
        const auto district = row.district.state.type;
        if (!row.plot || !valid(grants->zoning, district)) continue;
        const auto& definition = grants->zoning[district];
        if (definition.internal || !row.plot->IsDomainMaskValid(1) || !row.city) continue;
        if (row.district.GetMilitaryDomain(&definition) != 0) {
            fallback = row.plot->location;
        } else if (row.city->GetPopulation() > population) {
            population = row.city->GetPopulation();
            best = row.plot->location;
        }
    }
    if (best.IsValid()) return best;
    return fallback.IsValid() ? fallback : invalid;
}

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

// Linux XP2 RVA 0x29d2040
bool GreatPeople::HasPassiveEffect(Int person) const {
    return has_game && valid(individuals, person) && has_game_effects && individuals[person].birth_modifiers;
}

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

// Linux XP2 RVA 0x29cfb30
bool GreatPeople::GrantPerson(Entry& entry, Int player, NewPersonInitializationParameters parameters) {
    if (!entry.IsValid() || !has_game) return false;
    if (!grants) throw std::logic_error("missing Great Person roster");
    entry.player = player;
    entry.turn = turn;
    if (!valid(individuals, entry.individual)) return false;
    const auto& definition = individuals[entry.individual];
    if (!valid(classes, definition.person_class)) return false;
    const auto& rule = classes[definition.person_class];
    auto& units = grants->units;
    if (!rule.has_unit || !valid(units.types, rule.unit)) return false;
    const auto location = GetBestSpawnLocation(entry.person_class, player);
    if (!location.IsValid()) return false;
    auto* unit = units.InitUnit(player, rule.unit, initialization::invalid);
    if (!unit) return false;
    const auto person = entry.individual, type = entry.person_class;
    grants->Set(*unit, person, type, definition.action_charges);
    // Placement's return code is ignored. Even a blocked unit gets the signals.
    units.Set(*unit, location, true);
    if (parameters.finish_moves) units.State(player).movement.FinishUnitMoves(unit->id, units.reports);
    if (grants->created) grants->created(*unit);
    if (parameters.outside_timeline) past.timeline.push_back(entry);
    else RemoveAndReplacePerson(entry);
    units.game.GetSignals().great_person_created.Emit(unit, person, parameters.yield, parameters.percent);
    if (grants->granted) grants->granted(*unit, person, parameters.yield, parameters.percent);
    if (!grants->HasPassiveEffect(*unit) || grants->GetGreatPersonEra(*unit) == none ||
        Int(std::int64_t{grants->GetGreatPersonEraChronologyIndex(*unit)} + 1) <
            units.game.players.at(player).era) {
        if (grants->manage_person) grants->manage_person(player, unit->id);
    }
    if (grants->report_grant) grants->report_grant(*unit, type, person);
    if (report_timeline) report_timeline();
    CheckGuarantees(none, none);
    return true;
}

// Linux XP2 RVA 0x29d04c0
bool GreatPeople::AwardFreePersonByClass(Int player, Int type) {
    auto* entry = EditAvailablePersonForClass(type);
    return entry && entry->IsValid() && GrantPerson(*entry, player);
}

// Linux XP2 RVA 0x29d0570
void GreatPeople::AddGuarantee(Int player, Int type, Int era) {
    if (player != none && type != none) guarantees.emplace_back(type, player, era);
}

// Linux XP2 RVA 0x29cf630
void GreatPeople::CheckGuarantees(Int era, Int player) {
    // A successful grant checks guarantees recursively. It can see only the
    // records already restored to the live list during this pass.
    const auto pending = guarantees;
    guarantees.clear();
    for (const auto& row : pending) {
        const auto type = row.person_class;
        if (row.era == era && (player == none || row.player == player)) {
            if (era == none && past.CountPeopleReceivedByPlayer(type, row.player) > 0) continue;
            if (IsClassAvailable(type)) {
                if (GetMaximumPeopleAllowedInTimeline(type, false) == CountPeopleAnywhereInTimeline(type)
                    && AwardFreePersonByClass(row.player, type)) continue;
            } else {
                if (!grants) throw std::logic_error("missing Great Person guarantee rules");
                if (grants->obsolete_religion && valid(classes, type) && classes[type].found_religion)
                    continue;
                auto entry = RollNewPerson(type, grants->eras.GetFirstEra(), true, row.player);
                if (entry.IsValid()) {
                    NewPersonInitializationParameters parameters;
                    parameters.outside_timeline = true;
                    if (GrantPerson(entry, row.player, parameters)) continue;
                }
            }
        }
        guarantees.push_back(row);
    }
}

} // namespace c6::great_people

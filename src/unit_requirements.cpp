#include "c6/unit_requirements.hpp"

#include "c6/congress.hpp"
#include "c6/dismissal_commands.hpp"
#include "c6/fortify.hpp"
#include "c6/healing.hpp"
#include "c6/great_people.hpp"
#include "c6/player_events.hpp"
#include "c6/plot_views.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/requirement_system.hpp"
#include "c6/teleport_operations.hpp"

namespace c6::requirements {

initialization::StartingGrants& UnitConditions::Grants() const { return plots.terrain.world.build.game.grants; }

const PlotUnit* UnitConditions::Unit(const Object& object) const {
    return plots.unit ? plots.unit(object) : nullptr;
}

bool UnitConditions::HasUnit(const Object& object) const {
    return has_unit ? has_unit(object) : Unit(object) != nullptr;
}

const PlotUnit* UnitConditions::Participant(const Object& context, const Object& subject) const {
    if (HasUnit(subject)) return Unit(subject);
    const auto owner = plots.player ? plots.player(context) : -1;
    const auto* combat = proposal ? proposal(subject) : nullptr;
    if (owner == -1 || !combat) return nullptr;
    const auto* member = combat->PlayerIsAttacking(owner) ? combat->attacker : combat->defender;
    if (!member) return nullptr;
    auto& players = Grants().players;
    auto it = players.find(member->owner);
    return it == players.end() ? nullptr : it->second.FindByID(member->id);
}

UnitArguments UnitConditions::Arguments(const Parameters& p) const {
    return arguments ? arguments(p) : UnitArguments{};
}

// Linux XP2 RVA 0x23b5790
std::string_view GreatPersonTypeMatches::GetTypeName() { return "REQUIREMENT_GREAT_PERSON_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23b57b0
bool GreatPersonTypeMatches::OnInitialize(const Parameters& parameters) {
    events_.Clear();
    type_ = units_.Arguments(parameters).type;
    if (units_.HasUnit(GetSubject())) {
        auto& signals = units_.Grants().game.GetSignals();
        events_.handles.push_back(signals.great_person_created.Subscribe(
            // Linux XP2 RVA 0x24114c0
            [this](const PlotUnit* unit, std::int32_t person, std::int32_t, std::int32_t) {
                OnGreatPersonCreated(unit, person);
            }));
    }
    return type_ != -1;
}

// Linux XP2 RVA 0x23b5960
State GreatPersonTypeMatches::Test() {
    if (!units_.HasUnit(GetSubject())) return NeverMet;
    const auto* unit = units_.Unit(GetSubject());
    if (!unit) return NeverMet;
    if (unit->IsGreatPerson()) return type_ == unit->GetGreatPerson().person_class ? AlwaysMet : NeverMet;
    const auto* people = units_.people;
    if (!people || std::size_t(type_) >= people->classes.size()) return NeverMet;
    const auto& row = people->classes[type_];
    if (!row.has_unit || std::size_t(row.unit) >= units_.Grants().types.size()) return NeverMet;
    return unit->GetType() == row.unit ? NotMet : NeverMet;
}

// Linux XP2 RVA 0x23b5a40
void GreatPersonTypeMatches::OnGreatPersonCreated(const PlotUnit* unit, std::int32_t) {
    if (unit && units_.HasUnit(GetSubject()) && data_.SameUnit(GetSubject(), *unit)) Invalidate();
}

// Linux XP2 RVA 0x2395ee0
std::string_view UnitAdjacentToOwnerTerritory::GetTypeName() { return "REQUIREMENT_UNIT_ADJACENT_TO_OWNER_TERRITORY"; }

// Linux XP2 RVA 0x2395f00
bool UnitAdjacentToOwnerTerritory::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2409750
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x2396100
void UnitAdjacentToOwnerTerritory::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23968c0
std::string_view UnitDomainMatches::GetTypeName() { return "REQUIREMENT_UNIT_DOMAIN_MATCHES"; }

// Linux XP2 RVA 0x2396a40
std::string_view UnitEraTypeMatches::GetTypeName() { return "REQUIREMENT_UNIT_ERA_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23970a0
std::string_view UnitInEnemyTerritory::GetTypeName() { return "REQUIREMENT_UNIT_IN_ENEMY_TERRITORY"; }

// Linux XP2 RVA 0x23970c0
bool UnitInEnemyTerritory::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x24099f0
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x23972d0
void UnitInEnemyTerritory::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2397380
std::string_view UnitInFormation::GetTypeName() { return "REQUIREMENT_UNIT_IN_FORMATION"; }

// Linux XP2 RVA 0x23973a0
bool UnitInFormation::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(units_.formation_changed.Subscribe(
        // Linux XP2 RVA 0x2409ad0
        [this](const PlotUnit& u) { OnUnitFormationChanged(u); }));
    return true;
}

// Linux XP2 RVA 0x2397530
void UnitInFormation::OnUnitFormationChanged(const PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23975a0
std::string_view UnitInOwnerTerritory::GetTypeName() { return "REQUIREMENT_UNIT_IN_OWNER_TERRITORY"; }

// Linux XP2 RVA 0x23975c0
bool UnitInOwnerTerritory::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2409bb0
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    events_.handles.push_back(data_.annexed.Subscribe(
        // Linux XP2 RVA 0x2409cb0
        [this](const Map::Plot* plot) { OnPlotAnnexed(plot); }));
    return true;
}

// Linux XP2 RVA 0x2397840
void UnitInOwnerTerritory::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2397900
std::string_view UnitIsBarbarian::GetTypeName() { return "REQUIREMENT_UNIT_IS_BARBARIAN"; }

// Linux XP2 RVA 0x2397a20
std::string_view UnitNearReligiousCity::GetTypeName() { return "REQUIREMENT_NEAR_RELIGIOUS_CITY"; }

// Linux XP2 RVA 0x2397a40
bool UnitNearReligiousCity::OnInitialize(const Parameters& p) {
    events_.Clear();
    friendly_city_ = units_.Arguments(p).friendly_city;
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x2409d90
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    events_.handles.push_back(units_.city_religion.Subscribe(
        // Linux XP2 RVA 0x2409e70
        [this](const found_city::Record*, Int previous, Int next) { OnCityChangedReligion(previous, next); }));
    events_.handles.push_back(units_.conquered.Subscribe(
        // Linux XP2 RVA 0x2409f50
        [this](const found_city::Record* city) { OnCityChanged(city); }));
    return true;
}

// Linux XP2 RVA 0x2397ee0
void UnitNearReligiousCity::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetContext(), unit)) Invalidate();
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2397fb0
std::string_view UnitOnCoast::GetTypeName() { return "REQUIREMENT_UNIT_ON_COAST"; }

// Linux XP2 RVA 0x2397fd0
bool UnitOnCoast::OnInitialize(const Parameters& p) {
    events_.Clear();
    water_ = units_.Arguments(p).water;
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x240a030
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x23981f0
void UnitOnCoast::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x2398260
std::string_view UnitOnHomeContinent::GetTypeName() { return "REQUIREMENT_UNIT_ON_HOME_CONTINENT"; }

// Linux XP2 RVA 0x2398280
bool UnitOnHomeContinent::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x240a110
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x2398460
void UnitOnHomeContinent::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23984d0
std::string_view UnitPromotionClassMatches::GetTypeName() { return "REQUIREMENT_UNIT_PROMOTION_CLASS_MATCHES"; }

// Linux XP2 RVA 0x23986d0
std::string_view UnitTagMatches::GetTypeName() { return "REQUIREMENT_UNIT_TAG_MATCHES"; }

// Linux XP2 RVA 0x23988a0
std::string_view UnitTypeMatches::GetTypeName() { return "REQUIREMENT_UNIT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c9c80
std::string_view UnitEmbarked::GetTypeName() { return "REQUIREMENT_UNIT_EMBARKED"; }

// Linux XP2 RVA 0x23c9ca0
bool UnitEmbarked::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!units_.HasUnit(GetSubject())) return false;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x24194d0
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x23c9e20
void UnitEmbarked::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23c9e90
std::string_view UnitInEmergencyTargetTerritory::GetTypeName() { return "REQUIREMENT_UNIT_IN_EMERGENCY_TARGET_TERRITORY"; }

// Linux XP2 RVA 0x23c9eb0
bool UnitInEmergencyTargetTerritory::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!data_.HasPlot(GetSubject()) || !units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(data_.unit_moved.Subscribe(
        // Linux XP2 RVA 0x24195b0
        [this](const PlotUnit& u, PlotCoord, PlotCoord) { OnUnitMoved(u); }));
    return true;
}

// Linux XP2 RVA 0x23ca130
void UnitInEmergencyTargetTerritory::OnUnitMoved(const PlotUnit& unit) {
    if (data_.SameUnit(GetSubject(), unit)) Invalidate();
}

// Linux XP2 RVA 0x23f4370
std::string_view UnitIsLevied::GetTypeName() { return "REQUIREMENT_UNIT_IS_LEVIED"; }

// Linux XP2 RVA 0x23f4390
bool UnitIsLevied::OnInitialize(const Parameters&) {
    events_.Clear();
    if (!units_.HasUnit(GetSubject())) return true;
    events_.handles.push_back(units_.levied.Subscribe(
        // Linux XP2 RVA 0x241ab50
        [this](const PlotUnit& u) { OnUnitChanged(u); }));
    return true;
}

// Linux XP2 RVA 0x23f4510
void UnitIsLevied::OnUnitChanged(const PlotUnit&) {
    Invalidate();
}

// Linux XP2 RVA 0x23979b0
std::string_view UnitIsCombat::GetTypeName() { return "REQUIREMENT_UNIT_IS_COMBAT"; }

// Linux XP2 RVA 0x2396050
State UnitAdjacentToOwnerTerritory::Test() {
    if (!data_.HasPlot(GetContext())) return NeverMet;
    const auto* unit = units_.Unit(GetContext());
    if (!unit) return NotMet;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* plot = rules.map.GetPlot(unit->GetLocation());
    if (!plot || rules.plots.at(plot->index).GetOwner() == unit->GetOwner()) return NotMet;
    return plot_views::Instance{data_.terrain, *plot}.IsAdjacentPlayer(unit->GetOwner(), false) ? Met : NotMet;
}

// Linux XP2 RVA 0x2397210
State UnitInEnemyTerritory::Test() {
    if (!data_.HasPlot(GetContext())) return NeverMet;
    const auto* unit = units_.Unit(GetContext());
    if (!unit) return NotMet;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* plot = rules.map.GetPlot(unit->GetLocation());
    if (!plot) return NotMet;
    const auto owner = rules.plots.at(plot->index).GetOwner();
    return owner != -1 && data_.relations && data_.relations->IsAtWarWith(unit->GetOwner(), owner) ? Met : NotMet;
}

// Linux XP2 RVA 0x23974e0
State UnitInFormation::Test() {
    const auto* unit = units_.Unit(GetContext());
    if (!unit) return NotMet;
    const auto& player = units_.Grants().players.at(unit->GetOwner());
    const auto* formation = player.movement.GetFormation(unit->GetID());
    return formation && formation->members.size() > 1 ? Met : NotMet;
}

// Linux XP2 RVA 0x23977c0
State UnitInOwnerTerritory::Test() {
    if (!data_.HasPlot(GetSubject())) return NeverMet;
    const auto* unit = units_.Unit(GetContext());
    if (!unit) return NotMet;
    const auto* plot = data_.subject.plot(GetSubject());
    return plot && data_.terrain.world.build.yields.plots.at(plot->index).GetOwner() == unit->GetOwner() ? Met : NotMet;
}

// Linux XP2 RVA 0x23978f0
void UnitInOwnerTerritory::OnPlotAnnexed(const Map::Plot* plot) {
    if (plot) Invalidate();
}

// Linux XP2 RVA 0x2397d60
State UnitNearReligiousCity::Test() {
    if (!data_.HasPlot(GetSubject())) return NeverMet;
    const auto* unit = units_.Unit(GetSubject());
    if (!unit) return NotMet;
    auto& world = data_.terrain.world;
    const auto& rules = world.build.yields;
    const auto* plot = rules.map.GetPlot(unit->GetLocation());
    if (!plot) return NotMet;
    const auto& religion = units_.Grants().players.at(unit->GetOwner()).religion;
    const auto& game = world.build.game.religions;
    auto type = religion.GetReligionTypeCreated(game);
    if (type == -1 && religion.GainsFounderBeliefOfMajorityReligion())
        type = religion.GetReligionInMajorityOfCities(game);
    const auto key = teleport_operations::GetOwningCity(rules.plots.at(plot->index));
    const auto* city = world.Find(key.owner, key.id);
    if (type == -1 || !city || city->faith.GetMajorityReligion() != type) return NotMet;
    return (city->key.owner == unit->GetOwner()) == friendly_city_ ? Met : NotMet;
}

// Linux XP2 RVA 0x2397f90
void UnitNearReligiousCity::OnCityChangedReligion(Int previous, Int next) {
    if (previous != next) Invalidate();
}

// Linux XP2 RVA 0x2397fa0
void UnitNearReligiousCity::OnCityChanged(const found_city::Record* city) {
    if (city) Invalidate();
}

// Linux XP2 RVA 0x2398180
State UnitOnCoast::Test() {
    if (!data_.HasPlot(GetSubject())) return NeverMet;
    const auto* plot = data_.subject.plot(GetSubject());
    if (!plot || !water_) return NotMet;
    const auto& build = data_.terrain.world.build;
    const auto& tile = build.yields.plots.at(plot->index);
    if (tile.IsWater(build.yields.defs) && data_.terrain.land.shallow_terrains.contains(tile.GetTerrainType()))
        return Met;
    return build.game.IsCoastalLand(*plot, -1) ? Met : NotMet;
}

// Linux XP2 RVA 0x23983d0
State UnitOnHomeContinent::Test() {
    if (!data_.HasPlot(GetSubject())) return NeverMet;
    const auto* unit = units_.Unit(GetContext());
    if (!unit) return NotMet;
    const auto* plot = data_.subject.plot(GetSubject());
    if (!plot) return NotMet;
    const auto& build = data_.terrain.world.build;
    const auto home = build.game.players.at(unit->GetOwner()).home_continent;
    return build.yields.plots.at(plot->index).GetContinentType() == home ? Met : NotMet;
}

// Linux XP2 RVA 0x23c9de0
State UnitEmbarked::Test() {
    if (!units_.HasUnit(GetSubject())) return NeverMet;
    const auto* unit = units_.Unit(GetSubject());
    if (!unit) return NotMet;
    const auto& movement = units_.Grants().players.at(unit->GetOwner()).movement;
    return movement.units.at(unit->GetID()).IsEmbarked() ? Met : NotMet;
}

// Linux XP2 RVA 0x23ca000
State UnitInEmergencyTargetTerritory::Test() {
    const auto* emergency = data_.relations && data_.relations->emergency
        ? data_.relations->emergency(GetContext()) : nullptr;
    if (!emergency) return NeverMet;
    const auto* unit = units_.Unit(GetSubject());
    if (!unit) return NotMet;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* plot = rules.map.GetPlot(unit->GetLocation());
    if (!plot) return NotMet;
    const auto owner = rules.plots.at(plot->index).GetOwner();
    return owner != unit->GetOwner() && owner == emergency->target ? Met : NotMet;
}

// Linux XP2 RVA 0x23f44d0
State UnitIsLevied::Test() {
    const auto* unit = units_.Unit(GetSubject());
    return unit && dismissal_commands::IsLevied(*unit) ? Met : NotMet;
}

// Linux XP2 RVA 0x23968e0
bool UnitDomainMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.Arguments(p);
    const auto* unit = data_.Unit(GetSubject());
    const auto* def = unit ? unit->GetDefinition(data_.Grants()) : nullptr;
    const bool matches = def && std::uint32_t(def->domain) < data_.domain_names.size() &&
                         data_.domain_names[def->domain] == args.domain;
    SetState(matches ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x2396a60
bool UnitEraTypeMatches::OnInitialize(const Parameters& p) {
    const auto era = data_.Arguments(p).era;
    const auto* unit = data_.Unit(GetSubject());
    SetState(unit && ranged_operations::UnitEra(data_.Grants(), unit->GetType(), unit->GetOwner()) == era
        ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x2397920
bool UnitIsBarbarian::OnInitialize(const Parameters&) {
    const auto* unit = data_.Unit(GetSubject());
    SetState(unit && unit->IsBarbarian(data_.Grants().game) ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23979d0
bool UnitIsCombat::OnInitialize(const Parameters&) {
    const auto* unit = data_.Unit(GetSubject());
    SetState(unit && fortify::IsCombat(data_.Grants().players.at(unit->GetOwner()).movement.units.at(unit->GetID()))
        ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23984f0
bool UnitPromotionClassMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.Arguments(p);
    const auto* unit = data_.Participant(GetContext(), GetSubject());
    if (!unit) return false;
    const auto* def = unit->GetDefinition(data_.Grants());
    SetState(def && def->promotion_class == args.promotion_class ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23986f0
bool UnitTagMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.Arguments(p);
    if (args.tag.empty()) return false;
    const auto* unit = data_.Participant(GetContext(), GetSubject());
    if (!unit) return false;
    const auto* def = unit->GetDefinition(data_.Grants());
    const auto* tags = data_.plots.tags;
    SetState(def && tags && tags->HasTag(def->hash, args.tag) ? AlwaysMet : NeverMet);
    return true;
}

// Linux XP2 RVA 0x23988c0
bool UnitTypeMatches::OnInitialize(const Parameters& p) {
    const auto args = data_.Arguments(p);
    const auto* unit = data_.Participant(GetContext(), GetSubject());
    if (!unit) return false;
    const auto& player = data_.Grants().players.at(unit->GetOwner());
    const bool match = unit->GetType() == args.type || unit->GetType() == player.GetBuildUnit(args.type);
    SetState(match && !args.invert ? AlwaysMet : NeverMet);
    return true;
}

bool UnitConditions::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == GreatPersonTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<GreatPersonTypeMatches>(*this); };
    else if (name == UnitAdjacentToOwnerTerritory::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitAdjacentToOwnerTerritory>(*this); };
    else if (name == UnitDomainMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitDomainMatches>(*this); };
    else if (name == UnitEraTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitEraTypeMatches>(*this); };
    else if (name == UnitInEnemyTerritory::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitInEnemyTerritory>(*this); };
    else if (name == UnitInFormation::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitInFormation>(*this); };
    else if (name == UnitInOwnerTerritory::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitInOwnerTerritory>(*this); };
    else if (name == UnitIsBarbarian::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitIsBarbarian>(*this); };
    else if (name == UnitNearReligiousCity::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitNearReligiousCity>(*this); };
    else if (name == UnitOnCoast::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitOnCoast>(*this); };
    else if (name == UnitOnHomeContinent::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitOnHomeContinent>(*this); };
    else if (name == UnitPromotionClassMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitPromotionClassMatches>(*this); };
    else if (name == UnitTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitTagMatches>(*this); };
    else if (name == UnitTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitTypeMatches>(*this); };
    else if (name == UnitEmbarked::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitEmbarked>(*this); };
    else if (name == UnitInEmergencyTargetTerritory::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitInEmergencyTargetTerritory>(*this); };
    else if (name == UnitIsLevied::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitIsLevied>(*this); };
    else if (name == UnitIsCombat::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitIsCombat>(*this); };
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::GreatPersonTypeMatches
// XP2 pending 0x23b58e0
c6::requirements::GreatPersonTypeMatches::~GreatPersonTypeMatches() {
    /* XP2 assembly
    0x23b58e0: push   r15
    0x23b58e2: push   r14
    0x23b58e4: push   rbx
    0x23b58e5: mov    rbx,rdi
    0x23b58e8: mov    rax,QWORD PTR [rip+0x1753951]        # 3b09240 <vtable for GameEffects::Requirements::GreatPersonTypeMatches+0xd69f0>
    0x23b58ef: add    rax,0x10
    0x23b58f3: mov    QWORD PTR [rbx],rax
    0x23b58f6: lea    r14,[rbx+0x90]
    0x23b58fd: mov    rdi,r14
    0x23b5900: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23b5905: mov    rdi,r14
    0x23b5908: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b590d: mov    rdi,rbx
    0x23b5910: pop    rbx
    0x23b5911: pop    r14
    0x23b5913: pop    r15
    0x23b5915: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b591a: mov    r15,rax
    0x23b591d: mov    rdi,r14
    0x23b5920: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23b5925: mov    rdi,rbx
    0x23b5928: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23b592d: mov    rdi,r15
    0x23b5930: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23b58e0";
}
// XP2 pending 0x23b5940
c6::requirements::GreatPersonTypeMatches::~GreatPersonTypeMatches() {
    /* XP2 assembly
    0x23b5940: push   rbx
    0x23b5941: mov    rbx,rdi
    0x23b5944: call   1f2fbf0 <GameEffects::Requirements::GreatPersonTypeMatches::~GreatPersonTypeMatches()@plt>
    0x23b5949: mov    rdi,rbx
    0x23b594c: pop    rbx
    0x23b594d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23b5940";
}
// XP2 pending 0x23b57a0
void c6::requirements::GreatPersonTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23b57a0: ret
    */
    throw "TODO: reconstruct 0x23b57a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitAdjacentToOwnerTerritory
// XP2 pending 0x2395fd0
c6::requirements::UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory() {
    /* XP2 assembly
    0x2395fd0: push   r15
    0x2395fd2: push   r14
    0x2395fd4: push   rbx
    0x2395fd5: mov    rbx,rdi
    0x2395fd8: mov    rax,QWORD PTR [rip+0x17708d9]        # 3b068b8 <vtable for GameEffects::Requirements::UnitAdjacentToOwnerTerritory+0xd69a8>
    0x2395fdf: add    rax,0x10
    0x2395fe3: mov    QWORD PTR [rbx],rax
    0x2395fe6: lea    r14,[rbx+0x88]
    0x2395fed: mov    rdi,r14
    0x2395ff0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2395ff5: mov    rdi,r14
    0x2395ff8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2395ffd: mov    rdi,rbx
    0x2396000: pop    rbx
    0x2396001: pop    r14
    0x2396003: pop    r15
    0x2396005: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239600a: mov    r15,rax
    0x239600d: mov    rdi,r14
    0x2396010: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2396015: mov    rdi,rbx
    0x2396018: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239601d: mov    rdi,r15
    0x2396020: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2395fd0";
}
// XP2 pending 0x2396030
c6::requirements::UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory() {
    /* XP2 assembly
    0x2396030: push   rbx
    0x2396031: mov    rbx,rdi
    0x2396034: call   1fa70a0 <GameEffects::Requirements::UnitAdjacentToOwnerTerritory::~UnitAdjacentToOwnerTerritory()@plt>
    0x2396039: mov    rdi,rbx
    0x239603c: pop    rbx
    0x239603d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2396030";
}
// XP2 pending 0x2395ef0
void c6::requirements::UnitAdjacentToOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2395ef0: ret
    */
    throw "TODO: reconstruct 0x2395ef0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDomainMatches
// XP2 pending 0x2435630
c6::requirements::UnitDomainMatches::~UnitDomainMatches() {
    /* XP2 assembly
    0x2435630: push   rbx
    0x2435631: mov    rbx,rdi
    0x2435634: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435639: mov    rdi,rbx
    0x243563c: pop    rbx
    0x243563d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435630";
}
// XP2 pending 0x2558460
c6::requirements::UnitDomainMatches::UnitDomainMatches() {
    /* XP2 assembly
    0x2558460: push   rbx
    0x2558461: mov    rbx,rdi
    0x2558464: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2558469: mov    rax,QWORD PTR [rip+0x15b01a8]        # 3b08618 <vtable for GameEffects::Requirements::UnitDomainMatches+0xb97e0>
    0x2558470: add    rax,0x10
    0x2558474: mov    QWORD PTR [rbx],rax
    0x2558477: pop    rbx
    0x2558478: ret
    */
    throw "TODO: reconstruct 0x2558460";
}
// XP2 pending 0x23968d0
void c6::requirements::UnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23968d0: ret
    */
    throw "TODO: reconstruct 0x23968d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitEmbarked
// XP2 pending 0x23c9d60
c6::requirements::UnitEmbarked::~UnitEmbarked() {
    /* XP2 assembly
    0x23c9d60: push   r15
    0x23c9d62: push   r14
    0x23c9d64: push   rbx
    0x23c9d65: mov    rbx,rdi
    0x23c9d68: mov    rax,QWORD PTR [rip+0x17431f1]        # 3b0cf60 <vtable for GameEffects::Requirements::UnitEmbarked+0xd7070>
    0x23c9d6f: add    rax,0x10
    0x23c9d73: mov    QWORD PTR [rbx],rax
    0x23c9d76: lea    r14,[rbx+0x88]
    0x23c9d7d: mov    rdi,r14
    0x23c9d80: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c9d85: mov    rdi,r14
    0x23c9d88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9d8d: mov    rdi,rbx
    0x23c9d90: pop    rbx
    0x23c9d91: pop    r14
    0x23c9d93: pop    r15
    0x23c9d95: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9d9a: mov    r15,rax
    0x23c9d9d: mov    rdi,r14
    0x23c9da0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9da5: mov    rdi,rbx
    0x23c9da8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9dad: mov    rdi,r15
    0x23c9db0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c9d60";
}
// XP2 pending 0x23c9dc0
c6::requirements::UnitEmbarked::~UnitEmbarked() {
    /* XP2 assembly
    0x23c9dc0: push   rbx
    0x23c9dc1: mov    rbx,rdi
    0x23c9dc4: call   1e91d70 <GameEffects::Requirements::UnitEmbarked::~UnitEmbarked()@plt>
    0x23c9dc9: mov    rdi,rbx
    0x23c9dcc: pop    rbx
    0x23c9dcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c9dc0";
}
// XP2 pending 0x23c9c90
void c6::requirements::UnitEmbarked::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9c90: ret
    */
    throw "TODO: reconstruct 0x23c9c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitEraTypeMatches
// XP2 pending 0x2435650
c6::requirements::UnitEraTypeMatches::~UnitEraTypeMatches() {
    /* XP2 assembly
    0x2435650: push   rbx
    0x2435651: mov    rbx,rdi
    0x2435654: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435659: mov    rdi,rbx
    0x243565c: pop    rbx
    0x243565d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435650";
}
// XP2 pending 0x2558c40
c6::requirements::UnitEraTypeMatches::UnitEraTypeMatches() {
    /* XP2 assembly
    0x2558c40: push   rbx
    0x2558c41: mov    rbx,rdi
    0x2558c44: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2558c49: mov    rax,QWORD PTR [rip+0x15b9630]        # 3b12280 <vtable for GameEffects::Requirements::UnitEraTypeMatches+0xc3368>
    0x2558c50: add    rax,0x10
    0x2558c54: mov    QWORD PTR [rbx],rax
    0x2558c57: pop    rbx
    0x2558c58: ret
    */
    throw "TODO: reconstruct 0x2558c40";
}
// XP2 pending 0x2396a50
void c6::requirements::UnitEraTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2396a50: ret
    */
    throw "TODO: reconstruct 0x2396a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInEmergencyTargetTerritory
// XP2 pending 0x23c9f80
c6::requirements::UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory() {
    /* XP2 assembly
    0x23c9f80: push   r15
    0x23c9f82: push   r14
    0x23c9f84: push   rbx
    0x23c9f85: mov    rbx,rdi
    0x23c9f88: mov    rax,QWORD PTR [rip+0x1752691]        # 3b1c620 <vtable for GameEffects::Requirements::UnitInEmergencyTargetTerritory+0xe6660>
    0x23c9f8f: add    rax,0x10
    0x23c9f93: mov    QWORD PTR [rbx],rax
    0x23c9f96: lea    r14,[rbx+0x88]
    0x23c9f9d: mov    rdi,r14
    0x23c9fa0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c9fa5: mov    rdi,r14
    0x23c9fa8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9fad: mov    rdi,rbx
    0x23c9fb0: pop    rbx
    0x23c9fb1: pop    r14
    0x23c9fb3: pop    r15
    0x23c9fb5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9fba: mov    r15,rax
    0x23c9fbd: mov    rdi,r14
    0x23c9fc0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c9fc5: mov    rdi,rbx
    0x23c9fc8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23c9fcd: mov    rdi,r15
    0x23c9fd0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c9f80";
}
// XP2 pending 0x23c9fe0
c6::requirements::UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory() {
    /* XP2 assembly
    0x23c9fe0: push   rbx
    0x23c9fe1: mov    rbx,rdi
    0x23c9fe4: call   1e0f3b0 <GameEffects::Requirements::UnitInEmergencyTargetTerritory::~UnitInEmergencyTargetTerritory()@plt>
    0x23c9fe9: mov    rdi,rbx
    0x23c9fec: pop    rbx
    0x23c9fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c9fe0";
}
// XP2 pending 0x23c9ea0
void c6::requirements::UnitInEmergencyTargetTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c9ea0: ret
    */
    throw "TODO: reconstruct 0x23c9ea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInEnemyTerritory
// XP2 pending 0x2397190
c6::requirements::UnitInEnemyTerritory::~UnitInEnemyTerritory() {
    /* XP2 assembly
    0x2397190: push   r15
    0x2397192: push   r14
    0x2397194: push   rbx
    0x2397195: mov    rbx,rdi
    0x2397198: mov    rax,QWORD PTR [rip+0x17804b1]        # 3b17650 <vtable for GameEffects::Requirements::UnitInEnemyTerritory+0xe74d0>
    0x239719f: add    rax,0x10
    0x23971a3: mov    QWORD PTR [rbx],rax
    0x23971a6: lea    r14,[rbx+0x88]
    0x23971ad: mov    rdi,r14
    0x23971b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23971b5: mov    rdi,r14
    0x23971b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23971bd: mov    rdi,rbx
    0x23971c0: pop    rbx
    0x23971c1: pop    r14
    0x23971c3: pop    r15
    0x23971c5: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23971ca: mov    r15,rax
    0x23971cd: mov    rdi,r14
    0x23971d0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23971d5: mov    rdi,rbx
    0x23971d8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23971dd: mov    rdi,r15
    0x23971e0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2397190";
}
// XP2 pending 0x23971f0
c6::requirements::UnitInEnemyTerritory::~UnitInEnemyTerritory() {
    /* XP2 assembly
    0x23971f0: push   rbx
    0x23971f1: mov    rbx,rdi
    0x23971f4: call   1ec55d0 <GameEffects::Requirements::UnitInEnemyTerritory::~UnitInEnemyTerritory()@plt>
    0x23971f9: mov    rdi,rbx
    0x23971fc: pop    rbx
    0x23971fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23971f0";
}
// XP2 pending 0x23970b0
void c6::requirements::UnitInEnemyTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23970b0: ret
    */
    throw "TODO: reconstruct 0x23970b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInFormation
// XP2 pending 0x2397460
c6::requirements::UnitInFormation::~UnitInFormation() {
    /* XP2 assembly
    0x2397460: push   r15
    0x2397462: push   r14
    0x2397464: push   rbx
    0x2397465: mov    rbx,rdi
    0x2397468: mov    rax,QWORD PTR [rip+0x177b0f9]        # 3b12568 <vtable for GameEffects::Requirements::UnitInFormation+0xe2318>
    0x239746f: add    rax,0x10
    0x2397473: mov    QWORD PTR [rbx],rax
    0x2397476: lea    r14,[rbx+0x88]
    0x239747d: mov    rdi,r14
    0x2397480: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397485: mov    rdi,r14
    0x2397488: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239748d: mov    rdi,rbx
    0x2397490: pop    rbx
    0x2397491: pop    r14
    0x2397493: pop    r15
    0x2397495: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239749a: mov    r15,rax
    0x239749d: mov    rdi,r14
    0x23974a0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23974a5: mov    rdi,rbx
    0x23974a8: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23974ad: mov    rdi,r15
    0x23974b0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2397460";
}
// XP2 pending 0x23974c0
c6::requirements::UnitInFormation::~UnitInFormation() {
    /* XP2 assembly
    0x23974c0: push   rbx
    0x23974c1: mov    rbx,rdi
    0x23974c4: call   1f4d6d0 <GameEffects::Requirements::UnitInFormation::~UnitInFormation()@plt>
    0x23974c9: mov    rdi,rbx
    0x23974cc: pop    rbx
    0x23974cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23974c0";
}
// XP2 pending 0x2397390
void c6::requirements::UnitInFormation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397390: ret
    */
    throw "TODO: reconstruct 0x2397390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitInOwnerTerritory
// XP2 pending 0x2397720
c6::requirements::UnitInOwnerTerritory::~UnitInOwnerTerritory() {
    /* XP2 assembly
    0x2397720: push   r15
    0x2397722: push   r14
    0x2397724: push   rbx
    0x2397725: mov    r15,rdi
    0x2397728: mov    rax,QWORD PTR [rip+0x1783d19]        # 3b1b448 <vtable for GameEffects::Requirements::UnitInOwnerTerritory+0xeb128>
    0x239772f: add    rax,0x10
    0x2397733: mov    QWORD PTR [r15],rax
    0x2397736: lea    r14,[r15+0x88]
    0x239773d: mov    rdi,r14
    0x2397740: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397745: lea    rbx,[r15+0x98]
    0x239774c: mov    rdi,rbx
    0x239774f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397754: mov    rdi,rbx
    0x2397757: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239775c: mov    rdi,r14
    0x239775f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397764: mov    rdi,r15
    0x2397767: pop    rbx
    0x2397768: pop    r14
    0x239776a: pop    r15
    0x239776c: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397771: mov    rbx,rax
    0x2397774: lea    rdi,[r15+0x98]
    0x239777b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397780: mov    rdi,r14
    0x2397783: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397788: mov    rdi,r15
    0x239778b: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397790: mov    rdi,rbx
    0x2397793: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2397720";
}
// XP2 pending 0x23977a0
c6::requirements::UnitInOwnerTerritory::~UnitInOwnerTerritory() {
    /* XP2 assembly
    0x23977a0: push   rbx
    0x23977a1: mov    rbx,rdi
    0x23977a4: call   1f959d0 <GameEffects::Requirements::UnitInOwnerTerritory::~UnitInOwnerTerritory()@plt>
    0x23977a9: mov    rdi,rbx
    0x23977ac: pop    rbx
    0x23977ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23977a0";
}
// XP2 pending 0x23975b0
void c6::requirements::UnitInOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23975b0: ret
    */
    throw "TODO: reconstruct 0x23975b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitIsBarbarian
// XP2 pending 0x24356b0
c6::requirements::UnitIsBarbarian::~UnitIsBarbarian() {
    /* XP2 assembly
    0x24356b0: push   rbx
    0x24356b1: mov    rbx,rdi
    0x24356b4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24356b9: mov    rdi,rbx
    0x24356bc: pop    rbx
    0x24356bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24356b0";
}
// XP2 pending 0x255c670
c6::requirements::UnitIsBarbarian::UnitIsBarbarian() {
    /* XP2 assembly
    0x255c670: push   rbx
    0x255c671: mov    rbx,rdi
    0x255c674: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255c679: mov    rax,QWORD PTR [rip+0x15c33b0]        # 3b1fa30 <vtable for GameEffects::Requirements::UnitIsBarbarian+0xd07f8>
    0x255c680: add    rax,0x10
    0x255c684: mov    QWORD PTR [rbx],rax
    0x255c687: pop    rbx
    0x255c688: ret
    */
    throw "TODO: reconstruct 0x255c670";
}
// XP2 pending 0x2397910
void c6::requirements::UnitIsBarbarian::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397910: ret
    */
    throw "TODO: reconstruct 0x2397910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitIsCombat
// XP2 pending 0x24356d0
c6::requirements::UnitIsCombat::~UnitIsCombat() {
    /* XP2 assembly
    0x24356d0: push   rbx
    0x24356d1: mov    rbx,rdi
    0x24356d4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24356d9: mov    rdi,rbx
    0x24356dc: pop    rbx
    0x24356dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24356d0";
}
// XP2 pending 0x255ce50
c6::requirements::UnitIsCombat::UnitIsCombat() {
    /* XP2 assembly
    0x255ce50: push   rbx
    0x255ce51: mov    rbx,rdi
    0x255ce54: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255ce59: mov    rax,QWORD PTR [rip+0x15b4db0]        # 3b11c10 <vtable for GameEffects::Requirements::UnitIsCombat+0xc28f8>
    0x255ce60: add    rax,0x10
    0x255ce64: mov    QWORD PTR [rbx],rax
    0x255ce67: pop    rbx
    0x255ce68: ret
    */
    throw "TODO: reconstruct 0x255ce50";
}
// XP2 pending 0x23979c0
void c6::requirements::UnitIsCombat::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23979c0: ret
    */
    throw "TODO: reconstruct 0x23979c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitIsLevied
// XP2 pending 0x23f4450
c6::requirements::UnitIsLevied::~UnitIsLevied() {
    /* XP2 assembly
    0x23f4450: push   r15
    0x23f4452: push   r14
    0x23f4454: push   rbx
    0x23f4455: mov    rbx,rdi
    0x23f4458: mov    rax,QWORD PTR [rip+0x171f7d9]        # 3b13c38 <vtable for GameEffects::Requirements::UnitIsLevied+0xdb828>
    0x23f445f: add    rax,0x10
    0x23f4463: mov    QWORD PTR [rbx],rax
    0x23f4466: lea    r14,[rbx+0x88]
    0x23f446d: mov    rdi,r14
    0x23f4470: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23f4475: mov    rdi,r14
    0x23f4478: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f447d: mov    rdi,rbx
    0x23f4480: pop    rbx
    0x23f4481: pop    r14
    0x23f4483: pop    r15
    0x23f4485: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f448a: mov    r15,rax
    0x23f448d: mov    rdi,r14
    0x23f4490: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23f4495: mov    rdi,rbx
    0x23f4498: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x23f449d: mov    rdi,r15
    0x23f44a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23f4450";
}
// XP2 pending 0x23f44b0
c6::requirements::UnitIsLevied::~UnitIsLevied() {
    /* XP2 assembly
    0x23f44b0: push   rbx
    0x23f44b1: mov    rbx,rdi
    0x23f44b4: call   1e2db80 <GameEffects::Requirements::UnitIsLevied::~UnitIsLevied()@plt>
    0x23f44b9: mov    rdi,rbx
    0x23f44bc: pop    rbx
    0x23f44bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23f44b0";
}
// XP2 pending 0x23f4380
void c6::requirements::UnitIsLevied::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23f4380: ret
    */
    throw "TODO: reconstruct 0x23f4380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitNearReligiousCity
// XP2 pending 0x2397c90
c6::requirements::UnitNearReligiousCity::~UnitNearReligiousCity() {
    /* XP2 assembly
    0x2397c90: push   r15
    0x2397c92: push   r14
    0x2397c94: push   r12
    0x2397c96: push   rbx
    0x2397c97: push   rax
    0x2397c98: mov    r12,rdi
    0x2397c9b: mov    rax,QWORD PTR [rip+0x17747ee]        # 3b0c490 <vtable for GameEffects::Requirements::UnitNearReligiousCity+0xdc0a0>
    0x2397ca2: add    rax,0x10
    0x2397ca6: mov    QWORD PTR [r12],rax
    0x2397caa: lea    r14,[r12+0x90]
    0x2397cb2: mov    rdi,r14
    0x2397cb5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397cba: lea    r15,[r12+0xa0]
    0x2397cc2: mov    rdi,r15
    0x2397cc5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397cca: lea    rbx,[r12+0xb0]
    0x2397cd2: mov    rdi,rbx
    0x2397cd5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2397cda: mov    rdi,rbx
    0x2397cdd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397ce2: mov    rdi,r15
    0x2397ce5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397cea: mov    rdi,r14
    0x2397ced: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397cf2: mov    rdi,r12
    0x2397cf5: add    rsp,0x8
    0x2397cf9: pop    rbx
    0x2397cfa: pop    r12
    0x2397cfc: pop    r14
    0x2397cfe: pop    r15
    0x2397d00: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397d05: mov    rbx,rax
    0x2397d08: lea    rdi,[r12+0xb0]
    0x2397d10: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397d15: lea    rdi,[r12+0xa0]
    0x2397d1d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397d22: mov    rdi,r14
    0x2397d25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2397d2a: mov    rdi,r12
    0x2397d2d: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x2397d32: mov    rdi,rbx
    0x2397d35: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2397c90";
}
// XP2 pending 0x2397d40
c6::requirements::UnitNearReligiousCity::~UnitNearReligiousCity() {
    /* XP2 assembly
    0x2397d40: push   rbx
    0x2397d41: mov    rbx,rdi
    0x2397d44: call   1f2e390 <GameEffects::Requirements::UnitNearReligiousCity::~UnitNearReligiousCity()@plt>
    0x2397d49: mov    rdi,rbx
    0x2397d4c: pop    rbx
    0x2397d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2397d40";
}
// XP2 pending 0x2397a30
void c6::requirements::UnitNearReligiousCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397a30: ret
    */
    throw "TODO: reconstruct 0x2397a30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitOnCoast
// XP2 pending 0x2398100
c6::requirements::UnitOnCoast::~UnitOnCoast() {
    /* XP2 assembly
    0x2398100: push   r15
    0x2398102: push   r14
    0x2398104: push   rbx
    0x2398105: mov    rbx,rdi
    0x2398108: mov    rax,QWORD PTR [rip+0x1781eb9]        # 3b19fc8 <vtable for GameEffects::Requirements::UnitOnCoast+0xe9b08>
    0x239810f: add    rax,0x10
    0x2398113: mov    QWORD PTR [rbx],rax
    0x2398116: lea    r14,[rbx+0x90]
    0x239811d: mov    rdi,r14
    0x2398120: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398125: mov    rdi,r14
    0x2398128: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239812d: mov    rdi,rbx
    0x2398130: pop    rbx
    0x2398131: pop    r14
    0x2398133: pop    r15
    0x2398135: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239813a: mov    r15,rax
    0x239813d: mov    rdi,r14
    0x2398140: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398145: mov    rdi,rbx
    0x2398148: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239814d: mov    rdi,r15
    0x2398150: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2398100";
}
// XP2 pending 0x2398160
c6::requirements::UnitOnCoast::~UnitOnCoast() {
    /* XP2 assembly
    0x2398160: push   rbx
    0x2398161: mov    rbx,rdi
    0x2398164: call   1e86b80 <GameEffects::Requirements::UnitOnCoast::~UnitOnCoast()@plt>
    0x2398169: mov    rdi,rbx
    0x239816c: pop    rbx
    0x239816d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2398160";
}
// XP2 pending 0x2397fc0
void c6::requirements::UnitOnCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2397fc0: ret
    */
    throw "TODO: reconstruct 0x2397fc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitOnHomeContinent
// XP2 pending 0x2398350
c6::requirements::UnitOnHomeContinent::~UnitOnHomeContinent() {
    /* XP2 assembly
    0x2398350: push   r15
    0x2398352: push   r14
    0x2398354: push   rbx
    0x2398355: mov    rbx,rdi
    0x2398358: mov    rax,QWORD PTR [rip+0x1774421]        # 3b0c780 <vtable for GameEffects::Requirements::UnitOnHomeContinent+0xdc1f0>
    0x239835f: add    rax,0x10
    0x2398363: mov    QWORD PTR [rbx],rax
    0x2398366: lea    r14,[rbx+0x88]
    0x239836d: mov    rdi,r14
    0x2398370: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2398375: mov    rdi,r14
    0x2398378: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239837d: mov    rdi,rbx
    0x2398380: pop    rbx
    0x2398381: pop    r14
    0x2398383: pop    r15
    0x2398385: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239838a: mov    r15,rax
    0x239838d: mov    rdi,r14
    0x2398390: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2398395: mov    rdi,rbx
    0x2398398: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x239839d: mov    rdi,r15
    0x23983a0: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2398350";
}
// XP2 pending 0x23983b0
c6::requirements::UnitOnHomeContinent::~UnitOnHomeContinent() {
    /* XP2 assembly
    0x23983b0: push   rbx
    0x23983b1: mov    rbx,rdi
    0x23983b4: call   1fb38f0 <GameEffects::Requirements::UnitOnHomeContinent::~UnitOnHomeContinent()@plt>
    0x23983b9: mov    rdi,rbx
    0x23983bc: pop    rbx
    0x23983bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23983b0";
}
// XP2 pending 0x2398270
void c6::requirements::UnitOnHomeContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2398270: ret
    */
    throw "TODO: reconstruct 0x2398270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitPromotionClassMatches
// XP2 pending 0x24356f0
c6::requirements::UnitPromotionClassMatches::~UnitPromotionClassMatches() {
    /* XP2 assembly
    0x24356f0: push   rbx
    0x24356f1: mov    rbx,rdi
    0x24356f4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24356f9: mov    rdi,rbx
    0x24356fc: pop    rbx
    0x24356fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24356f0";
}
// XP2 pending 0x255eeb0
c6::requirements::UnitPromotionClassMatches::UnitPromotionClassMatches() {
    /* XP2 assembly
    0x255eeb0: push   rbx
    0x255eeb1: mov    rbx,rdi
    0x255eeb4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255eeb9: mov    rax,QWORD PTR [rip+0x15bec10]        # 3b1dad0 <vtable for GameEffects::Requirements::UnitPromotionClassMatches+0xce678>
    0x255eec0: add    rax,0x10
    0x255eec4: mov    QWORD PTR [rbx],rax
    0x255eec7: pop    rbx
    0x255eec8: ret
    */
    throw "TODO: reconstruct 0x255eeb0";
}
// XP2 pending 0x23984e0
void c6::requirements::UnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23984e0: ret
    */
    throw "TODO: reconstruct 0x23984e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitTagMatches
// XP2 pending 0x2435710
c6::requirements::UnitTagMatches::~UnitTagMatches() {
    /* XP2 assembly
    0x2435710: push   rbx
    0x2435711: mov    rbx,rdi
    0x2435714: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435719: mov    rdi,rbx
    0x243571c: pop    rbx
    0x243571d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435710";
}
// XP2 pending 0x255f690
c6::requirements::UnitTagMatches::UnitTagMatches() {
    /* XP2 assembly
    0x255f690: push   rbx
    0x255f691: mov    rbx,rdi
    0x255f694: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255f699: mov    rax,QWORD PTR [rip+0x15b21a0]        # 3b11840 <vtable for GameEffects::Requirements::UnitTagMatches+0xc2308>
    0x255f6a0: add    rax,0x10
    0x255f6a4: mov    QWORD PTR [rbx],rax
    0x255f6a7: pop    rbx
    0x255f6a8: ret
    */
    throw "TODO: reconstruct 0x255f690";
}
// XP2 pending 0x23986e0
void c6::requirements::UnitTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23986e0: ret
    */
    throw "TODO: reconstruct 0x23986e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitTypeMatches
// XP2 pending 0x2435730
c6::requirements::UnitTypeMatches::~UnitTypeMatches() {
    /* XP2 assembly
    0x2435730: push   rbx
    0x2435731: mov    rbx,rdi
    0x2435734: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435739: mov    rdi,rbx
    0x243573c: pop    rbx
    0x243573d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435730";
}
// XP2 pending 0x255fe70
c6::requirements::UnitTypeMatches::UnitTypeMatches() {
    /* XP2 assembly
    0x255fe70: push   rbx
    0x255fe71: mov    rbx,rdi
    0x255fe74: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x255fe79: mov    rax,QWORD PTR [rip+0x15b8138]        # 3b17fb8 <vtable for GameEffects::Requirements::UnitTypeMatches+0xc89a0>
    0x255fe80: add    rax,0x10
    0x255fe84: mov    QWORD PTR [rbx],rax
    0x255fe87: pop    rbx
    0x255fe88: ret
    */
    throw "TODO: reconstruct 0x255fe70";
}
// XP2 pending 0x23988b0
void c6::requirements::UnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23988b0: ret
    */
    throw "TODO: reconstruct 0x23988b0";
}
#endif // XP2 scaffold

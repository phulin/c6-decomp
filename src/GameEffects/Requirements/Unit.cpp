#include "GameEffects/Requirements/Unit.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"

#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/Requirements/Relation.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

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
    else if (name == GameEffects::Requirements::UnitHasPromotion::GetTypeName())
        factory.create = [this] { return std::make_shared<GameEffects::Requirements::UnitHasPromotion>(*this); };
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

namespace c6::requirements {

// Linux XP2 RVA 0x23b57a0
void GreatPersonTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2395ef0
void UnitAdjacentToOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23968d0
void UnitDomainMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2558460
void UnitDomainMatches::Construct() {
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
    ::xp2::unimplemented(0x2558460);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23c9c90
void UnitEmbarked::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2396a50
void UnitEraTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2558c40
void UnitEraTypeMatches::Construct() {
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
    ::xp2::unimplemented(0x2558c40);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23c9ea0
void UnitInEmergencyTargetTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23970b0
void UnitInEnemyTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2397390
void UnitInFormation::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23975b0
void UnitInOwnerTerritory::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2397910
void UnitIsBarbarian::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x255c670
void UnitIsBarbarian::Construct() {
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
    ::xp2::unimplemented(0x255c670);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23979c0
void UnitIsCombat::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x255ce50
void UnitIsCombat::Construct() {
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
    ::xp2::unimplemented(0x255ce50);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23f4380
void UnitIsLevied::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2397a30
void UnitNearReligiousCity::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2397fc0
void UnitOnCoast::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x2398270
void UnitOnHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23984e0
void UnitPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x255eeb0
void UnitPromotionClassMatches::Construct() {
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
    ::xp2::unimplemented(0x255eeb0);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23986e0
void UnitTagMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x255f690
void UnitTagMatches::Construct() {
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
    ::xp2::unimplemented(0x255f690);
}

} // namespace c6::requirements

namespace c6::requirements {

// Linux XP2 RVA 0x23988b0
void UnitTypeMatches::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x255fe70
void UnitTypeMatches::Construct() {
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
    ::xp2::unimplemented(0x255fe70);
}

} // namespace c6::requirements

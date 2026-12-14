#include "c6/modifiers/events/gameplay_events.hpp"

#include "c6/requirements/plot.hpp"
#include "c6/great_people/great_people.hpp"
#include "c6/initialization/player_events.hpp"

namespace c6::modifiers::events {
namespace {

const District* Location(const City& city, Id building) {
    const auto* districts = city.GetDistricts().production;
    const auto plot = city.buildings.GetBuildingLocation(building);
    return districts ? districts->GetDistrictAt(plot) : nullptr;
}

template<class Make>
void Attach(GameplayEvents& events, Source source, Id type, Make make, bool allow_once = true) {
    const auto it = events.objects.rules.find({source, type});
    if (it == events.objects.rules.end()) return;
    // Materialize the query result before activating the first modifier.
    auto names = it->second.modifiers;
    std::ranges::sort(names);
    std::vector<Definition> definitions;
    for (const auto& name : names) {
        if (auto d = events.system.GetModifierDefinition(name)) definitions.push_back(std::move(d));
    }
    if (definitions.empty()) return;
    const auto object = make();
    for (const auto& def : definitions) {
        if (allow_once || !def->IsRunOnce()) events.system.AttachModifier(object, def, true);
    }
}

template<class Match>
void DestroyMatching(GameplayEvents& events, Match match) {
    const auto snapshot = events.objects.pool.GetObjects();
    for (const auto& [_, weak] : snapshot) {
        if (const auto object = weak.lock(); object && match(object)) events.system.ObjectDestroyed(object);
    }
    events.objects.pool.Trim();
}

Object Improvement(Objects& objects, const ImprovementReference& ref) {
    return objects.pool.Share(std::make_shared<ImprovementObject>(objects, ref));
}

} // namespace

// Linux XP2 RVA 0x23de240
GreatPersonIndividualReference::GreatPersonIndividualReference() : unit(nullptr), person(-1) {}

// Linux XP2 RVA 0x23de250
GreatPersonIndividualReference::GreatPersonIndividualReference(Unit* subject, Id type)
    : unit(subject), person(type) {}

// Linux XP2 RVA 0x242f9b0
GreatPersonIndividualReference GreatPersonIndividualReference::Create(Unit* subject, Id type) {
    return {subject, type};
}

// Linux XP2 RVA 0x23de260
bool GreatPersonIndividualReference::operator==(const GreatPersonIndividualReference& other) const {
    return unit == other.unit && person == other.person;
}

// Linux XP2 RVA 0x242e6e0
bool UnitComponentLess(const Unit* first, const Unit* second) {
    if (!first || !second) return !first && second;
    return unit_lifetime::GetComponentID(*first).GetBits() < unit_lifetime::GetComponentID(*second).GetBits();
}

// Both comparisons must pass. This is unsuitable as a map comparator.
// Linux XP2 RVA 0x23de280
bool GreatPersonIndividualReference::operator<(const GreatPersonIndividualReference& other) const {
    return UnitComponentLess(unit, other.unit) && person < other.person;
}

void GameplayEvents::BindGreatPeople(const great_people::GreatPeople& people) {
    auto& signals = objects.world.grants.game.GetSignals();
    Listen(signals.great_person_created.Subscribe([this, &people](Unit* unit, Id person, Id yield, Id percent) {
        OnGreatPersonCreated_AttachGameEffects(people, unit, person, yield, percent);
    }));
}

// Linux XP2 RVA 0x23e50c0
void GameplayEvents::OnGreatPersonCreated_AttachGameEffects(
        const great_people::GreatPeople& people, Unit* unit, Id type, Id, Id) {
    const auto ref = GreatPersonIndividualReference::Create(unit, type);
    if (!ref.unit || ref.person == -1 || !people.IndividualAt(ref.person)) return;
    Attach(*this, Source::great_person_birth, ref.person, [&] { return objects.MakeObject(ref.unit); });
}

// Linux XP2 RVA 0x23e10e0
void GameplayEvents::OnCivicCulturevated_AttachGameEffects(const Player* subject, Id type) {
    if (!subject || type == -1) return;
    Attach(*this, Source::civic, type, [&] { return objects.MakeCivic(subject, type); });
}

// Linux XP2 RVA 0x23e2fc0
void GameplayEvents::OnPolicyEnacted_AttachGameEffects(const Player* subject, Id type) {
    if (!subject || type == -1) return;
    Attach(*this, Source::policy, type, [&] { return objects.MakePolicy(subject, type); });
}

// Linux XP2 RVA 0x23e3700
void GameplayEvents::OnGovernmentEnacted_AttachGameEffects(const Player* subject, Id type) {
    if (!subject || type == -1) return;
    Attach(*this, Source::government, type, [&] { return objects.MakeGovernment(subject, type); });
}

// Linux XP2 RVA 0x23e3bd0
void GameplayEvents::OnTechnologyResearched_AttachGameEffects(const Player* subject, Id type) {
    if (!subject || type == -1) return;
    Attach(*this, Source::technology, type, [&] { return objects.MakeTechnology(subject, type); });
}

// Linux XP2 RVA 0x23e4180
void GameplayEvents::OnUnitAbilityEarned_AttachGameEffects(const Unit* subject, Id type) {
    if (!subject || type == -1) return;
    Attach(*this, Source::ability, type, [&] { return objects.MakeAbility(subject, type); });
}

// Linux XP2 RVA 0x23e4650
void GameplayEvents::OnUnitPromotionEarned_AttachGameEffects(const Unit* subject, Id type) {
    if (!subject || type == -1) return;
    Attach(*this, Source::promotion, type, [&] { return objects.MakePromotion(subject, type); });
}

// Linux XP2 RVA 0x23e3290
void GameplayEvents::OnPolicyRetracted_DetachGameEffects(const Player* subject, Id type) {
    if (subject && type != -1) system.ObjectDestroyed(objects.MakePolicy(subject, type));
}

// Linux XP2 RVA 0x23e39d0
void GameplayEvents::OnGovernmentRetracted_DetachGameEffects(const Player* subject, Id type) {
    if (subject && type != -1) system.ObjectDestroyed(objects.MakeGovernment(subject, type));
}

// Linux XP2 RVA 0x23e4450
void GameplayEvents::OnUnitAbilityRevoked_DetachGameEffects(const Unit* subject, Id type) {
    if (subject && type != -1) system.ObjectDestroyed(objects.MakeAbility(subject, type));
}

// Linux XP2 RVA 0x23e4920
void GameplayEvents::OnUnitPromotionRevoked_DetachGameEffects(const Unit* subject, Id type) {
    if (subject && type != -1) system.ObjectDestroyed(objects.MakePromotion(subject, type));
}

// Linux XP2 RVA 0x23dfe50
void GameplayEvents::OnBeliefAddedToReligion_AttachGameEffects(Id belief, Id player, Id religion) {
    if (belief == -1 || player == -1 || religion == -1) return;
    Attach(*this, Source::belief, belief, [&] { return objects.MakeObject(belief, player, religion); });
}

// Linux XP2 RVA 0x23e0120
void GameplayEvents::OnBeliefChosenForPantheon_AttachGameEffects(Id belief, Id player, Id religion) {
    if (belief == -1 || player == -1 || religion == -1) return;
    Attach(*this, Source::belief, belief, [&] { return objects.MakeObject(belief, player, religion); });
}

// Linux XP2 RVA 0x23e03f0
void GameplayEvents::OnBuildingConstructed_AttachGameEffects(const City* city, Id type, Id, bool newly_built) {
    if (!city || type == -1) return;
    const auto* district = Location(*city, type);
    Attach(*this, Source::building, type, [&] { return objects.MakeBuilding(district, type); }, newly_built);
}

// Linux XP2 RVA 0x23e0710
void GameplayEvents::OnBuildingDestroyed_DetachGameEffects(const City* city, Id type, Id, bool) {
    if (city && type != -1) system.ObjectDestroyed(objects.MakeBuilding(Location(*city, type), type));
}

// Linux XP2 RVA 0x23e0940
void GameplayEvents::OnBuildingPillageChanged_UpdateGameEffects(const City* city, Id type, bool pillaged) {
    if (!city || type == -1) return;
    const auto* district = Location(*city, type);
    if (!district) return;
    if (pillaged) system.ClearModifiers(objects.MakeBuilding(district, type));
    else Attach(*this, Source::building, type, [&] { return objects.MakeBuilding(district, type); }, false);
}

// Linux XP2 RVA 0x23e0e20
void GameplayEvents::OnProjectCompleted_AttachGameEffects(const City* city, Id type) {
    if (!city || type == -1) return;
    Attach(*this, Source::project, type, [&] { return objects.MakeObject(city); });
}

// Linux XP2 RVA 0x23e2080
void GameplayEvents::OnDistrictConstructed_AttachGameEffects(const District& district, bool) {
    Attach(*this, Source::district, district.state.type, [&] { return objects.MakeObject(&district); });
}

// Linux XP2 RVA 0x23e27d0
void GameplayEvents::OnDistrictRepaired_AttachGameEffects(const District& district) {
    Attach(*this, Source::district, district.state.type, [&] { return objects.MakeObject(&district); });
}

// Linux XP2 RVA 0x23e25e0
void GameplayEvents::OnDistrictPillaged_DetachGameEffects(const District* district) {
    if (district) system.ClearModifiers(objects.MakeObject(district));
}

// Linux XP2 RVA 0x23e13b0
void GameplayEvents::OnImprovementConstructed_AttachGameEffects(const ImprovementReference& ref) {
    if (ref.plot == -1 || ref.type == -1) return;
    Attach(*this, Source::improvement, ref.type, [&] { return Improvement(objects, ref); });
}

// Linux XP2 RVA 0x23e1ab0
void GameplayEvents::OnImprovementRepaired_AttachGameEffects(const Map::Plot* plot, Id type) {
    const ImprovementReference ref(objects.world, plot, type);
    if (ref.plot == -1 || ref.type == -1) return;
    Attach(*this, Source::improvement, ref.type, [&] { return Improvement(objects, ref); });
}

// Linux XP2 RVA 0x23e1670
void GameplayEvents::OnImprovementDestroyed_DetachGameEffects(const Map::Plot* plot, Id owner, Id type) {
    const ImprovementReference ref(objects.world, plot, type, owner);
    if (ref.plot == -1 || ref.type == -1) return;
    system.ObjectDestroyed(Improvement(objects, ref));
}

// Linux XP2 RVA 0x23e1890
void GameplayEvents::OnImprovementPillaged_DetatchGameEffects(const Map::Plot* plot, Id type) {
    const ImprovementReference ref(objects.world, plot, type);
    if (ref.plot == -1 || ref.type == -1) return;
    system.ClearModifiers(Improvement(objects, ref));
}

// Linux XP2 RVA 0x23e1d90
void GameplayEvents::OnCityDestroyed_DetachGameEffects(const City* city) {
    if (!city) return;
    DestroyMatching(*this, [&](const Object& object) {
        if (const auto* owner = dynamic_cast<const CityObject*>(object.get()))
            return owner->GetCityComponentId() == city->GetComponentID();
        if (const auto* district = dynamic_cast<const DistrictObject*>(object.get()))
            return district->GetCityComponentId() == city->GetComponentID();
        if (const auto* improvement = dynamic_cast<const ImprovementObject*>(object.get()))
            return improvement->GetCityComponentId() == city->GetComponentID();
        const auto* owner = dynamic_cast<const CityInterface*>(object.get());
        return owner && owner->GetCityComponentId() == city->GetComponentID();
    });
}

// Linux XP2 RVA 0x23e2330
void GameplayEvents::OnDistrictDestroyed_DetachGameEffects(const District* district) {
    if (!district) return;
    const auto primary = objects.MakeObject(district);
    DestroyMatching(*this, [&](const Object& object) { return object->GetPrimaryObject() == primary; });
}

// Linux XP2 RVA 0x23e3ea0
void GameplayEvents::OnUnitDestroyed_DetachGameEffects(const Unit* unit) {
    if (!unit) return;
    const auto primary = objects.MakeObject(unit);
    const auto key = unit_lifetime::GetComponentID(*unit);
    DestroyMatching(*this, [&](const Object& object) {
        if (const auto* owner = dynamic_cast<const UnitObject*>(object.get())) return owner->GetUnitComponentId() == key;
        const auto* owner = dynamic_cast<const UnitInterface*>(object.get());
        return owner && owner->GetUnitComponentId() == key;
    });
}

void GameplayEvents::BindPlots(requirements::PlotConditions& plots) {
    BindMovement(plots.unit_moved);
    Listen(plots.constructed.Subscribe([this](const Map::Plot* plot, Id type) {
        OnImprovementConstructed_AttachGameEffects(ImprovementReference(objects.world, plot, type));
    }));
    Listen(plots.destroyed.Subscribe([this](const Map::Plot* plot, Id owner, Id type) {
        OnImprovementDestroyed_DetachGameEffects(plot, owner, type);
    }));
    Listen(plots.pillaged.Subscribe([this](const Map::Plot* plot, Id type) {
        OnImprovementPillaged_DetatchGameEffects(plot, type);
    }));
    Listen(plots.repaired.Subscribe([this](const Map::Plot* plot, Id type) {
        OnImprovementRepaired_AttachGameEffects(plot, type);
    }));
    Listen(plots.district_constructed.Subscribe([this](const District& d) {
        OnDistrictConstructed_AttachGameEffects(d, true);
    }));
    Listen(plots.district_destroyed.Subscribe([this](const District& d) {
        OnDistrictDestroyed_DetachGameEffects(&d);
    }));
    Listen(plots.district_pillaged.Subscribe([this](const District& d) {
        OnDistrictPillaged_DetachGameEffects(&d);
    }));
    Listen(plots.district_repaired.Subscribe([this](const District& d) {
        OnDistrictRepaired_AttachGameEffects(d);
    }));
}

} // namespace c6::modifiers::events

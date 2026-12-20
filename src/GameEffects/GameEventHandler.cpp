#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameEffects/UnitGoodyHutReference.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

#include "GameEffects/Requirements/Plot.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace Simulation::Modifiers::Events {
namespace {

const District* Location(const City& city, Id building) {
    const auto* districts = city.GetDistricts().production;
    const auto plot = city.buildings.GetBuildingLocation(building);
    const auto* row = districts ? districts->GetDistrictAt(plot) : nullptr;
    return row ? row->native : nullptr;
}

template<class Make>
void Attach(GameEffects::GameEventHandler& events, Source source, Id type, Make make, bool allow_once = true) {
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
void DestroyMatching(GameEffects::GameEventHandler& events, Match match) {
    const auto snapshot = events.objects.pool.GetObjects();
    for (const auto& [_, weak] : snapshot) {
        if (const auto object = weak.lock(); object && match(object)) events.system.ObjectDestroyed(object);
    }
    events.objects.pool.Trim();
}

} // namespace

} // namespace Simulation::Modifiers::Events

namespace GameEffects {

using Simulation::Modifiers::Events::Attach;
using Simulation::Modifiers::Events::DestroyMatching;
using Simulation::Modifiers::Events::Source;
using Simulation::Modifiers::Events::CityInterface;

// Linux XP2 RVA 0x23dfe50
void GameEventHandler::OnBeliefAddedToReligion_AttachGameEffects(const BeliefReference& ref) {
    const auto& [type, owner] = ref;
    const auto& [founder, faith] = owner;
    const int belief = int(type), player = int(founder), religion = int(faith);
    if (belief == -1 || player == -1 || religion == -1) return;
    Attach(*this, Source::belief, belief, [&] { return objects.MakeObject(belief, player, religion); });
}

// Linux XP2 RVA 0x23e0120
void GameEventHandler::OnBeliefChosenForPantheon_AttachGameEffects(const BeliefReference& ref) {
    const auto& [type, owner] = ref;
    const auto& [founder, faith] = owner;
    const int belief = int(type), player = int(founder), religion = int(faith);
    if (belief == -1 || player == -1 || religion == -1) return;
    Attach(*this, Source::belief, belief, [&] { return objects.MakeObject(belief, player, religion); });
}

// Linux XP2 RVA 0x23e13b0
void GameEventHandler::OnImprovementConstructed_AttachGameEffects(const GameEffects::ImprovementReference& ref) {
    if (ref.plot == -1 || ref.type == -1) return;
    Attach(*this, Source::improvement, ref.type, [&] { return MakeObject(objects, ref); });
}

// Linux XP2 RVA 0x23e1d90
void GameEventHandler::OnCityDestroyed_DetachGameEffects(const CityReference& city) {
    if (!city) return;
    DestroyMatching(*this, [&](const Simulation::Modifiers::Object& object) {
        if (const auto* owner = dynamic_cast<const GameEffects::Objects::City*>(object.get()))
            return owner->GetCityComponentId() == city->GetComponentID();
        if (const auto* district = dynamic_cast<const GameEffects::Objects::District*>(object.get()))
            return district->GetCityComponentId() == city->GetComponentID();
        if (const auto* improvement = dynamic_cast<const GameEffects::Objects::Improvement*>(object.get()))
            return improvement->GetCityComponentId() == city->GetComponentID();
        const auto* owner = dynamic_cast<const CityInterface*>(object.get());
        return owner && owner->GetCityComponentId() == city->GetComponentID();
    });
}

// Linux XP2 RVA 0x23e2330
void GameEventHandler::OnDistrictDestroyed_DetachGameEffects(const DistrictReference& district) {
    if (!district) return;
    const auto primary = objects.MakeObject(district);
    DestroyMatching(*this, [&](const Simulation::Modifiers::Object& object) { return object->GetPrimaryObject() == primary; });
}

GameEventHandler::GameEventHandler(Simulation::Modifiers::Events::Objects& objects, ModifierSystem& system)
    : objects(objects), system(system) {}

namespace {

const GameCore::Definition::GoodyHutSubType* GoodyHutRow(GameCore::GoodyHutTypes type) {
    using GameCore::Context::Globals;
    if (!Globals::GetContext() || !Globals::GetDefinitions()) return nullptr;
    return GameCore::Definitions::GetGoodyHutSubTypeDefinitions().At(unsigned(type));
}

DatabaseUtility::DefinitionList GoodyHutModifiers(ModifierSystem& system, const GameCore::Definition::GoodyHutSubType& row) {
    auto* effects = system.GetLibrary().m_GameEffects;
    if (!effects) return {};
    return effects->GetDatabaseUtility().GetModifierDefinitions(
        DatabaseUtility::GetGoodyHutSql(), row.GetSubTypeGoodyHut());
}

} // namespace

// Linux XP2 RVA 0x23e4b20
void GameEventHandler::OnUnitGoodyHutTriggered_AttachGameEffects(const UnitGoodyHutReference& ref) {
    if (!ref.Unit || ref.eGoodyHut == GameCore::GoodyHutTypes{-1}) return;
    const auto* row = GoodyHutRow(ref.eGoodyHut);
    if (!row) return;
    const auto definitions = GoodyHutModifiers(system, *row);
    if (definitions.empty()) return;
    const auto owner = objects.MakeObject(ref.Unit);
    for (const auto& definition : definitions) system.AttachModifier(owner, definition, true);
}

// Linux XP2 RVA 0x23e4dd0
void GameEventHandler::OnPlotGoodyHutTriggered_AttachGameEffects(const PlotGoodyHutReference& ref) {
    if (!ref.Plot || ref.eGoodyHut == GameCore::GoodyHutTypes{-1}) return;
    const auto* row = GoodyHutRow(ref.eGoodyHut);
    if (!row || ref.Plot->tile().GetOwner() == -1) return;
    const auto* city = objects.FindCity(Simulation::TeleportOperations::GetOwningCity(ref.Plot->tile()));
    const auto definitions = GoodyHutModifiers(system, *row);
    if (!city || definitions.empty()) return;
    const auto owner = objects.MakeObject(city);
    for (const auto& definition : definitions) system.AttachModifier(owner, definition, true);
}

// Linux XP2 RVA 0x23de240
GreatPersonIndividualReference::GreatPersonIndividualReference() : unit(nullptr), person(-1) {}

// Linux XP2 RVA 0x23de250
GreatPersonIndividualReference::GreatPersonIndividualReference(GameCore::Unit::Instance* subject, Simulation::Modifiers::Id type)
    : unit(subject), person(type) {}

// Linux XP2 RVA 0x242f9b0
GreatPersonIndividualReference GreatPersonIndividualReference::Create(GameCore::Unit::Instance* subject, Simulation::Modifiers::Id type) {
    return {subject, type};
}

// Linux XP2 RVA 0x23de260
bool GreatPersonIndividualReference::operator==(const GreatPersonIndividualReference& other) const {
    return unit == other.unit && person == other.person;
}

} // namespace GameEffects

namespace Simulation::Modifiers::Events {
// Linux XP2 RVA 0x242e6e0
bool UnitComponentLess(const Unit* first, const Unit* second) {
    if (!first || !second) return !first && second;
    return UnitLifetime::GetComponentID(*first).GetBits() < UnitLifetime::GetComponentID(*second).GetBits();
}

} // namespace Simulation::Modifiers::Events

namespace GameEffects {
// Both comparisons must pass. This is unsuitable as a map comparator.
// Linux XP2 RVA 0x23de280
bool GreatPersonIndividualReference::operator<(const GreatPersonIndividualReference& other) const {
    return Simulation::Modifiers::Events::UnitComponentLess(unit, other.unit) && person < other.person;
}

} // namespace GameEffects

namespace Simulation::Modifiers::Events {
void GameplayEvents::BindGreatPeople(const GameCore::Game::GreatPeople& people) {
    auto& signals = objects.world.grants.game.GetSignals();
    Listen(signals.great_person_created.Subscribe([this, &people](Unit* unit, Id person, Id yield, Id percent) {
        OnGreatPersonCreated_AttachGameEffects(people, unit, person, yield, percent);
    }));
}

// Linux XP2 RVA 0x23e50c0
void GameplayEvents::OnGreatPersonCreated_AttachGameEffects(
        const GameCore::Game::GreatPeople& people, Unit* unit, Id type, Id, Id) {
    const auto ref = GameEffects::GreatPersonIndividualReference::Create(unit, type);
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
    Attach(*this, Source::district, district.GetType(), [&] { return objects.MakeObject(&district); });
}

// Linux XP2 RVA 0x23e27d0
void GameplayEvents::OnDistrictRepaired_AttachGameEffects(const District& district) {
    Attach(*this, Source::district, district.GetType(), [&] { return objects.MakeObject(&district); });
}

// Linux XP2 RVA 0x23e25e0
void GameplayEvents::OnDistrictPillaged_DetachGameEffects(const District* district) {
    if (district) system.ClearModifiers(objects.MakeObject(district));
}

// Linux XP2 RVA 0x23e1ab0
void GameplayEvents::OnImprovementRepaired_AttachGameEffects(const GameCore::Map::IInstance::Plot* plot, Id type) {
    const GameEffects::ImprovementReference ref(objects.world, plot, type);
    if (ref.plot == -1 || ref.type == -1) return;
    Attach(*this, Source::improvement, ref.type, [&] { return MakeObject(objects, ref); });
}

// Linux XP2 RVA 0x23e1670
void GameplayEvents::OnImprovementDestroyed_DetachGameEffects(const GameCore::Map::IInstance::Plot* plot, Id owner, Id type) {
    const GameEffects::ImprovementReference ref(objects.world, plot, type, owner);
    if (ref.plot == -1 || ref.type == -1) return;
    system.ObjectDestroyed(MakeObject(objects, ref));
}

// Linux XP2 RVA 0x23e1890
void GameplayEvents::OnImprovementPillaged_DetatchGameEffects(const GameCore::Map::IInstance::Plot* plot, Id type) {
    const GameEffects::ImprovementReference ref(objects.world, plot, type);
    if (ref.plot == -1 || ref.type == -1) return;
    system.ClearModifiers(MakeObject(objects, ref));
}

// Linux XP2 RVA 0x23e3ea0
void GameplayEvents::OnUnitDestroyed_DetachGameEffects(const Unit* unit) {
    if (!unit) return;
    const auto primary = objects.MakeObject(unit);
    const auto key = UnitLifetime::GetComponentID(*unit);
    DestroyMatching(*this, [&](const Object& object) {
        if (const auto* owner = dynamic_cast<const GameEffects::Objects::Unit*>(object.get())) return owner->GetUnitComponentId() == key;
        const auto* owner = dynamic_cast<const UnitInterface*>(object.get());
        return owner && owner->GetUnitComponentId() == key;
    });
}

void GameplayEvents::BindPlots(Requirements::PlotConditions& plots) {
    BindMovement(plots.unit_moved);
    Listen(plots.constructed.Subscribe([this](const GameCore::Map::IInstance::Plot* plot, Id type) {
        OnImprovementConstructed_AttachGameEffects(GameEffects::ImprovementReference(objects.world, plot, type));
    }));
    Listen(plots.destroyed.Subscribe([this](const GameCore::Map::IInstance::Plot* plot, Id owner, Id type) {
        OnImprovementDestroyed_DetachGameEffects(plot, owner, type);
    }));
    Listen(plots.pillaged.Subscribe([this](const GameCore::Map::IInstance::Plot* plot, Id type) {
        OnImprovementPillaged_DetatchGameEffects(plot, type);
    }));
    Listen(plots.repaired.Subscribe([this](const GameCore::Map::IInstance::Plot* plot, Id type) {
        OnImprovementRepaired_AttachGameEffects(plot, type);
    }));
    Listen(plots.district_constructed.Subscribe([this](const DistrictWork& d) {
        if (d.native) OnDistrictConstructed_AttachGameEffects(*d.native, true);
    }));
    Listen(plots.district_destroyed.Subscribe([this](const DistrictWork& d) {
        OnDistrictDestroyed_DetachGameEffects(d.native);
    }));
    Listen(plots.district_pillaged.Subscribe([this](const DistrictWork& d) {
        OnDistrictPillaged_DetachGameEffects(d.native);
    }));
    Listen(plots.district_repaired.Subscribe([this](const DistrictWork& d) {
        if (d.native) OnDistrictRepaired_AttachGameEffects(*d.native);
    }));
}

} // namespace Simulation::Modifiers::Events

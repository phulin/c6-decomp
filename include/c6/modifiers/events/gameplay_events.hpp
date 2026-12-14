#pragma once

#include "c6/modifiers/events/effect_owners.hpp"

namespace c6::quests { struct CommemorationEffects; }
namespace c6::great_people { struct GreatPeople; }
namespace c6::requirements { struct PlotConditions; }

namespace c6::modifiers::events {

struct GreatPersonIndividualReference {
    Unit* unit;
    Id person;
    GreatPersonIndividualReference();
    GreatPersonIndividualReference(Unit*, Id);
    static GreatPersonIndividualReference Create(Unit*, Id);
    bool operator==(const GreatPersonIndividualReference&) const;
    bool operator<(const GreatPersonIndividualReference&) const;
};

bool UnitComponentLess(const Unit*, const Unit*);

struct GameplayEvents : GameEventHandler {
    GameplayEvents(Objects& objects, ModifierSystem& system) : objects(objects), system(system) {}
    // All event sources and rule tables must outlive this handler.
    GameplayEvents(EventRules&, Movement&, collections::Roster&, requirements::CitySignals&,
                   const great_people::GreatActivation&, AllianceEffects&, quests::CommemorationEffects&);
    Objects& objects;
    ModifierSystem& system;
    // Resolve additional host-defined modifier objects during deletion scans.
    std::function<Component(const Object&)> city_component{}, unit_component{};
    void BindGreatPeople(const great_people::GreatPeople&);
    void OnGreatPersonCreated_AttachGameEffects(const great_people::GreatPeople&, Unit*, Id type, Id yield, Id percent);
    void BindPlots(requirements::PlotConditions&);
    void OnCivicCulturevated_AttachGameEffects(const Player* subject, Id type);
    void OnPolicyEnacted_AttachGameEffects(const Player* subject, Id type);
    void OnGovernmentEnacted_AttachGameEffects(const Player* subject, Id type);
    void OnTechnologyResearched_AttachGameEffects(const Player* subject, Id type);
    void OnUnitAbilityEarned_AttachGameEffects(const Unit* subject, Id type);
    void OnUnitPromotionEarned_AttachGameEffects(const Unit* subject, Id type);
    void OnPolicyRetracted_DetachGameEffects(const Player* subject, Id type);
    void OnGovernmentRetracted_DetachGameEffects(const Player* subject, Id type);
    void OnUnitAbilityRevoked_DetachGameEffects(const Unit* subject, Id type);
    void OnUnitPromotionRevoked_DetachGameEffects(const Unit* subject, Id type);
    void OnBeliefAddedToReligion_AttachGameEffects(Id belief, Id player, Id religion);
    void OnBeliefChosenForPantheon_AttachGameEffects(Id belief, Id player, Id religion);
    void OnBuildingConstructed_AttachGameEffects(const City* city, Id type, Id, bool newly_built);
    void OnBuildingDestroyed_DetachGameEffects(const City* city, Id type, Id, bool);
    void OnBuildingPillageChanged_UpdateGameEffects(const City* city, Id type, bool pillaged);
    void OnProjectCompleted_AttachGameEffects(const City* city, Id type);
    void OnDistrictConstructed_AttachGameEffects(const District& district, bool);
    void OnDistrictRepaired_AttachGameEffects(const District& district);
    void OnDistrictPillaged_DetachGameEffects(const District* district);
    void OnImprovementConstructed_AttachGameEffects(const ImprovementReference& ref);
    void OnImprovementRepaired_AttachGameEffects(const Map::Plot* plot, Id type);
    void OnImprovementDestroyed_DetachGameEffects(const Map::Plot* plot, Id owner, Id type);
    void OnImprovementPillaged_DetatchGameEffects(const Map::Plot* plot, Id type);
    void OnCityDestroyed_DetachGameEffects(const City* city);
    void OnDistrictDestroyed_DetachGameEffects(const District* district);
    void OnUnitDestroyed_DetachGameEffects(const Unit* unit);
};

} // namespace c6::modifiers::events

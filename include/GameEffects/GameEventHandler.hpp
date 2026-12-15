#pragma once

#include "GameEffects/Objects/EffectOwners.hpp"

namespace Simulation::Quests { struct CommemorationEffects; }
namespace GameCore::Game { struct GreatPeople; }
namespace Simulation::Requirements { struct PlotConditions; }

namespace GameEffects {

struct GreatPersonIndividualReference {
    GameCore::Unit::Instance* unit;
    Simulation::Modifiers::Id person;
    GreatPersonIndividualReference();
    GreatPersonIndividualReference(GameCore::Unit::Instance*, Simulation::Modifiers::Id);
    static GreatPersonIndividualReference Create(GameCore::Unit::Instance*, Simulation::Modifiers::Id);
    bool operator==(const GreatPersonIndividualReference&) const;
    bool operator<(const GreatPersonIndividualReference&) const;
};

class GameEventHandler : public Simulation::Modifiers::GameEventHandler {
public:
    GameEventHandler(Simulation::Modifiers::Events::Objects& objects, ModifierSystem& system)
        : objects(objects), system(system) {}
    Simulation::Modifiers::Events::Objects& objects;
    ModifierSystem& system;
    void BindGoodyHuts();
    void OnUnitGoodyHutTriggered_AttachGameEffects(const UnitGoodyHutReference&);
    void OnPlotGoodyHutTriggered_AttachGameEffects(const PlotGoodyHutReference&);
};

} // namespace GameEffects

namespace Simulation::Modifiers::Events {
bool UnitComponentLess(const Unit*, const Unit*);

struct GameplayEvents : GameEffects::GameEventHandler {
    using GameEffects::GameEventHandler::GameEventHandler;
    // All event sources and rule tables must outlive this handler.
    GameplayEvents(EventRules&, Movement&, Collections::Roster&, Requirements::CitySignals&,
                   const GreatPeople::GreatActivation&, AllianceEffects&, Quests::CommemorationEffects&);
    void BindGreatPeople(const GameCore::Game::GreatPeople&);
    void OnGreatPersonCreated_AttachGameEffects(const GameCore::Game::GreatPeople&, Unit*, Id type, Id yield, Id percent);
    void BindUnitEffects();
    void BindPlots(Requirements::PlotConditions&);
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
    void OnImprovementConstructed_AttachGameEffects(const GameEffects::ImprovementReference& ref);
    void OnImprovementRepaired_AttachGameEffects(const GameCore::Map::IInstance::Plot* plot, Id type);
    void OnImprovementDestroyed_DetachGameEffects(const GameCore::Map::IInstance::Plot* plot, Id owner, Id type);
    void OnImprovementPillaged_DetatchGameEffects(const GameCore::Map::IInstance::Plot* plot, Id type);
    void OnCityDestroyed_DetachGameEffects(const City* city);
    void OnDistrictDestroyed_DetachGameEffects(const District* district);
    void OnUnitDestroyed_DetachGameEffects(const Unit* unit);
};

} // namespace Simulation::Modifiers::Events

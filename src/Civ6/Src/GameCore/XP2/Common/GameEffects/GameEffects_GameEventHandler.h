#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Governor { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct ImprovementReference; }
namespace GameEffects { class Instance; }
namespace GameEffects { struct PlotGoodyHutReference; }
namespace GameEffects { struct UnitGoodyHutReference; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects {

class GameEventHandler {
    GameEffects::Instance & m_GameEffects;
    std::vector<GameCore::Message::Handle, std::allocator<GameCore::Message::Handle> > m_Handles;
    GameCore::Message::Handle m_PlayerUnitMovedRouterHandle;
    GameCore::Message::Handle m_UnitMovedRouterHandle;
    std::map<GameCore::PlayerTypes, GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::less<GameCore::PlayerTypes>, std::allocator<std::pair<const GameCore::PlayerTypes, GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > > > > m_PlayerUnitMovedSignals;
    std::map<GameCore::Player::ComponentID, GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> >, std::less<GameCore::Player::ComponentID>, std::allocator<std::pair<const GameCore::Player::ComponentID, GameCore::Message::Signal<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &), GameCore::Message::SignalBase::CollectorDefault<void> > > > > m_UnitMovedSignals;
public:
    // XP2 declaration 0x23de2b0
    GameEventHandler(GameEffects::Instance & gameEffects);
    GameEventHandler(const GameEffects::GameEventHandler &);
    GameEventHandler(GameEffects::GameEventHandler &&);
    // XP2 declaration 0x23e7cf0
    ~GameEventHandler();
    GameEffects::GameEventHandler & operator=(const GameEffects::GameEventHandler &);
    GameEffects::GameEventHandler & operator=(GameEffects::GameEventHandler &&);
    // XP2 declaration 0x238c0a0
    GameCore::Message::Handle WhenUnitMoves(GameCore::Player::ComponentID unitId, std::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)> func);
    // XP2 declaration 0x23e7dd0
    GameCore::Message::Handle WhenPlayerUnitMoves(GameCore::PlayerTypes ePlayer, std::function<void (GameCore::Unit::Instance *, const GameCore::PlotCoord &, const GameCore::PlotCoord &)> func);
protected:
    // XP2 declaration 0x23dfe20
    void Listen(GameCore::Message::Handle && handle);
    // XP2 declaration 0x23e6aa0
    void OnAllianceLeveled_ReapplyGameEffects(GameCore::Player::Instance & playera, GameCore::Player::Instance & playerb, int newLevel);
    // XP2 declaration 0x23e6580
    void OnAllianceStarted_AttachGameEffects(const GameEffects::AllianceReference & alliance);
    // XP2 declaration 0x23e68c0
    void OnAllianceEnded_DetachGameEffects(const GameEffects::AllianceReference & alliance);
    // XP2 declaration 0x23dfe50
    void OnBeliefAddedToReligion_AttachGameEffects(const GameEffects::BeliefReference & belief);
    // XP2 declaration 0x23e0120
    void OnBeliefChosenForPantheon_AttachGameEffects(const GameEffects::BeliefReference & belief);
    // XP2 declaration 0x23e03f0
    void OnBuildingConstructed_AttachGameEffects(const GameCore::City::Instance * city, GameCore::BuildingTypes building, int plotIndex, bool originalConstruction);
    // XP2 declaration 0x23e0710
    void OnBuildingDestroyed_DetachGameEffects(const GameCore::City::Instance * city, GameCore::BuildingTypes building, int, bool);
    // XP2 declaration 0x23e0940
    void OnBuildingPillageChanged_UpdateGameEffects(const GameCore::City::Instance * city, GameCore::BuildingTypes building, bool pillageState);
    // XP2 declaration 0x23e0e20
    void OnProjectCompleted_AttachGameEffects(GameCore::City::Instance * city, GameCore::ProjectTypes project);
    // XP2 declaration 0x23e1d90
    void OnCityDestroyed_DetachGameEffects(const GameEffects::CityReference & city);
    // XP2 declaration 0x23e10e0
    void OnCivicCulturevated_AttachGameEffects(const GameCore::Player::Instance * player, GameCore::CivicTypes civic);
    // XP2 declaration 0x23e2080
    void OnDistrictConstructed_AttachGameEffects(const GameEffects::DistrictReference & district, bool originalConstruction);
    // XP2 declaration 0x23e2330
    void OnDistrictDestroyed_DetachGameEffects(const GameEffects::DistrictReference & district);
    // XP2 declaration 0x23e25e0
    void OnDistrictPillaged_DetachGameEffects(const GameEffects::DistrictReference & district);
    // XP2 declaration 0x23e27d0
    void OnDistrictRepaired_AttachGameEffects(const GameEffects::DistrictReference & district);
    // XP2 declaration 0x23e13b0
    void OnImprovementConstructed_AttachGameEffects(const GameEffects::ImprovementReference & improvement);
    // XP2 declaration 0x23e1670
    void OnImprovementDestroyed_DetachGameEffects(GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes eImprovement, bool bPillaged);
    // XP2 declaration 0x23e1890
    void OnImprovementPillaged_DetatchGameEffects(GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x23e1ab0
    void OnImprovementRepaired_AttachGameEffects(GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x23e2a80
    void OnPlayerInitialized_AttachGameEffects(const GameEffects::PlayerReference & player);
    // XP2 declaration 0x23e2db0
    void OnPlayerAgendaAdded_AttachGameEffects(const GameEffects::PlayerReference & player, GameCore::AgendaTypes agenda, GameCore::DiplomaticVisibilityTypes visibility);
    // XP2 declaration 0x23e2fc0
    void OnPolicyEnacted_AttachGameEffects(const GameCore::Player::Instance * player, GameCore::PolicyTypes policy);
    // XP2 declaration 0x23e3290
    void OnPolicyRetracted_DetachGameEffects(const GameCore::Player::Instance * player, GameCore::PolicyTypes policy);
    // XP2 declaration 0x23e3490
    void OnGameStarted_AttachGameEffects();
    // XP2 declaration 0x23e3700
    void OnGovernmentEnacted_AttachGameEffects(const GameCore::Player::Instance * player, GameCore::GovernmentTypes government);
    // XP2 declaration 0x23e39d0
    void OnGovernmentRetracted_DetachGameEffects(const GameCore::Player::Instance * player, GameCore::GovernmentTypes government);
    // XP2 declaration 0x23e3bd0
    void OnTechnologyResearched_AttachGameEffects(const GameCore::Player::Instance * player, GameCore::TechTypes tech);
    // XP2 declaration 0x23e3ea0
    void OnUnitDestroyed_DetachGameEffects(const GameEffects::UnitReference & unit);
    // XP2 declaration 0x23e4180
    void OnUnitAbilityEarned_AttachGameEffects(const GameCore::Unit::Instance * unit, GameCore::UnitAbilityTypes ability);
    // XP2 declaration 0x23e4450
    void OnUnitAbilityRevoked_DetachGameEffects(const GameCore::Unit::Instance * unit, GameCore::UnitAbilityTypes ability);
    // XP2 declaration 0x23e4650
    void OnUnitPromotionEarned_AttachGameEffects(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion);
    // XP2 declaration 0x23e4920
    void OnUnitPromotionRevoked_DetachGameEffects(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion);
    // XP2 declaration 0x23e4b20
    void OnUnitGoodyHutTriggered_AttachGameEffects(const GameEffects::UnitGoodyHutReference & goodyHut);
    // XP2 declaration 0x23e4dd0
    void OnPlotGoodyHutTriggered_AttachGameEffects(const GameEffects::PlotGoodyHutReference & goodyHut);
    // XP2 declaration 0x23e50c0
    void OnGreatPersonCreated_AttachGameEffects(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes greatPerson, GameCore::YieldTypes patronageYield, int patronagePercent);
    // XP2 declaration 0x23e5370
    void OnGreatPersonActivated_AttachGameEffects(GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes greatPerson);
    // XP2 declaration 0x23e5ae0
    void OnGovernorEstablished_AttachGameEffects(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23e5ee0
    void OnGovernorRemovedFromCity_DetachGameEffects(const GameCore::Governor::Instance * governor, const GameCore::City::Instance * city);
    // XP2 declaration 0x23e60e0
    void OnGovernorPromoted_AttachGameEffects(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion);
    // XP2 declaration 0x23e6b20
    void OnCommemorationBegun_AttachGameEffects(GameCore::CommemorationTypes commemorationType, GameCore::PlayerTypes player);
    // XP2 declaration 0x23e6df0
    void OnCommemorationEnded_DetachGameEffects(GameCore::CommemorationTypes commemorationType, GameCore::PlayerTypes player);
    // XP2 declaration 0x23e6ff0
    void OnPrideMomentComplimented_AttachGameEffects(int momentID, GameCore::MomentTypes momentType, GameCore::PlayerTypes player, GameCore::PlayerTypes recipient);
    // XP2 declaration 0x23e72c0
    void OnPlotAnnexed_ReapplyGameEffects(GameCore::PlayerTypes ePlayer, GameCore::City::Instance * pkCity, GameCore::Map::Plot::Instance * pkPlot, GameCore::Player::CityID oldCityId);
    // XP2 declaration 0x23e77a0
    void OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork);
    // XP2 declaration 0x23e7a70
    void OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance * pkCity, GameCore::GreatWorkTypes eGreatWork);
};

} // namespace GameEffects

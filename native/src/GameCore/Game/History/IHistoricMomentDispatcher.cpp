#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/History/ArtifactExtracted.hpp"
#include "GameCore/Game/History/BeliefAddedToReligionMomentDispatcher.hpp"
#include "GameCore/Game/History/BuildingConstructedMomentDispatcher.hpp"
#include "GameCore/Game/History/CityBuiltMomentDispatcher.hpp"
#include "GameCore/Game/History/CityChangesReligionMomentDispatcher.hpp"
#include "GameCore/Game/History/CityPopulationChangedMomentDispatcher.hpp"
#include "GameCore/Game/History/CityPowerGeneratedFromResource.hpp"
#include "GameCore/Game/History/CityTransferredMomentDispatcher.hpp"
#include "GameCore/Game/History/CivicCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/CoastalFloodMitigated.hpp"
#include "GameCore/Game/History/CombatOccurredMomentDispatcher.hpp"
#include "GameCore/Game/History/DiplomaticVPChanged.hpp"
#include "GameCore/Game/History/DisloyalCityKeptMomentDispatcher.hpp"
#include "GameCore/Game/History/DistrictConstructedMomentDispatcher.hpp"
#include "GameCore/Game/History/EmergencyEndedMomentDispatcher.hpp"
#include "GameCore/Game/History/GameEraChangedMomentDispatcher.hpp"
#include "GameCore/Game/History/GovernmentEnactedMomentDispatcher.hpp"
#include "GameCore/Game/History/GovernorAppointedMomentDispatcher.hpp"
#include "GameCore/Game/History/GovernorPromotedMomentDispatcher.hpp"
#include "GameCore/Game/History/HeroCreated.hpp"
#include "GameCore/Game/History/HeroExpired.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/Game/History/ImprovementConstructedMomentDispatcher.hpp"
#include "GameCore/Game/History/InquisitionLaunchedMomentDispatcher.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Game/History/NationalParkCreatedDispatcher.hpp"
#include "GameCore/Game/History/ProjectCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/RandomEventSeaLevelDispatcher.hpp"
#include "GameCore/Game/History/ReligionFoundedMomentDispatcher.hpp"
#include "GameCore/Game/History/ResourceMonopolyGained.hpp"
#include "GameCore/Game/History/RiverFloodMitigated.hpp"
#include "GameCore/Game/History/RouteChangedDispatched.hpp"
#include "GameCore/Game/History/TechCompletedMomentDispatcher.hpp"
#include "GameCore/Game/History/TradingPostChangedDispatcher.hpp"
#include "GameCore/Game/History/UnitArmyFormedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitCorpsFormedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitCreatedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitPromotedMomentDispatcher.hpp"
#include "GameCore/Game/History/UnitTourismBombMomentDispatcher.hpp"
#include "GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"
#include "GameCore/Game/History/WorldCongressResolutionVoteSuccessful.hpp"
#include "GameCore/Message/Handle.hpp"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29ed5b0
BuildingConstructedMomentDispatcher::~BuildingConstructedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed6b0
CombatOccurredMomentDispatcher::~CombatOccurredMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed710
DistrictConstructedMomentDispatcher::~DistrictConstructedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed770
GovernmentEnactedMomentDispatcher::~GovernmentEnactedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed790
// Linux XP2 RVA 0x29eda10
IHistoricMomentDispatcher::~IHistoricMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed4f0
void IHistoricMomentDispatcher::Shutdown() {
    for (auto& handle : m_Handles) handle.Unsubscribe();
}

// Linux XP2 RVA 0x29e1730
void IHistoricMomentDispatcher::HandleMoment(GameCore::Game::History::Moment & moment) {
    if (Context::Globals::EditGame()) Manager::Edit().HandleMoment(moment);
}

// Linux XP2 RVA 0x29e1760
bool IHistoricMomentDispatcher::HasMoment(MomentTypes type, PlayerTypes player) const {
    for (const auto& moment : Manager::Get().GetMomentList()) {
        if (moment.GetType() == type &&
            (player == PlayerTypes::NO_PLAYER || moment.GetActingPlayerID() == player))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x29e17e0
bool IHistoricMomentDispatcher::HasMomentWithData(
        MomentTypes type, MomentDataTypes dataType, int value, PlayerTypes player) const {
    for (const auto& moment : Manager::Get().GetMomentList()) {
        if (moment.GetType() == type &&
            (player == PlayerTypes::NO_PLAYER || moment.GetActingPlayerID() == player) &&
            moment.GetExtraData(dataType) == value)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x29e1880
bool IHistoricMomentDispatcher::HasMomentWithActionPlot(
        MomentTypes type, PlotCoord plot, PlayerTypes player) const {
    for (const auto& moment : Manager::Get().GetMomentList()) {
        if (moment.GetType() == type &&
            (player == PlayerTypes::NO_PLAYER || moment.GetActingPlayerID() == player) &&
            moment.GetActionPlot().IsValid() && moment.GetActionPlot() == plot)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x29ed7f0
ImprovementConstructedMomentDispatcher::~ImprovementConstructedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed810
InquisitionLaunchedMomentDispatcher::~InquisitionLaunchedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed830
NationalParkCreatedDispatcher::~NationalParkCreatedDispatcher() = default;

// Linux XP2 RVA 0x29ed850
ProjectCompletedMomentDispatcher::~ProjectCompletedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed870
RandomEventSeaLevelDispatcher::~RandomEventSeaLevelDispatcher() = default;

// Linux XP2 RVA 0x29ed890
ReligionFoundedMomentDispatcher::~ReligionFoundedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed550
ResourceMonopolyGained::~ResourceMonopolyGained() = default;

// Linux XP2 RVA 0x29ed8b0
RiverFloodMitigated::~RiverFloodMitigated() = default;

// Linux XP2 RVA 0x29ed8d0
RouteChangedDispatched::~RouteChangedDispatched() = default;

// Linux XP2 RVA 0x29ed8f0
TechCompletedMomentDispatcher::~TechCompletedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed910
TradingPostChangedDispatcher::~TradingPostChangedDispatcher() = default;

// Linux XP2 RVA 0x29ed950
UnitArmyFormedMomentDispatcher::~UnitArmyFormedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed970
UnitCorpsFormedMomentDispatcher::~UnitCorpsFormedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed990
UnitCreatedMomentDispatcher::~UnitCreatedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed930
UnitPromotedMomentDispatcher::~UnitPromotedMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed9b0
UnitTourismBombMomentDispatcher::~UnitTourismBombMomentDispatcher() = default;

// Linux XP2 RVA 0x29ed9d0
WorldCongressResolutionBidSuccessful::~WorldCongressResolutionBidSuccessful() = default;

// Linux XP2 RVA 0x29ed9f0
WorldCongressResolutionVoteSuccessful::~WorldCongressResolutionVoteSuccessful() = default;

} // namespace GameCore::Game::History

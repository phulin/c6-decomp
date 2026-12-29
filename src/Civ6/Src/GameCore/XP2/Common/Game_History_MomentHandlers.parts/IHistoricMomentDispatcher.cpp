#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ArtifactExtracted.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/BeliefAddedToReligionMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/BuildingConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityBuiltMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityChangesReligionMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPopulationChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityPowerGeneratedFromResource.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CityTransferredMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CivicCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CoastalFloodMitigated.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/CombatOccurredMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DiplomaticVPChanged.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DisloyalCityKeptMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DistrictConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/EmergencyEndedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GameEraChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernmentEnactedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernorAppointedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GovernorPromotedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/HeroCreated.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/HeroExpired.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ImprovementConstructedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/InquisitionLaunchedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/NationalParkCreatedDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ProjectCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RandomEventSeaLevelDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ReligionFoundedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ResourceMonopolyGained.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RiverFloodMitigated.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RouteChangedDispatched.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TechCompletedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/TradingPostChangedDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitArmyFormedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCorpsFormedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitCreatedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitPromotedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitTourismBombMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionBidSuccessful.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionVoteSuccessful.hpp"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "au/GameCore/Game/History/IHistoricMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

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

} // namespace GameCore::Game::History

namespace GameCore::Game::History {

IHistoricMomentDispatcher::~IHistoricMomentDispatcher() = default;

} // namespace GameCore::Game::History

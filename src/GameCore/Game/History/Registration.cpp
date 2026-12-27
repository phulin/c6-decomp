// Registers every historic moment handler on startup, in XP2's order.
#include "GameCore/AutoRegister.hpp"
#include "au/GameCore/Game/History/Registration.cpp.h"

#define REGISTER(type) \
    namespace GameCore::Game::History { class type; } \
    extern template class GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, \
        GameCore::Game::History::type>; \
    static GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, \
        GameCore::Game::History::type> s_##type;

namespace GameCore::Game::History { class IHistoricMomentDispatcher; }

REGISTER(HeroCreated)
REGISTER(HeroExpired)
REGISTER(ResourceMonopolyGained)
REGISTER(ArtifactExtracted)
REGISTER(BeliefAddedToReligionMomentDispatcher)
REGISTER(BuildingConstructedMomentDispatcher)
REGISTER(CityBuiltMomentDispatcher)
REGISTER(CityChangesReligionMomentDispatcher)
REGISTER(CityPopulationChangedMomentDispatcher)
REGISTER(CityPowerGeneratedFromResource)
REGISTER(CityTransferredMomentDispatcher)
REGISTER(CivicCompletedMomentDispatcher)
REGISTER(CoastalFloodMitigated)
REGISTER(CombatOccurredMomentDispatcher)
REGISTER(DiplomaticVPChanged)
REGISTER(DisloyalCityKeptMomentDispatcher)
REGISTER(DistrictConstructedMomentDispatcher)
REGISTER(EmergencyEndedMomentDispatcher)
REGISTER(GameEraChangedMomentDispatcher)
REGISTER(GovernmentEnactedMomentDispatcher)
REGISTER(GovernorPromotedMomentDispatcher)
REGISTER(GovernorAppointedMomentDispatcher)
REGISTER(ImprovementConstructedMomentDispatcher)
REGISTER(InquisitionLaunchedMomentDispatcher)
REGISTER(NationalParkCreatedDispatcher)
REGISTER(ProjectCompletedMomentDispatcher)
REGISTER(RandomEventSeaLevelDispatcher)
REGISTER(ReligionFoundedMomentDispatcher)
REGISTER(RiverFloodMitigated)
REGISTER(RouteChangedDispatched)
REGISTER(TechCompletedMomentDispatcher)
REGISTER(TradingPostChangedDispatcher)
REGISTER(UnitPromotedMomentDispatcher)
REGISTER(UnitArmyFormedMomentDispatcher)
REGISTER(UnitCorpsFormedMomentDispatcher)
REGISTER(UnitCreatedMomentDispatcher)
REGISTER(UnitTourismBombMomentDispatcher)
REGISTER(WorldCongressResolutionBidSuccessful)
REGISTER(WorldCongressResolutionVoteSuccessful)

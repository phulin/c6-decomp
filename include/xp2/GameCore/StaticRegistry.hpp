#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore {

template<> class StaticRegistry<xp2::Type<"GameCore::Game::History::IHistoricMomentDispatcher">> {
public:
    // XP2 declaration 0x29dbaa0
    // DWARF: static GameCore::StaticRegistry<GameCore::Game::History::IHistoricMomentDispatcher>::Types & GetTypes();
    static xp2::Type<"GameCore::StaticRegistry<GameCore::Game::History::IHistoricMomentDispatcher>::Types"> & GetTypes();
    // XP2 declaration 0x29ee3c0
    // DWARF: static void Register<GameCore::Game::History::HeroCreated>();
    static void Register(xp2::Specialization<"GameCore::Game::History::HeroCreated">);
    // XP2 declaration 0x29ee8a0
    // DWARF: static void Register<GameCore::Game::History::HeroExpired>();
    static void Register(xp2::Specialization<"GameCore::Game::History::HeroExpired">);
    // XP2 declaration 0x29eeb10
    // DWARF: static void Register<GameCore::Game::History::ResourceMonopolyGained>();
    static void Register(xp2::Specialization<"GameCore::Game::History::ResourceMonopolyGained">);
    // XP2 declaration 0x29eee70
    // DWARF: static void Register<GameCore::Game::History::ArtifactExtracted>();
    static void Register(xp2::Specialization<"GameCore::Game::History::ArtifactExtracted">);
    // XP2 declaration 0x29ef3c0
    // DWARF: static void Register<GameCore::Game::History::BeliefAddedToReligionMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::BeliefAddedToReligionMomentDispatcher">);
    // XP2 declaration 0x29ef630
    // DWARF: static void Register<GameCore::Game::History::BuildingConstructedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::BuildingConstructedMomentDispatcher">);
    // XP2 declaration 0x29ef7b0
    // DWARF: static void Register<GameCore::Game::History::CityBuiltMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CityBuiltMomentDispatcher">);
    // XP2 declaration 0x29efc30
    // DWARF: static void Register<GameCore::Game::History::CityChangesReligionMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CityChangesReligionMomentDispatcher">);
    // XP2 declaration 0x29f0180
    // DWARF: static void Register<GameCore::Game::History::CityPopulationChangedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CityPopulationChangedMomentDispatcher">);
    // XP2 declaration 0x29f03f0
    // DWARF: static void Register<GameCore::Game::History::CityPowerGeneratedFromResource>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CityPowerGeneratedFromResource">);
    // XP2 declaration 0x29f0750
    // DWARF: static void Register<GameCore::Game::History::CityTransferredMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CityTransferredMomentDispatcher">);
    // XP2 declaration 0x29f09c0
    // DWARF: static void Register<GameCore::Game::History::CivicCompletedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CivicCompletedMomentDispatcher">);
    // XP2 declaration 0x29f0c30
    // DWARF: static void Register<GameCore::Game::History::CoastalFloodMitigated>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CoastalFloodMitigated">);
    // XP2 declaration 0x29f0ff0
    // DWARF: static void Register<GameCore::Game::History::CombatOccurredMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::CombatOccurredMomentDispatcher">);
    // XP2 declaration 0x29f1140
    // DWARF: static void Register<GameCore::Game::History::DiplomaticVPChanged>();
    static void Register(xp2::Specialization<"GameCore::Game::History::DiplomaticVPChanged">);
    // XP2 declaration 0x29f14b0
    // DWARF: static void Register<GameCore::Game::History::DisloyalCityKeptMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::DisloyalCityKeptMomentDispatcher">);
    // XP2 declaration 0x29f1720
    // DWARF: static void Register<GameCore::Game::History::DistrictConstructedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::DistrictConstructedMomentDispatcher">);
    // XP2 declaration 0x29f1870
    // DWARF: static void Register<GameCore::Game::History::EmergencyEndedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::EmergencyEndedMomentDispatcher">);
    // XP2 declaration 0x29f1ae0
    // DWARF: static void Register<GameCore::Game::History::GameEraChangedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::GameEraChangedMomentDispatcher">);
    // XP2 declaration 0x29f1d50
    // DWARF: static void Register<GameCore::Game::History::GovernmentEnactedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::GovernmentEnactedMomentDispatcher">);
    // XP2 declaration 0x29f1ea0
    // DWARF: static void Register<GameCore::Game::History::GovernorPromotedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::GovernorPromotedMomentDispatcher">);
    // XP2 declaration 0x29f2110
    // DWARF: static void Register<GameCore::Game::History::GovernorAppointedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::GovernorAppointedMomentDispatcher">);
    // XP2 declaration 0x29f2380
    // DWARF: static void Register<GameCore::Game::History::ImprovementConstructedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::ImprovementConstructedMomentDispatcher">);
    // XP2 declaration 0x29f24e0
    // DWARF: static void Register<GameCore::Game::History::InquisitionLaunchedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::InquisitionLaunchedMomentDispatcher">);
    // XP2 declaration 0x29f2750
    // DWARF: static void Register<GameCore::Game::History::NationalParkCreatedDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::NationalParkCreatedDispatcher">);
    // XP2 declaration 0x29f2a20
    // DWARF: static void Register<GameCore::Game::History::ProjectCompletedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::ProjectCompletedMomentDispatcher">);
    // XP2 declaration 0x29f2b90
    // DWARF: static void Register<GameCore::Game::History::RandomEventSeaLevelDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::RandomEventSeaLevelDispatcher">);
    // XP2 declaration 0x29f2ef0
    // DWARF: static void Register<GameCore::Game::History::ReligionFoundedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::ReligionFoundedMomentDispatcher">);
    // XP2 declaration 0x29f3160
    // DWARF: static void Register<GameCore::Game::History::RiverFloodMitigated>();
    static void Register(xp2::Specialization<"GameCore::Game::History::RiverFloodMitigated">);
    // XP2 declaration 0x29f34c0
    // DWARF: static void Register<GameCore::Game::History::RouteChangedDispatched>();
    static void Register(xp2::Specialization<"GameCore::Game::History::RouteChangedDispatched">);
    // XP2 declaration 0x29f3720
    // DWARF: static void Register<GameCore::Game::History::TechCompletedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::TechCompletedMomentDispatcher">);
    // XP2 declaration 0x29f3990
    // DWARF: static void Register<GameCore::Game::History::TradingPostChangedDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::TradingPostChangedDispatcher">);
    // XP2 declaration 0x29f3c10
    // DWARF: static void Register<GameCore::Game::History::UnitPromotedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::UnitPromotedMomentDispatcher">);
    // XP2 declaration 0x29f3d60
    // DWARF: static void Register<GameCore::Game::History::UnitArmyFormedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::UnitArmyFormedMomentDispatcher">);
    // XP2 declaration 0x29f3fd0
    // DWARF: static void Register<GameCore::Game::History::UnitCorpsFormedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::UnitCorpsFormedMomentDispatcher">);
    // XP2 declaration 0x29f4240
    // DWARF: static void Register<GameCore::Game::History::UnitCreatedMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::UnitCreatedMomentDispatcher">);
    // XP2 declaration 0x29f4780
    // DWARF: static void Register<GameCore::Game::History::UnitTourismBombMomentDispatcher>();
    static void Register(xp2::Specialization<"GameCore::Game::History::UnitTourismBombMomentDispatcher">);
    // XP2 declaration 0x29f4cd0
    // DWARF: static void Register<GameCore::Game::History::WorldCongressResolutionBidSuccessful>();
    static void Register(xp2::Specialization<"GameCore::Game::History::WorldCongressResolutionBidSuccessful">);
    // XP2 declaration 0x29f4f40
    // DWARF: static void Register<GameCore::Game::History::WorldCongressResolutionVoteSuccessful>();
    static void Register(xp2::Specialization<"GameCore::Game::History::WorldCongressResolutionVoteSuccessful">);
};

} // namespace xp2::GameCore

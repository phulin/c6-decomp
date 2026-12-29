#include "FixedPointT.inl"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Entry.hpp"
#include "GameCore/Cache/AiGrandStrategic/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "GameCore/Cache/EventStreamPolicy.inl"
#include "GameCore/Cache/Game/Gossip/OccurenceString.hpp"
#include "GameCore/Cache/Governor/Instance.hpp"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Cache/PlayerAi/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerAi/EventStream/EventEntryVector.hpp"
#include "GameCore/DroughtID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/StormID.hpp"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "au/GameCore/Cache/ContainerOperations.cpp.h"

// XP2 emits the cache records' implicit constructors and assignments
// through these container operations.
using StormList = eastl::vector<GameCore::StormID>;
using DroughtList = eastl::vector<GameCore::DroughtID>;
using GossipList = eastl::list<GameCore::Cache::Game::Gossip::OccurenceString>;
using GovernorList = eastl::vector<GameCore::Cache::Governor::Instance>;
using PlayerAiEntry = GameCore::Cache::PlayerAi::EventStream::Entry;
using EmergencyInfo = GameCore::Cache::Emergency::Manager::EmergencyInfoCache;

// Linux XP2 RVA 0x2730190
template StormList& StormList::operator=(const StormList&);

// Linux XP2 RVA 0x2730280
template DroughtList& DroughtList::operator=(const DroughtList&);

// Linux XP2 RVA 0x27569e0
template void GossipList::clear();

// Linux XP2 RVA 0x2757120
template GossipList::iterator GossipList::insert(GossipList::const_iterator, const GossipList::value_type&);

// Linux XP2 RVA 0x27d8080
template void GovernorList::push_back(const GovernorList::value_type&);

// Linux XP2 RVA 0x2706ed0
template void GameCore::Cache::EventStreamPolicy::FreeNode(
    GameCore::Cache::AiGrandStrategic::EventStream::EventEntryVector&, unsigned);

// Linux XP2 RVA 0x27c6e10
template void GameCore::Cache::EventStreamPolicy::FreeNode(
    GameCore::Cache::PlayerAi::EventStream::EventEntryVector&, unsigned);

// Linux XP2 RVA 0x27c6d10
template GameCore::Cache::BlockAllocatorEventStreamNodePolicy<PlayerAiEntry>::BlockAllocatorEventStreamNodePolicy(
    const PlayerAiEntry&);

// Linux XP2 RVA 0x272e820
template void ::Types::Vector<EmergencyInfo, ::Types::LinearAlloc::Default<1, 0>>::resize(size_t);

#ifdef _MSC_VER
// Windows event handlers call FreeNode across translation units.
// Instantiate it with the same entry types and block sizes as the managers.
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/Entry.hpp"
#include "GameCore/Cache/CityBuildings/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/District/EventStream/Entry.hpp"
#include "GameCore/Cache/District/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/Emergency/EventStream/EventInstanceEntryVector.hpp"
#include "GameCore/Cache/Emergency/EventStream/EventManagerEntryVector.hpp"
#include "GameCore/Cache/Emergency/EventStream/InstanceEntry.hpp"
#include "GameCore/Cache/Emergency/EventStream/ManagerEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/CarbonSequesteredEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/ClimateEventEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/DroughtEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/EventCarbonSequesteredEntryVector.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/EventClimateEventVector.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/EventDroughtEntryVector.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/EventOneOffEntryVector.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/EventResourceConsumedEntryVector.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/EventStormEntryVector.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/OneOffEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/ResourceConsumedEntry.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/StormEntry.hpp"
#include "GameCore/Cache/Game/EventStream/GameEntry.hpp"
#include "GameCore/Cache/Game/EventStream/GameEventEntryVector.hpp"
#include "GameCore/Cache/Game/EventStream/GamePauseEntry.hpp"
#include "GameCore/Cache/Game/EventStream/GamePauseEventEntryVector.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/FalloutEntry.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/FalloutEventEntryVector.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/ReactorEntry.hpp"
#include "GameCore/Cache/Game/Fallout/EventStream/ReactorEventEntryVector.hpp"
#include "GameCore/Cache/GameEras/EventStream/Entry.hpp"
#include "GameCore/Cache/GameEras/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/GameGreatPeople/EventStream/Entry.hpp"
#include "GameCore/Cache/GameGreatPeople/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/MomentEntry.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/MomentEventEntryVector.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/RebuildEntry.hpp"
#include "GameCore/Cache/GameHistoryManager/EventStream/RebuildEventEntryVector.hpp"
#include "GameCore/Cache/GameNationalParks/EventStream/Entry.hpp"
#include "GameCore/Cache/GameNationalParks/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/GameReligion/EventStream/Entry.hpp"
#include "GameCore/Cache/GameReligion/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/GameVictory/EventStream/Entry.hpp"
#include "GameCore/Cache/GameVictory/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/Map/EventStream/EventPlotAppealEntryVector.hpp"
#include "GameCore/Cache/Map/EventStream/EventPlotEntryVector.hpp"
#include "GameCore/Cache/Map/EventStream/EventPlotPropertiesEntryVector.hpp"
#include "GameCore/Cache/Map/EventStream/EventVisibilityEntryVector.hpp"
#include "GameCore/Cache/Map/EventStream/PlotAppealEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotEntry.hpp"
#include "GameCore/Cache/Map/EventStream/PlotPropertiesEntry.hpp"
#include "GameCore/Cache/Map/EventStream/VisibilityEntry.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/CoastalLowLandEntry.hpp"
#include "GameCore/Cache/Map/Terrain/EventStream/EventCoastalLowLandEntryVector.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/Entry.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/Player/EventStream/EventPlayerEntryVector.hpp"
#include "GameCore/Cache/Player/EventStream/EventPlayerInitializationEntryVector.hpp"
#include "GameCore/Cache/Player/EventStream/EventPlayerManagerEntryVector.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerInitializationEntry.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerManagerEntry.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerImprovements/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerInfluence/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerInfluenceMap/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerReligion/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerStats/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTrade/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerWMDs/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/Unit/EventStream/Entry.hpp"
#include "GameCore/Cache/Unit/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/EventEntryVector.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/EventEntryVector.hpp"

namespace GameCore::Cache {
template void EventStreamPolicy::FreeNode(CityBuildQueue::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(CityBuildings::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(CityCitizens::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(District::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Emergency::EventStream::EventInstanceEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Emergency::EventStream::EventManagerEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventCarbonSequesteredEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventClimateEventVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventDroughtEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventOneOffEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventResourceConsumedEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Climate::EventStream::EventStormEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::EventStream::GameEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::EventStream::GamePauseEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Fallout::EventStream::FalloutEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Game::Fallout::EventStream::ReactorEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameEras::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameGreatPeople::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameHistoryManager::EventStream::MomentEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameHistoryManager::EventStream::RebuildEventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameNationalParks::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameReligion::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(GameVictory::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventPlotAppealEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventPlotEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventPlotPropertiesEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::EventStream::EventVisibilityEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Map::Terrain::EventStream::EventCoastalLowLandEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(ObjectPairing::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Player::EventStream::EventPlayerEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Player::EventStream::EventPlayerInitializationEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Player::EventStream::EventPlayerManagerEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerCulture::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerDiplomacy::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerGovernors::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerGreatPeoplePoints::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerImprovements::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerInfluence::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerInfluenceMap::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerReligion::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerResources::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerStats::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerTechs::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerTrade::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(PlayerWMDs::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(Unit::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitAbility::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitArchaeology::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitExperience::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitGreatPerson::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitRockBand::EventStream::EventEntryVector&, unsigned);
template void EventStreamPolicy::FreeNode(UnitTrade::EventStream::EventEntryVector&, unsigned);

} // namespace GameCore::Cache
#endif

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/EventStreamPolicy.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.parts/EventInstanceEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.parts/EventManagerEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventCarbonSequesteredEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventClimateEventVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventDroughtEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventOneOffEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventResourceConsumedEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Climate_EventStream.parts/EventStormEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.parts/GameEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.parts/GamePauseEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.parts/FalloutEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.parts/ReactorEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.parts/MomentEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.parts/RebuildEventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_NationalParks_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_VictoryManager_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventPlotAppealEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventPlotEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventPlotPropertiesEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.parts/EventVisibilityEntryVector.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_EventStream.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_EventStream.h"
#include "Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Terrain_EventStream.parts/EventCoastalLowLandEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.parts/EventPlayerEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.parts/EventPlayerInitializationEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.parts/EventPlayerManagerEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Governors_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Improvements_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Influence_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_InfluenceMap_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Religion_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Resources_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Stats_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Trade_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_WMDs_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.parts/EventEntryVector.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.parts/EventEntryVector.hpp"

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

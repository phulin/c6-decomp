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

// Linux XP2 RVA 0x27d9a10
template GovernorList& GovernorList::operator=(GovernorList&&);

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
template void Types::Vector<EmergencyInfo, Types::LinearAlloc::Default<1, 0>>::resize(size_t);

#include "auto/GameCore/Cache/System/EventStream/EntryStatus.inl"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "Platform/Functions.hpp"
#include "GameCore/Cache/PlayerAi/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "GameCore/Cache/PlayerAi/EventStream/Manager.hpp"
#include "au/GameCore/Cache/PlayerAi/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerAi::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 3456> ms_aEventInstances;

// Linux XP2 RVA 0x27c6700
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerAi::EventStream

namespace GameCore::Cache::PlayerAi::EventStream {

// Linux XP2 RVA 0x27c6720
const char * Manager::GetName() const {
    return "AI_Player";
}

} // namespace GameCore::Cache::PlayerAi::EventStream

namespace GameCore::Cache::PlayerAi::EventStream {

// Linux XP2 RVA 0x27c6730
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xacfea49a;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27c66a0
void Manager::Initialize() {
    GameCore::Cache::Dispatcher::Register(new (Platform::GetMemBlockType(), "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.cpp", 35, 51, 0) GameCore::Cache::PlayerAi::EventStream::Manager());
    GameCore::Cache::Dispatcher::RegisterEntryType("PLAYER_AI");
}

} // namespace GameCore::Cache::PlayerAi::EventStream

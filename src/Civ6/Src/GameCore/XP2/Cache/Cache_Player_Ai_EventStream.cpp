#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerAi::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerAi::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerAi::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerAi::EventStream

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Ai_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"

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

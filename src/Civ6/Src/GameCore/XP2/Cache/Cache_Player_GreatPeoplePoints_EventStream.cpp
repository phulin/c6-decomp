#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152>;

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream { class Entry; }

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>;

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db030
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Cache\Cache_Player_GreatPeoplePoints_EventStream.cpp)", "XP2/Cache/Cache_Player_GreatPeoplePoints_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_GREATPEOPLEPOINTS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27db150
const char * Manager::GetName() const {
    return "PlayerGreatPeoplePoints";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1152> ms_aEventInstances;

// Linux XP2 RVA 0x27db0d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x27db290
void Manager::OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xd8e21d4e) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27db0f0
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::GreatPeoplePoints::Fill(&pkPlayer->GetGreatPeoplePoints(), &value.data.m_kVariants, true);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x27db160
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xd8e21d4e;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27db280
void Manager::OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishGreatPeoplePointsCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27db200
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditGreatPeoplePoints().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27db260
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry>, 1152> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27db2b0
void Manager::PublishGreatPeoplePointsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), ::GameCore::Cache::FullCopy);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xd8e21d4e, add));
}

// Linux XP2 RVA 0x27db080
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x884c48ce, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnGreatPeoplePointsChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Manager::OnPlayerGreatPeoplePointsCacheUpdate));
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

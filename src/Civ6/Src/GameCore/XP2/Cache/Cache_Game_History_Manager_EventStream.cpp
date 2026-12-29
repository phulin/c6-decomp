#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream { class MomentEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameHistoryManager::EventStream {

using MomentEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream { class RebuildEntry; }

namespace GameCore::Cache::GameHistoryManager::EventStream {

using RebuildEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>;

} // namespace GameCore::Cache::GameHistoryManager::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_History_Manager_EventStream.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275f9b0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_History_Manager_EventStream.cpp"),
        35, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HISTORY_REBUILD");
    Dispatcher::RegisterEntryType("GAME_HISTORY_MOMENT");
    RegisterEvents();
}

// Linux XP2 RVA 0x275fa90
const char * Manager::GetName() const {
    return "GameHistoryManager";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<RebuildEntry>, 768> ms_aRebuildEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<MomentEntry>, 1536> ms_aMomentEventInstances;

// Linux XP2 RVA 0x275fa60
void Manager::Uninitialize() {
    ms_aRebuildEventInstances.destroy();
    ms_aMomentEventInstances.destroy();
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275fbc0
uint Manager::Add(GameCore::Cache::GameHistoryManager::EventStream::Type eType, const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    if (eType != static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096)) {
        if (eType == static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1274143871)) {
            const auto alloc = ms_aRebuildEventInstances.Alloc();
            GameCore::Cache::Game::History::Manager::Fill(&GameCore::Game::History::Manager::Get(), ms_aRebuildEventInstances[static_cast<unsigned int>(alloc)].data.m_kValues, true);
            return static_cast<uint>(alloc);
        }
        return 0xffffffff;
    }
    const auto alloc2 = ms_aMomentEventInstances.Alloc();
    GameCore::Cache::Game::History::Manager::Fill(&GameCore::Game::History::Manager::Get(), ms_aMomentEventInstances[static_cast<unsigned int>(alloc2)].data.m_kValues, true);
    return static_cast<uint>(alloc2);
}

// Linux XP2 RVA 0x275faa0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xb40e1b81;
    kList.back().m_uiAllocated = ms_aRebuildEventInstances.size();
    kList.back().m_uiReserved = ms_aRebuildEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aRebuildEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aRebuildEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xa5fda3e0;
    kList.back().m_uiAllocated = ms_aMomentEventInstances.size();
    kList.back().m_uiReserved = ms_aMomentEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aMomentEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aMomentEventInstances.max_allocated();
}

// Linux XP2 RVA 0x275fdb0
void Manager::OnGameHistoryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xb40e1b81 || kEvent.kStreamID.hType == 0xa5fda3e0) Process(static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x275fd50
void Manager::OnGameHistoryMomentRecorded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096), GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xa5fda3e0, add));
    }
}

// Linux XP2 RVA 0x275fc50
void Manager::Process(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096)) {
        if (eType == static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1274143871) && ms_aRebuildEventInstances.is_element_valid(uiID)) {
            auto& value = ms_aRebuildEventInstances[uiID];
            auto& historyManager = GameCore::Cache::Context::EditGame().EditHistoryManager();
            historyManager.Update(value.data.m_kValues);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aMomentEventInstances.is_element_valid(uiID)) {
        auto& value2 = ms_aMomentEventInstances[uiID];
        auto& historyManager2 = GameCore::Cache::Context::EditGame().EditHistoryManager();
        historyManager2.Update(value2.data.m_kValues);
        Destroy(eType, uiID);
    }
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275fd00
void Manager::Destroy(GameCore::Cache::GameHistoryManager::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1510104096)) {
        if (eType == static_cast<GameCore::Cache::GameHistoryManager::EventStream::Type>(-1274143871)) {
            GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::RebuildEntry>, 768> >(ms_aRebuildEventInstances, uiID);
            return;
        }
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHistoryManager::EventStream::MomentEntry>, 1536> >(ms_aMomentEventInstances, uiID);
}

// Linux XP2 RVA 0x275fa10
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x4710f1a4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryMomentRecorded), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameHistoryManager::EventStream::Manager::OnGameHistoryCacheUpdate));
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

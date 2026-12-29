#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Emergency::EventStream { class ManagerEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Emergency::EventStream {

using ManagerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>;

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream { class InstanceEntry; }

namespace GameCore::Cache::Emergency::EventStream {

using InstanceEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>;

} // namespace GameCore::Cache::Emergency::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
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
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728870
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Emergency_EventStream.cpp"),
        36, 51, 0) Manager);
    Dispatcher::RegisterEntryType("EMERGENCY_INSTANCE");
    Dispatcher::RegisterEntryType("EMERGENCY_MANAGER");
    RegisterEvents();
}

// Linux XP2 RVA 0x2728b90
const char * Manager::GetName() const {
    return "Emergency";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<InstanceEntry>, 384> ms_aInstanceEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<ManagerEntry>, 1024> ms_aManagerEventInstances;

// Linux XP2 RVA 0x2728b60
void Manager::Uninitialize() {
    ms_aInstanceEventInstances.destroy();
    ms_aManagerEventInstances.destroy();
}

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728cf0
uint Manager::AddManager(bool bChildObjects) {
    GameCore::Cache::Emergency::EventStream::ManagerEntry managerEntry;
    GameCore::Cache::Emergency::Manager::Fill(&GameCore::Emergency::Manager::Get(), managerEntry.m_kVariants, true);
    return static_cast<uint>(ms_aManagerEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>(managerEntry)));
}

// Linux XP2 RVA 0x2728ba0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xe0b62ccb;
    kList.back().m_uiAllocated = ms_aInstanceEventInstances.size();
    kList.back().m_uiReserved = ms_aInstanceEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aInstanceEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aInstanceEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x14a2329c;
    kList.back().m_uiAllocated = ms_aManagerEventInstances.size();
    kList.back().m_uiReserved = ms_aManagerEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aManagerEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aManagerEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2728e70
void Manager::OnEmergencyAvailableParticipant(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728eb0
void Manager::OnEmergencyPlayerScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e50
void Manager::OnEmergencyAvailable(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e90
void Manager::OnEmergencyComplete(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728ea0
void Manager::OnEmergencyRejected(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e80
void Manager::OnEmergencyStarted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x2728e60
void Manager::OnEmergencyCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Emergency::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

// Linux XP2 RVA 0x2728d70
void Manager::Process(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Emergency::EventStream::Type>(346174108)) {
        if (eType == static_cast<GameCore::Cache::Emergency::EventStream::Type>(-524931893) && ms_aInstanceEventInstances.is_element_valid(uiID)) {
            ms_aInstanceEventInstances[uiID];
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aManagerEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aManagerEventInstances[uiID];
        auto& emergencyManager = GameCore::Cache::Game::EditInstance().EditEmergencyManager();
        emergencyManager.Update(value.data, true);
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x27288d0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x219c09b6, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd177b16e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailableParticipant), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x5a1081ff, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyStarted), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe0e14d36, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyComplete), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x697de853, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyComplete), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x20dcc110, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyRejected), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6a1f04b8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyPlayerScoreChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xdabc2341, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x43b572fb, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x34b2426d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x11c07b90, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyAvailable), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Emergency::EventStream::Manager::OnEmergencyCacheUpdate));
}

} // namespace GameCore::Cache::Emergency::EventStream

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728e00
void Manager::Destroy(GameCore::Cache::Emergency::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Emergency::EventStream::Type>(346174108)) {
        if (eType == static_cast<GameCore::Cache::Emergency::EventStream::Type>(-524931893)) {
            GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::InstanceEntry>, 384> >(ms_aInstanceEventInstances, uiID);
            return;
        }
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Emergency::EventStream::ManagerEntry>, 1024> >(ms_aManagerEventInstances, uiID);
}

// Linux XP2 RVA 0x2728ed0
void Manager::PublishManagerCacheUpdate(uint hEvent) {
    const auto addManager = AddManager(false);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x14a2329c, addManager));
}

} // namespace GameCore::Cache::Emergency::EventStream

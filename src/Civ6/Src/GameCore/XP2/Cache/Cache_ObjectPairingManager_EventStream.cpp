#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::ObjectPairing::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>;

} // namespace GameCore::Cache::ObjectPairing::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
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
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::ObjectPairing::EventStream {

// Linux XP2 RVA 0x27c4bc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_ObjectPairingManager_EventStream.cpp"),
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("OBJECT_PAIRING");
    RegisterEvents();
}

// Linux XP2 RVA 0x27c4c80
const char * Manager::GetName() const {
    return "ObjectPairing";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 640> ms_aEventInstances;

// Linux XP2 RVA 0x27c4c60
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::ObjectPairing::EventStream

namespace GameCore::Cache::ObjectPairing::EventStream {

// Linux XP2 RVA 0x27c4ed0
void Manager::OnCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x65f98bc8) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::ObjectPairing::EventStream

namespace GameCore::Cache::ObjectPairing::EventStream {

// Linux XP2 RVA 0x27c4d30
uint Manager::Add(uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild) {
    GameCore::Cache::ObjectPairing::EventStream::Entry entry;
    entry.eType = eType;
    entry.m_kParent = kParent;
    entry.m_kChild = kChild;
    return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>(entry)));
}

// Linux XP2 RVA 0x27c4c90
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x65f98bc8;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27c4e20
void Manager::OnObjectPairingEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    GameCore::Player::ComponentID componentID;
    GameCore::Player::ComponentID componentID2;
    if (pkEventData->iData1 != 70) {
        if (pkEventData->iData1 != 3) {
            if (pkEventData->iData1 == 1) {
                componentID = pkEventData->kUnit1;
                if (pkEventData->iData2 != 3) {
                    if (pkEventData->iData2 == 1) componentID2 = pkEventData->kUnit2;
                } else {
                    componentID2 = pkEventData->kDistrict1;
                }
            }
        } else {
            componentID = pkEventData->kDistrict1;
            if (pkEventData->iData2 != 3) {
                if (pkEventData->iData2 == 1) componentID2 = pkEventData->kUnit1;
            } else {
                componentID2 = pkEventData->kDistrict2;
            }
        }
    } else {
        componentID = pkEventData->kComponentID1;
        if (pkEventData->iData2 != 3) {
            if (pkEventData->iData2 == 1) componentID2 = pkEventData->kUnit1;
        } else {
            componentID2 = pkEventData->kDistrict2;
        }
    }
    Publish(hEvent, pkEventData->hSubType, componentID, componentID2);
}

// Linux XP2 RVA 0x27c4da0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& objectPairingManager = GameCore::Cache::Context::EditGame().EditObjectPairingManager();
        objectPairingManager.Update(value.data, true);
        Destroy(uiID);
    }
}

} // namespace GameCore::Cache::ObjectPairing::EventStream

namespace GameCore::Cache::ObjectPairing::EventStream {

// Linux XP2 RVA 0x27c4e00
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::ObjectPairing::EventStream::Entry>, 640> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27c4ef0
void Manager::Publish(uint hEvent, uint eType, const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild) {
    if (kChild.IsValid()) {
        const auto add = Add(eType, kParent, kChild);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x65f98bc8, add));
        }
    }
}

// Linux XP2 RVA 0x27c4c10
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x65f98bc8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::ObjectPairing::EventStream::Manager::OnObjectPairingEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::ObjectPairing::EventStream::Manager::OnCacheUpdate));
}

} // namespace GameCore::Cache::ObjectPairing::EventStream

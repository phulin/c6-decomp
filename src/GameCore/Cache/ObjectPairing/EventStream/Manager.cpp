#include "GameCore/Player/ComponentIDAssignment.inl"
#include "auto/GameCore/Player/ComponentID.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "au/GameCore/Cache/ObjectPairing/EventStream/Manager.cpp.h"

namespace GameCore::Cache::ObjectPairing::EventStream {

// Linux XP2 RVA 0x27c4bc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager_EventStream.cpp",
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

} // namespace GameCore::Cache::ObjectPairing::EventStream

namespace GameCore::Cache::ObjectPairing::EventStream {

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

} // namespace GameCore::Cache::ObjectPairing::EventStream

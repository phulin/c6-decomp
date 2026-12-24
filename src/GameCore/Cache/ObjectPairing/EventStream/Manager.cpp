#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/ObjectPairing/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"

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

} // namespace GameCore::Cache::ObjectPairing::EventStream

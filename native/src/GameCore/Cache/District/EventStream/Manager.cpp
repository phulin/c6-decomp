#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/District/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2725cc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.cpp",
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("DISTRICT");
    RegisterEvents();
}

// Linux XP2 RVA 0x2725ee0
const char * Manager::GetName() const {
    return "District";
}

} // namespace GameCore::Cache::District::EventStream

#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Emergency/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728870
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Emergency_EventStream.cpp",
        36, 51, 0) Manager);
    Dispatcher::RegisterEntryType("EMERGENCY_INSTANCE");
    Dispatcher::RegisterEntryType("EMERGENCY_MANAGER");
    RegisterEvents();
}

// Linux XP2 RVA 0x2728b90
const char * Manager::GetName() const {
    return "Emergency";
}

} // namespace GameCore::Cache::Emergency::EventStream

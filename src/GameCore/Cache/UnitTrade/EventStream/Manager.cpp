#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Cache::UnitTrade::EventStream {

// Linux XP2 RVA 0x2809d00
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_TRADE");
    RegisterEvents();
}

// Linux XP2 RVA 0x2809dc0
const char * Manager::GetName() const {
    return "UnitTrade";
}

} // namespace GameCore::Cache::UnitTrade::EventStream

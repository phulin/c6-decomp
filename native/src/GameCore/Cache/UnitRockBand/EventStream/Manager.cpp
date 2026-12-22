#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Cache::UnitRockBand::EventStream {

// Linux XP2 RVA 0x28081c0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_ROCKBAND");
    RegisterEvents();
}

// Linux XP2 RVA 0x28082f0
const char * Manager::GetName() const {
    return "UnitRockBand";
}

} // namespace GameCore::Cache::UnitRockBand::EventStream

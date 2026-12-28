#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Entry.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "au/GameCore/Cache/CityCitizens/EventStream/Manager.cpp.h"

namespace GameCore::Cache::CityCitizens::EventStream {

// Linux XP2 RVA 0x2710770
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.cpp",
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("CITY_CITIZENS");
    RegisterEvents();
}

// Linux XP2 RVA 0x2710870
const char * Manager::GetName() const {
    return "CityCitizens";
}

// Linux XP2 RVA 0x2710a90
void Manager::PublishUpdate(unsigned int hEvent, const GameCore::Player::ComponentID & kID) {
    const auto * pkCity = GameCore::City::CManager::GetCity(kID);
    if (pkCity) {
        const auto id = Add(pkCity, false);
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
            hEvent, GameCore::Events::CacheEventStreamID(0x878f03af, id));
    }
}

} // namespace GameCore::Cache::CityCitizens::EventStream

namespace GameCore::Cache::CityCitizens::EventStream {

// Linux XP2 RVA 0x2710a70
void Manager::OnCityCitizensCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x878f03af) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::CityCitizens::EventStream

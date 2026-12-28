#include "auto/GameCore/Events/CacheEventStreamID.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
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
        const auto id = Add(pkCity, C6_CACHE_FULL);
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

namespace GameCore::Cache::CityCitizens::EventStream {

// Linux XP2 RVA 0x2710a10
void Manager::OnFocusChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::City::CManager::GetCity(pkEventData->kCity1), C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x878f03af, add));
}

// Linux XP2 RVA 0x27107c0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xe808a01e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnFocusChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnCityCitizensCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x67001fe1, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnFocusChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityCitizens::EventStream::Manager::OnCityCitizensCacheUpdate));
}

} // namespace GameCore::Cache::CityCitizens::EventStream

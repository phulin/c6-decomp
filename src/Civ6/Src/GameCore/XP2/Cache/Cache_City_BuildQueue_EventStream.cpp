#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Cache/CityBuildQueue/EventStream/Manager.cpp.h"

namespace GameCore::Cache::CityBuildQueue::EventStream {

// Linux XP2 RVA 0x270c160
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_BuildQueue_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("CITY_BUILDQUEUE");
    RegisterEvents();
}

// Linux XP2 RVA 0x270c2d0
const char * Manager::GetName() const {
    return "CityBuildQueue";
}

// Linux XP2 RVA 0x270c4a0
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    const auto * city = GameCore::City::CManager::GetCity(kID);
    if (city) {
        const auto id = Add(city, C6_CACHE_FULL);
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
            hEvent, GameCore::Events::CacheEventStreamID(0x5253e6ee, id));
    }
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream

namespace GameCore::Cache::CityBuildQueue::EventStream {

// Linux XP2 RVA 0x270c480
void Manager::OnCityBuildQueueCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x5253e6ee) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream

namespace GameCore::Cache::CityBuildQueue::EventStream {

// Linux XP2 RVA 0x270c470
void Manager::OnBuildQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kCity1);
}

// Linux XP2 RVA 0x270c1b0
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x2842ce14, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnBuildQueueChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnCityBuildQueueCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x4d2a6519, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnBuildQueueChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnCityBuildQueueCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3182bc8e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnBuildQueueChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnCityBuildQueueCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x92492f56, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnBuildQueueChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::CityBuildQueue::EventStream::Manager::OnCityBuildQueueCacheUpdate));
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream

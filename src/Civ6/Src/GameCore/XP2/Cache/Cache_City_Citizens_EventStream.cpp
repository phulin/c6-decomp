#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Cache/CityCitizens/EventStream/Manager.cpp.h"

namespace GameCore::Cache::CityCitizens::EventStream {

// Linux XP2 RVA 0x2710770
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_City_Citizens_EventStream.cpp"),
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

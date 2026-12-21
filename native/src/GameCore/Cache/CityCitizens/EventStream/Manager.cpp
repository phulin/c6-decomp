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

namespace GameCore::Cache::CityCitizens::EventStream {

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

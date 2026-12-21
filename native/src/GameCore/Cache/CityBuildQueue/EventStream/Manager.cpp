#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

// Linux XP2 RVA 0x270c2d0
const char * Manager::GetName() const {
    return "CityBuildQueue";
}

// Linux XP2 RVA 0x270c4a0
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    const auto * city = GameCore::City::CManager::GetCity(kID);
    if (city) {
        const auto id = Add(city, false);
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
            hEvent, GameCore::Events::CacheEventStreamID(0x5253e6ee, id));
    }
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream

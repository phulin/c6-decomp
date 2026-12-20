#include "GameCore/Cache/GameHeroesManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

// Linux XP2 RVA 0x275c3d0
const char * Manager::GetName() const {
    return "GameHeroesManager";
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream

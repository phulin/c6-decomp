#include "GameCore/Cache/Game/Climate/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

// Linux XP2 RVA 0x273ce80
const char * Manager::GetName() const {
    return "GameClimate";
}

} // namespace GameCore::Cache::Game::Climate::EventStream

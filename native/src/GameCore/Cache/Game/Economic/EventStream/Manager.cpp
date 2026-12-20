#include "GameCore/Cache/Game/Economic/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::Game::Economic::EventStream {

// Linux XP2 RVA 0x2748920
const char * Manager::GetName() const {
    return "EconomicManager";
}

} // namespace GameCore::Cache::Game::Economic::EventStream

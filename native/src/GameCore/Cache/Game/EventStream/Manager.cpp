#include "GameCore/Cache/Game/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::Game::EventStream {

// Linux XP2 RVA 0x274efd0
const char * Manager::GetName() const {
    return "Game";
}

} // namespace GameCore::Cache::Game::EventStream

#include "GameCore/Cache/PlayerResources/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerResources::EventStream {

// Linux XP2 RVA 0x27e8b20
const char * Manager::GetName() const {
    return "PlayerResources";
}

} // namespace GameCore::Cache::PlayerResources::EventStream

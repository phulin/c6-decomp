#include "GameCore/Cache/PlayerWMDs/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream {

// Linux XP2 RVA 0x27f6440
const char * Manager::GetName() const {
    return "PlayerWMDs";
}

} // namespace GameCore::Cache::PlayerWMDs::EventStream

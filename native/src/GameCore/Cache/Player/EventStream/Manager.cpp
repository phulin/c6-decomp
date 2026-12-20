#include "GameCore/Cache/Player/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2370
const char * Manager::GetName() const {
    return "Player";
}

} // namespace GameCore::Cache::Player::EventStream

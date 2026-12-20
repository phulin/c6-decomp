#include "GameCore/Cache/PlayerTrade/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerTrade::EventStream {

// Linux XP2 RVA 0x27ef1f0
const char * Manager::GetName() const {
    return "PlayerTrade";
}

} // namespace GameCore::Cache::PlayerTrade::EventStream

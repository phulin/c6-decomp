#include "GameCore/Cache/PlayerStats/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerStats::EventStream {

// Linux XP2 RVA 0x27eaaa0
const char * Manager::GetName() const {
    return "PlayerStats";
}

} // namespace GameCore::Cache::PlayerStats::EventStream

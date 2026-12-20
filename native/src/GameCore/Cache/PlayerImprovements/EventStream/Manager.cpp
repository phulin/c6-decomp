#include "GameCore/Cache/PlayerImprovements/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream {

// Linux XP2 RVA 0x27dcbf0
const char * Manager::GetName() const {
    return "PlayerImprovements";
}

} // namespace GameCore::Cache::PlayerImprovements::EventStream

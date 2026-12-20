#include "GameCore/Cache/PlayerInfluenceMap/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

// Linux XP2 RVA 0x27deaa0
const char * Manager::GetName() const {
    return "PlayerInfluenceMap";
}

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

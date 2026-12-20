#include "GameCore/Cache/PlayerInfluence/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerInfluence::EventStream {

// Linux XP2 RVA 0x27e0630
const char * Manager::GetName() const {
    return "PlayerInfluence";
}

} // namespace GameCore::Cache::PlayerInfluence::EventStream

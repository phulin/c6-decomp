#include "GameCore/Cache/PlayerDiplomacy/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerDiplomacy::EventStream {

// Linux XP2 RVA 0x27cf6f0
const char * Manager::GetName() const {
    return "PlayerDiplomacy";
}

} // namespace GameCore::Cache::PlayerDiplomacy::EventStream

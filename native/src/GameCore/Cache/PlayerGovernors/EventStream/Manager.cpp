#include "GameCore/Cache/PlayerGovernors/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream {

// Linux XP2 RVA 0x27d9050
const char * Manager::GetName() const {
    return "PlayerGovernors";
}

} // namespace GameCore::Cache::PlayerGovernors::EventStream

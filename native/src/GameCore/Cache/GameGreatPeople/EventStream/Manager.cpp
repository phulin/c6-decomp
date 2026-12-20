#include "GameCore/Cache/GameGreatPeople/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream {

// Linux XP2 RVA 0x27591f0
const char * Manager::GetName() const {
    return "GameGreatPeople";
}

} // namespace GameCore::Cache::GameGreatPeople::EventStream

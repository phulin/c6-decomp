#include "GameCore/Cache/GameNationalParks/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream {

// Linux XP2 RVA 0x2765420
const char * Manager::GetName() const {
    return "GameNationalParks";
}

} // namespace GameCore::Cache::GameNationalParks::EventStream

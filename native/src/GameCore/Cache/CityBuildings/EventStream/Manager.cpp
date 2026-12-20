#include "GameCore/Cache/CityBuildings/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::CityBuildings::EventStream {

// Linux XP2 RVA 0x270e750
const char * Manager::GetName() const {
    return "CityBuildings";
}

} // namespace GameCore::Cache::CityBuildings::EventStream

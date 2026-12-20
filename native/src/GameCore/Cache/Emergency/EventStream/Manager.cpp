#include "GameCore/Cache/Emergency/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::Emergency::EventStream {

// Linux XP2 RVA 0x2728b90
const char * Manager::GetName() const {
    return "Emergency";
}

} // namespace GameCore::Cache::Emergency::EventStream

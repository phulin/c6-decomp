#include "GameCore/Cache/District/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2725ee0
const char * Manager::GetName() const {
    return "District";
}

} // namespace GameCore::Cache::District::EventStream

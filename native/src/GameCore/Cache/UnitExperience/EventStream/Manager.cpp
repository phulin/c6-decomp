#include "GameCore/Cache/UnitExperience/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Cache::UnitExperience::EventStream {

// Linux XP2 RVA 0x2801810
const char * Manager::GetName() const {
    return "UnitExperience";
}

} // namespace GameCore::Cache::UnitExperience::EventStream

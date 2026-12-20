#include "GameCore/Cache/UnitArchaeology/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Cache::UnitArchaeology::EventStream {

// Linux XP2 RVA 0x27fcf50
const char * Manager::GetName() const {
    return "UnitArchaeology";
}

} // namespace GameCore::Cache::UnitArchaeology::EventStream

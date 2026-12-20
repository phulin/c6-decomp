#include "GameCore/Cache/UnitAbility/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Cache::UnitAbility::EventStream {

// Linux XP2 RVA 0x27fb380
const char * Manager::GetName() const {
    return "UnitAbility";
}

} // namespace GameCore::Cache::UnitAbility::EventStream

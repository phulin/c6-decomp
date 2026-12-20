#include "GameCore/Cache/UnitGreatPerson/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::Cache::UnitGreatPerson::EventStream {

// Linux XP2 RVA 0x2803620
const char * Manager::GetName() const {
    return "UnitGreatPerson";
}

} // namespace GameCore::Cache::UnitGreatPerson::EventStream

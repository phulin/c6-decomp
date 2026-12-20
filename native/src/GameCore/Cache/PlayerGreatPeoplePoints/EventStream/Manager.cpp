#include "GameCore/Cache/PlayerGreatPeoplePoints/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

// Linux XP2 RVA 0x27db150
const char * Manager::GetName() const {
    return "PlayerGreatPeoplePoints";
}

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

#include "GameCore/Cache/ObjectPairing/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Cache::ObjectPairing::EventStream {

// Linux XP2 RVA 0x27c4c80
const char * Manager::GetName() const {
    return "ObjectPairing";
}

} // namespace GameCore::Cache::ObjectPairing::EventStream

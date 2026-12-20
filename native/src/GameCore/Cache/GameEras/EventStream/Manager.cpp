#include "GameCore/Cache/GameEras/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameEras::EventStream {

// Linux XP2 RVA 0x274d2b0
const char * Manager::GetName() const {
    return "GameEras";
}

} // namespace GameCore::Cache::GameEras::EventStream

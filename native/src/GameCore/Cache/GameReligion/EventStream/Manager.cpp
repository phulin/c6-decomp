#include "GameCore/Cache/GameReligion/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x2768610
const char * Manager::GetName() const {
    return "GameReligion";
}

} // namespace GameCore::Cache::GameReligion::EventStream

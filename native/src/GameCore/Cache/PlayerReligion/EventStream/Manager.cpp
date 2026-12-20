#include "GameCore/Cache/PlayerReligion/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerReligion::EventStream {

// Linux XP2 RVA 0x27e6140
const char * Manager::GetName() const {
    return "PlayerReligion";
}

} // namespace GameCore::Cache::PlayerReligion::EventStream

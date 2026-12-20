#include "GameCore/Cache/PlayerTechs/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed360
const char * Manager::GetName() const {
    return "PlayerTechs";
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

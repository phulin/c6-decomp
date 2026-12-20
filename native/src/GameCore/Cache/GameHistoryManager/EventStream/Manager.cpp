#include "GameCore/Cache/GameHistoryManager/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

// Linux XP2 RVA 0x275fa90
const char * Manager::GetName() const {
    return "GameHistoryManager";
}

} // namespace GameCore::Cache::GameHistoryManager::EventStream

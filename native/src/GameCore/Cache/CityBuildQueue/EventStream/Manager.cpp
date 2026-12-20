#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Entry.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Cache::CityBuildQueue::EventStream {

// Linux XP2 RVA 0x270c2d0
const char * Manager::GetName() const {
    return "CityBuildQueue";
}

} // namespace GameCore::Cache::CityBuildQueue::EventStream

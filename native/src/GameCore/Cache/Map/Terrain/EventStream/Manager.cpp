#include "GameCore/Cache/Map/Terrain/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::Cache::Map::Terrain::EventStream {

// Linux XP2 RVA 0x2815860
const char * Manager::GetName() const {
    return "PlayerDiplomacy";
}

} // namespace GameCore::Cache::Map::Terrain::EventStream

#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerCulture::EventStream {

// Linux XP2 RVA 0x27cc3f0
const char * Manager::GetName() const {
    return "PlayerCulture";
}

} // namespace GameCore::Cache::PlayerCulture::EventStream

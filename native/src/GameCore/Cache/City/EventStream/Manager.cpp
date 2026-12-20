#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

// Linux XP2 RVA 0x27169a0
void GameCore::Cache::City::EventStream::Manager::UnregisterEvents() {
}

namespace GameCore::Cache::City::EventStream {

// Linux XP2 RVA 0x27169b0
const char * Manager::GetName() const {
    return "City";
}

// Linux XP2 RVA 0x2716df0
void Manager::OnCityRemovedFromMap(uint event, const GameCore::Events::EventData1 * data, const ::Data::TypedVariantMap *) {
    PublishDestroy(event, data->kCity1);
}

} // namespace GameCore::Cache::City::EventStream

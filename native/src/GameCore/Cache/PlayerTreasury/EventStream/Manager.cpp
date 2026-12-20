#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::PlayerTreasury::EventStream {

// Linux XP2 RVA 0x27f10e0
void Manager::Initialize() {
    Dispatcher::Register(new Manager);
    Dispatcher::RegisterEntryType("PLAYER_TREASURY");
    RegisterEvents();
}

// Linux XP2 RVA 0x27f16d0
const char * Manager::GetName() const {
    return "PlayerTreasury";
}

// Linux XP2 RVA 0x27f1910
void Manager::OnPlayerTreasuryCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xcdf04e2f) Process(kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::PlayerTreasury::EventStream

namespace GameCore::Cache::PlayerTreasury::EventStream {

// Linux XP2 RVA 0x27f1980
void Manager::OnTreasuryChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (Reporting::Event::IsInBlock(0xe05ec908) || Reporting::Event::IsInBlock(0xd559f80d)) return;
    if (pkEventData->kCity1.IsValid()) PublishUpdate(hEvent, PlayerTypes{pkEventData->kCity1.GetPlayer()});
}

} // namespace GameCore::Cache::PlayerTreasury::EventStream

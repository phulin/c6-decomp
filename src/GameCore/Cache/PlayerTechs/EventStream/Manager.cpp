#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Events/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/FastDelegate1.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Manager.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Cache/PlayerTechs/EventStream/Manager.cpp.h"

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ecd90
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Cache/Cache_Player_Techs_EventStream.cpp",
        31, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER_TECHS");
    RegisterEvents();
}

// Linux XP2 RVA 0x27ed360
const char * Manager::GetName() const {
    return "PlayerTechs";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4736> ms_aEventInstances;

// Linux XP2 RVA 0x27ed340
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed530
void Manager::OnPlayerTechCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x3a22caec) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed580
void Manager::OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
        return;
    }
}

// Linux XP2 RVA 0x27ed5c0
void Manager::OnResearchYieldChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (!GameCore::Reporting::Event::IsInBlock(0xe05ec908)) {
        if (GameCore::Reporting::Event::IsInBlock(0xd559f80d)) return;
        PublishUpdate(hEvent, pkEventData->kCity1.GetPlayer());
        return;
    }
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

namespace GameCore::Cache::PlayerTechs::EventStream {

// Linux XP2 RVA 0x27ed610
void Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto player = pkEventData->kUnit1.GetPlayer();
    if (player == static_cast<GameCore::PlayerTypes>(-1)) {
        const auto player2 = pkEventData->kCity1.GetPlayer();
        if (player2 != static_cast<GameCore::PlayerTypes>(-1)) {
            PublishUpdate(hEvent, player2);
            return;
        }
        return;
    }
    PublishUpdate(hEvent, player);
}

// Linux XP2 RVA 0x27ed550
void Manager::OnResearchChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed520
void Manager::OnResearchYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed570
void Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27ed560
void Manager::OnResearchQueueChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

} // namespace GameCore::Cache::PlayerTechs::EventStream

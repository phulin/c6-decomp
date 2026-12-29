#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player::EventStream { class PlayerInitializationEntry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Player::EventStream {

using PlayerInitializationEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>;

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream { class PlayerManagerEntry; }

namespace GameCore::Cache::Player::EventStream {

using PlayerManagerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>;

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream { class PlayerEntry; }

namespace GameCore::Cache::Player::EventStream {

using PlayerEntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>;

} // namespace GameCore::Cache::Player::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Culture_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/EventData1.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d1e90
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Player_EventStream.cpp"),
        46, 51, 0) Manager);
    Dispatcher::RegisterEntryType("PLAYER");
    Dispatcher::RegisterEntryType("PLAYER_MANAGER");
    Dispatcher::RegisterEntryType("PLAYER_INITIALIZATION");
    RegisterEvents();
}

// Linux XP2 RVA 0x27d2370
const char * Manager::GetName() const {
    return "Player";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlayerEntry>, 2944> ms_aPlayerEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlayerManagerEntry>, 384> ms_aPlayerManagerEventInstances;
static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<PlayerInitializationEntry>, 384> ms_aPlayerInitializationEventInstances;

// Linux XP2 RVA 0x27d2330
void Manager::Uninitialize() {
    ms_aPlayerEventInstances.destroy();
    ms_aPlayerManagerEventInstances.destroy();
    ms_aPlayerInitializationEventInstances.destroy();
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2840
void Manager::OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    Process(static_cast<GameCore::Cache::Player::EventStream::Type>(kEvent.kStreamID.hType), kEvent.kStreamID.uiID);
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2850
void Manager::OnLocalPlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

// Linux XP2 RVA 0x27d2870
void Manager::OnLocalPlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

// Linux XP2 RVA 0x27d28b0
void Manager::OnLocalEndTurnBlockingChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, GameCore::Context::Globals::GetLocalPlayer());
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2520
uint Manager::Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects) {
    GameCore::Cache::Player::EventStream::PlayerEntry playerEntry;
    playerEntry.m_ePlayer = pkPlayer->GetID();
    GameCore::Cache::Player::Instance::Fill(pkPlayer, &playerEntry.m_kVariants, false);
    playerEntry.m_kProperties.Copy(pkPlayer->GetDynamicProperties(), nullptr, false);
    return static_cast<uint>(ms_aPlayerEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>(playerEntry)));
}

// Linux XP2 RVA 0x27d2770
void Manager::Destroy(GameCore::Cache::Player::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Player::EventStream::Type>(1987132776)) {
        if (eType != static_cast<GameCore::Cache::Player::EventStream::Type>(-249642395)) {
            if (eType == static_cast<GameCore::Cache::Player::EventStream::Type>(-1759624676)) {
                GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerEntry>, 2944> >(ms_aPlayerEventInstances, uiID);
                return;
            }
            return;
        }
        GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerInitializationEntry>, 384> >(ms_aPlayerInitializationEventInstances, uiID);
        return;
    }
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Player::EventStream::PlayerManagerEntry>, 384> >(ms_aPlayerManagerEventInstances, uiID);
}

// Linux XP2 RVA 0x27d2380
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x971e421c;
    kList.back().m_uiAllocated = ms_aPlayerEventInstances.size();
    kList.back().m_uiReserved = ms_aPlayerEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlayerEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlayerEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x76713d68;
    kList.back().m_uiAllocated = ms_aPlayerManagerEventInstances.size();
    kList.back().m_uiReserved = ms_aPlayerManagerEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlayerManagerEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlayerManagerEventInstances.max_allocated();
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xf11ec265;
    kList.back().m_uiAllocated = ms_aPlayerInitializationEventInstances.size();
    kList.back().m_uiReserved = ms_aPlayerInitializationEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aPlayerInitializationEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aPlayerInitializationEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27d28d0
void Manager::OnLocalPlayerChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x27d29c0
void Manager::OnPlayerEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d28e0
void Manager::OnPlayerConnectionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d28a0
void Manager::OnRemotePlayerTurnEnd(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d2a00
void Manager::OnPlayerAgendaAdded(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d2890
void Manager::OnRemotePlayerTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d29b0
void Manager::OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
}

// Linux XP2 RVA 0x27d2940
void Manager::OnPlayerDefeated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1));
    PublishManagerCacheUpdate(hEvent);
}

// Linux XP2 RVA 0x27d28f0
void Manager::OnPlayerInitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (GameCore::Cache::Player::Manager::GetInstance().IsInitialized()) PublishInitializationCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1), true);
}

// Linux XP2 RVA 0x27d2930
void Manager::OnPlayerUninitialized(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishInitializationCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>(pkEventData->iData1), false);
}

// Linux XP2 RVA 0x27d27e0
void Manager::OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    for (auto& instance : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        PublishCacheUpdate(hEvent, instance);
    }
}

// Linux XP2 RVA 0x27d2670
void Manager::Process(GameCore::Cache::Player::EventStream::Type eType, uint uiID) {
    if (eType != static_cast<GameCore::Cache::Player::EventStream::Type>(1987132776)) {
        if (eType != static_cast<GameCore::Cache::Player::EventStream::Type>(-249642395)) {
            if (eType == static_cast<GameCore::Cache::Player::EventStream::Type>(-1759624676) && ms_aPlayerEventInstances.is_element_valid(uiID)) {
                auto& value = ms_aPlayerEventInstances[uiID];
                auto& player = GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer);
                player.Update(value.data, true);
                GameCore::Cache::Player::Manager::GetInstance().InitializeLists();
                Destroy(eType, uiID);
                return;
            }
            return;
        }
        if (ms_aPlayerInitializationEventInstances.is_element_valid(uiID)) {
            auto& value2 = ms_aPlayerInitializationEventInstances[uiID];
            auto& instance = GameCore::Cache::Player::Manager::GetInstance();
            instance.Update(value2.data, true);
            Destroy(eType, uiID);
            return;
        }
        return;
    }
    if (ms_aPlayerManagerEventInstances.is_element_valid(uiID)) {
        auto& value3 = ms_aPlayerManagerEventInstances[uiID];
        auto& instance2 = GameCore::Cache::Player::Manager::GetInstance();
        instance2.Update(value3.data, true);
        Destroy(eType, uiID);
    }
}

// Linux XP2 RVA 0x27d1f00
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x21535587, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnTurnBegin), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x11c07b90, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerTurnBegin), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6e63a083, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerTurnEnd), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd7b3572b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnRemotePlayerTurnBegin), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf16721cf, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnRemotePlayerTurnEnd), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x55f15a7b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnLocalEndTurnBlockingChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc0372152, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnLocalPlayerChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7ecbee7d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerConnectionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x77d72c0d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerConnectionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x237ddda8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerInitialized), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x45cc4a59, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerUninitialized), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x81a4085d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerDefeated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa0a8f479, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerAliveChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8953f126, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerTurnActivated), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x8152ea, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerEraChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x153e72c2, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerPropertyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7124e66b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerAgendaAdded), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x1c79a5d4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Player::EventStream::Manager::OnTeamVictorious), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Player::EventStream::Manager::OnPlayerCacheUpdate));
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2a90
void Manager::PublishCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer) {
    if (GameCore::Context::Globals::GetPlayerManager().IsValid(ePlayer)) {
        const auto add = Add(&GameCore::Context::Globals::GetPlayer(ePlayer), C6_CACHE_FULL);
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x971e421c, add));
    }
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2b50
void Manager::PublishInitializationCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer, bool bState) {
    const auto addInitialization = AddInitialization(ePlayer, bState, C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xf11ec265, addInitialization));
}

// Linux XP2 RVA 0x27d2b00
void Manager::PublishManagerCacheUpdate(uint hEvent) {
    const auto addManager = AddManager(false);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x76713d68, addManager));
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2960
void Manager::OnPlayerAliveChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) {
        const auto value = pkEventVariantMap->GetVariant(0xf06a2af2);
        PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>((int)value));
        GameCore::Cache::PlayerDiplomacy::EventStream::Manager::PublishUpdate(0x3b09d4be, static_cast<GameCore::PlayerTypes>((int)value));
        GameCore::Cache::PlayerCulture::EventStream::Manager::PublishUpdate(0x8953f126, static_cast<GameCore::PlayerTypes>((int)value));
    }
}

// Linux XP2 RVA 0x27d29d0
void Manager::OnPlayerPropertyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventVariantMap) PublishCacheUpdate(hEvent, static_cast<GameCore::PlayerTypes>((int)pkEventVariantMap->GetVariant(0xf06a2af2)));
}

// Linux XP2 RVA 0x27d2a10
void Manager::OnTeamVictorious(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    for (auto& playerManager : GameCore::Context::Globals::GetPlayerManager().GetAlive()) {
        if (static_cast<int>(playerManager->GetTeam()) == pkEventData->iData1) PublishCacheUpdate(hEvent, playerManager->GetID());
    }
}

} // namespace GameCore::Cache::Player::EventStream

namespace GameCore::Cache::Player::EventStream {

// Linux XP2 RVA 0x27d2630
uint Manager::AddInitialization(GameCore::PlayerTypes ePlayer, bool bState, bool bChildObjects) {
    PlayerInitializationEntry entry;
    entry.m_ePlayer = ePlayer;
    entry.m_bState = bState;
    return static_cast<uint>(ms_aPlayerInitializationEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<PlayerInitializationEntry>(entry)));
}

// Linux XP2 RVA 0x27d25e0
uint Manager::AddManager(bool bChildObjects) {
    const auto& manager = GameCore::Player::Manager::GetInstance();
    PlayerManagerEntry entry;
    entry.m_eLocalPlayer = manager.GetLocalPlayer();
    entry.m_eLocalObserver = manager.GetLocalObserver();
    return static_cast<uint>(ms_aPlayerManagerEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<PlayerManagerEntry>(entry)));
}

} // namespace GameCore::Cache::Player::EventStream

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Unit::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>;

} // namespace GameCore::Cache::Unit::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27fe7d0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Unit_EventStream.cpp"),
        40, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT");
    RegisterEvents();
}

// Linux XP2 RVA 0x27ff220
const char * Manager::GetName() const {
    return "Unit";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 4992> ms_aEventInstances;

// Linux XP2 RVA 0x27ff200
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff7c0
void Manager::OnPlayerDarkAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff7b0
void Manager::OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff7a0
void Manager::OnCivicCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff790
void Manager::OnResearchCompleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    OnPlayerUnitsUpdateEvent(hEvent, pkEventData, pkEventVariantMap);
}

// Linux XP2 RVA 0x27ff440
void Manager::OnUnitCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x15d11e18) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27ff460
void Manager::OnUnitCreateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishCreate(hEvent, pkEventData->kUnit1, pkEventData->iData1);
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff2d0
uint Manager::Add(GameCore::Cache::Unit::EventStream::Command eCommand, const GameCore::Unit::Instance * pkUnit, uint uiMapLayer, bool bChildObjects) {
    if (pkUnit) {
        GameCore::Cache::Unit::EventStream::Entry entry;
        GameCore::Cache::Unit::Instance::Fill(pkUnit, &entry.m_kConstants);
        GameCore::Cache::Unit::Instance::Fill(pkUnit, &entry.m_kVariants, false);
        entry.m_kProperties.Copy(pkUnit->GetDynamicProperties(), nullptr, false);
        entry.m_uiMapLayer = uiMapLayer;
        entry.m_eCommand = eCommand;
        return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>(entry)));
    }
    return 0xffffffff;
}

// Linux XP2 RVA 0x27ff230
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x15d11e18;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x27ff800
void Manager::OnBarbarianSpottedCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27ff7d0
void Manager::OnGoodyHutReward(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27ff830
void Manager::OnUnitAbilityChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    if (pkEventData->kUnit1.IsValid()) PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27ff470
void Manager::OnUnitDestroyEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishDestroy(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27ff430
void Manager::OnUnitUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x27ff3b0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_kVariants.m_eOwner).EditUnits().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x27fe820
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xbe121408, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xcc6f2070, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x9deb82e7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3d4006f2, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x15c35863, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x383669f1, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xcb0345f1, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe23b112d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfc7db95e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd70ba51f, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf8a5ab14, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x9d4424f5, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc50d66d6, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x35597c21, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xb2176dc4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf90fc0eb, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x577efb25, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x1c3f4eb5, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x661109d9, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa84839a6, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe9615c9b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x90cac3df, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x45b4e4f8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xb8515a41, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCreateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd8adfd71, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitDestroyEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xcc1b6864, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xbba42db5, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x84c1fdd6, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xb653d624, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x3d75b3ed, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnFormationUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc52231ab, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnFormationUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6c4dc5c4, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnPlayerUnitsUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6e7ef927, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnLocalPlayerUnitsUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x44855c91, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd559f80d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xd127ff37, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnGovernmentPolicyObsoleted), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf621c5ac, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnResearchCompleted), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x87667464, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnCivicCompleted), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2c333ac8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnPlayerAgeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa7e78c7a, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnPlayerDarkAgeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xc08fc0f9, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnGoodyHutReward), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xb19dd18b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnBarbarianSpottedCity), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa96df790, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitAbilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x7274f04b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitAbilityChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x9b294d70, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitUpdateEvent), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::Unit::EventStream::Manager::OnUnitCacheUpdate));
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff8e0
void Manager::PublishCreate(uint hEvent, const GameCore::Player::ComponentID & kID, uint uiMapLayer) {
    const auto add = Add(static_cast<GameCore::Cache::Unit::EventStream::Command>(0), GameCore::Unit::CManager::GetUnit(kID), uiMapLayer, C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x15d11e18, add));
    GameCore::Cache::UnitExperience::EventStream::Manager::PublishUpdate(0xa479f83f, kID);
    GameCore::Cache::UnitGreatPerson::EventStream::Manager::PublishUpdate(0x9c3482f5, kID);
    GameCore::Cache::UnitTrade::EventStream::Manager::PublishUpdate(0xf210a56c, kID);
    GameCore::Cache::UnitRockBand::EventStream::Manager::PublishUpdate(0xe9615c9b, kID);
    GameCore::Cache::UnitAbility::EventStream::Manager::PublishUpdate(0xa96df790, kID);
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff410
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Unit::EventStream::Entry>, 4992> >(ms_aEventInstances, uiID);
}

// Linux XP2 RVA 0x27ff990
void Manager::PublishDestroy(uint hEvent, const GameCore::Player::ComponentID & kID) {
    const auto add = Add(static_cast<GameCore::Cache::Unit::EventStream::Command>(1), GameCore::Unit::CManager::GetUnit(kID), 0, C6_CACHE_FULL);
    auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
    engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x15d11e18, add));
}

// Linux XP2 RVA 0x27ff860
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    if (kID.IsValid()) {
        const auto add = Add(static_cast<GameCore::Cache::Unit::EventStream::Command>(2), GameCore::Unit::CManager::GetUnit(kID), 0, C6_CACHE_FULL);
        if (add != 0xffffffff) {
            auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
            engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x15d11e18, add));
        }
    }
}

} // namespace GameCore::Cache::Unit::EventStream

namespace GameCore::Cache::Unit::EventStream {

// Linux XP2 RVA 0x27ff480
void Manager::OnFormationUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const GameCore::Player::ComponentID id(*pkEventVariantMap->GetVariant(0xb4f9542d).GetAs<GameCore::Player::ComponentID>());
    if (id.IsValid() && id.GetType() == static_cast<GameCore::Player::ComponentID::Type>(44)) {
        const auto player = id.GetPlayer();
        const auto& manager = GameCore::Player::Manager::GetInstance();
        if (manager.IsValid(player)) {
            const auto* formation = manager.GetPlayer(player).GetFormations().Find(id.GetID());
            if (formation) {
                for (auto unit : formation->GetUnits()) PublishUpdate(hEvent, GameCore::Player::UnitID(player, unit));
            }
        }
    }
}

// Linux XP2 RVA 0x27ff650
void Manager::OnLocalPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto player = pkEventData->kUnit1.GetPlayer();
    const auto& manager = GameCore::Player::Manager::GetInstance();
    if (manager.IsValid(player) && player == manager.GetLocalObserver() && !manager.IsAI(player)) {
        for (auto& unit : manager.GetPlayer(player).GetUnits()) PublishUpdate(hEvent, unit.GetComponentID());
    }
}

// Linux XP2 RVA 0x27ff590
void Manager::OnPlayerUnitsUpdateEvent(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto player = static_cast<GameCore::PlayerTypes>(pkEventData->iData1);
    const auto& manager = GameCore::Player::Manager::GetInstance();
    if (manager.IsValid(player)) {
        for (auto& unit : manager.GetPlayer(player).GetUnits()) PublishUpdate(hEvent, unit.GetComponentID());
    }
}

} // namespace GameCore::Cache::Unit::EventStream

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"

namespace GameCore::Cache::Unit::EventStream {

void Manager::OnGovernmentPolicyChanged(uint event, const Events::EventData1* data,
                                        const ::Data::TypedVariantMap* values) {
    if (!Reporting::Event::IsInBlock(0xd559f80d))
        OnPlayerUnitsUpdateEvent(event, data, values);
}

void Manager::OnGovernmentPolicyObsoleted(uint event, const Events::EventData1* data,
                                        const ::Data::TypedVariantMap* values) {
    if (!Reporting::Event::IsInBlock(0xd559f80d))
        OnPlayerUnitsUpdateEvent(event, data, values);
}

} // namespace GameCore::Cache::Unit::EventStream
#endif

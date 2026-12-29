#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::UnitRockBand::EventStream { class Entry; }

namespace GameCore::Cache::UnitRockBand::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640>;

// Linux XP2 RVA 0x28081c0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Cache\Cache_Unit_RockBand_EventStream.cpp)", "XP2/Cache/Cache_Unit_RockBand_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("UNIT_ROCKBAND");
    RegisterEvents();
}

// Linux XP2 RVA 0x28082f0
const char * Manager::GetName() const {
    return "UnitRockBand";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 640> ms_aEventInstances;

// Linux XP2 RVA 0x28082d0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x2808500
void Manager::OnUnitRockBandCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xd1cca6fc) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x28083a0
uint Manager::Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    auto& value = ms_aEventInstances[static_cast<unsigned int>(alloc)];
    value.data.m_ePlayer = pkUnit->GetOwner();
    value.data.m_id = pkUnit->GetID();
    GameCore::Cache::Unit::RockBand::Fill(&pkUnit->GetRockBand(), &value.data.m_kVariants);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x2808300
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xd1cca6fc;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x28084f0
void Manager::OnUnitRockBandChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    PublishUpdate(hEvent, pkEventData->kUnit1);
}

// Linux XP2 RVA 0x2808410
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        GameCore::Cache::Context::EditPlayer(value.data.m_ePlayer).EditUnits().Update(value.data, true);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x2808210
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x981a9186, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xe9615c9b, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x90cac3df, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::UnitRockBand::EventStream::Manager::OnUnitRockBandCacheUpdate));
}

// Linux XP2 RVA 0x2808490
void Manager::PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID) {
    auto* unit = GameCore::Unit::CManager::GetUnit(kID);
    if (unit) {
        const auto add = Add(unit, ::GameCore::Cache::FullCopy);
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xd1cca6fc, add));
    }
}

// Linux XP2 RVA 0x2808470
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::UnitRockBand::EventStream::Entry>, 640> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::UnitRockBand::EventStream

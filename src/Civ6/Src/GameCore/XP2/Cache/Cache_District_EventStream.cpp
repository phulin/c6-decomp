#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::District::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::District::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664>;

} // namespace GameCore::Cache::District::EventStream

namespace GameCore::Cache::District::EventStream { class Entry; }

namespace GameCore::Cache::District::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>;

} // namespace GameCore::Cache::District::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_EventStream.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2725cc0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Cache\Cache_District_EventStream.cpp)", "XP2/Cache/Cache_District_EventStream.cpp"),
        33, 51, 0) Manager);
    Dispatcher::RegisterEntryType("DISTRICT");
    RegisterEvents();
}

// Linux XP2 RVA 0x2725ee0
const char * Manager::GetName() const {
    return "District";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1664> ms_aEventInstances;

// Linux XP2 RVA 0x2725ec0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x2726120
void Manager::OnDistrictCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x80d3734) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x2725f90
uint Manager::Add(GameCore::Cache::District::EventStream::Command eCommand, const GameCore::District::Instance * pkDistrict, bool bChildObjects) {
    if (pkDistrict) {
        GameCore::Cache::District::EventStream::Entry entry;
        GameCore::Cache::District::Instance::Fill(pkDistrict, &entry.m_kConstants);
        GameCore::Cache::District::Instance::Fill(pkDistrict, &entry.m_kVariants, false);
        entry.m_eCommand = eCommand;
        return static_cast<uint>(ms_aEventInstances.Alloc(GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>(entry)));
    }
    return 0xffffffff;
}

// Linux XP2 RVA 0x2725ef0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x80d3734;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2726040
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& player = GameCore::Cache::Context::EditPlayer(value.data.m_kVariants.m_eOwner);
        player.EditDistricts().Update(value.data, true);
        auto* value2 = player.EditCities().Find(static_cast<unsigned int>(value.data.m_kVariants.m_iCityID));
        if (value2) {
            value2->EditDistricts().Update(value.data, true);
        }
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x2725d10
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xc3183902, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictAddedToMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfdf12323, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictRemovedFromMap), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x6d7163b0, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xf74afc79, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictDamageChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x47261a7d, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCombatChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xfbada2c8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnSiegeStatusChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x65f98bc8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::District::EventStream::Manager::OnObjectPairingChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::District::EventStream::Manager::OnDistrictCacheUpdate));
}

// Linux XP2 RVA 0x27260d0
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::District::EventStream::Entry>, 1664> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::District::EventStream

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"

namespace GameCore::Cache::District::EventStream {

// Linux XP2 RVA 0x2726290
static void PublishDistrictCacheUpdate(uint event, GameCore::Player::ComponentID id, Command command) {
    if (!id.IsValid()) return;
    uint index;
    if (command == Command::DESTROY) {
        Entry entry;
        entry.m_eCommand = command;
        entry.m_kConstants.m_id = id.GetID();
        entry.m_kVariants.m_eOwner = id.GetOwner();
        if (auto district = GameCore::City::CManager::GetDistrict(id))
            entry.m_kVariants.m_iCityID = district->GetCityID();
        index = ms_aEventInstances.Alloc(BlockAllocatorEventStreamNodePolicy<Entry>(entry));
    } else {
        auto district = GameCore::City::CManager::GetDistrict(id);
        if (!district) return;
        index = Manager::Add(command, district, ::GameCore::Cache::FullCopy);
    }
    if (index != 0xffffffff)
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0x80d3734, index));
}

void Manager::OnSiegeStatusChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    if (auto city = GameCore::City::CManager::GetCity(data->kCity1))
        PublishDistrictCacheUpdate(event, city->GetDistrict().GetComponentID(), Command::UPDATE);
}

void Manager::OnDistrictAddedToMap(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDistrictCacheUpdate(event, data->kDistrict1, Command::CREATE);
}

void Manager::OnDistrictRemovedFromMap(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDistrictCacheUpdate(event, data->kDistrict1, Command::DESTROY);
}

void Manager::OnDistrictChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDistrictCacheUpdate(event, data->kDistrict1, Command::UPDATE);
}

void Manager::OnDistrictDamageChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDistrictCacheUpdate(event, data->kDistrict1, Command::UPDATE);
}

void Manager::OnDistrictCombatChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDistrictCacheUpdate(event, data->kDistrict1, Command::UPDATE);
}

void Manager::OnObjectPairingChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishDistrictCacheUpdate(event, data->kDistrict1, Command::UPDATE);
}

} // namespace GameCore::Cache::District::EventStream
#endif

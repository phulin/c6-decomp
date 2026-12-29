#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameReligion::EventStream { class Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameReligion::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768>;

} // namespace GameCore::Cache::GameReligion::EventStream

namespace GameCore::Cache::GameReligion::EventStream { class Entry; }

namespace GameCore::Cache::GameReligion::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>;

} // namespace GameCore::Cache::GameReligion::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion_EventStream.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::GameReligion::EventStream {

// Linux XP2 RVA 0x27684e0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_Religion_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_RELIGION");
    RegisterEvents();
}

// Linux XP2 RVA 0x2768610
const char * Manager::GetName() const {
    return "GameReligion";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 768> ms_aEventInstances;

// Linux XP2 RVA 0x27685f0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x27687e0
void Manager::OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0xe0537466) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x27686c0
uint Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    GameCore::Cache::Game::Religion::Fill(&GameCore::Game::Religion::Get(), ms_aEventInstances[static_cast<unsigned int>(alloc)].data.m_kValues, true);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x2768620
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0xe0537466;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x2768780
void Manager::OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0xe0537466, add));
    }
}

// Linux XP2 RVA 0x2768700
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& religion = GameCore::Cache::Context::EditGame().EditReligion();
        religion.Update(value.data.m_kValues.m_Religions);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x2768530
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0x565abe26, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x314df199, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x486d648e, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnReligionChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameReligion::EventStream::Manager::OnGameReligionCacheUpdate));
}

// Linux XP2 RVA 0x2768760
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameReligion::EventStream::Entry>, 768> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::GameReligion::EventStream

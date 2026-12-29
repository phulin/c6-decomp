#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameEras::EventStream { struct Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameEras::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336>;

} // namespace GameCore::Cache::GameEras::EventStream

namespace GameCore::Cache::GameEras::EventStream { struct Entry; }

namespace GameCore::Cache::GameEras::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>;

} // namespace GameCore::Cache::GameEras::EventStream

#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/inc/GameCore/Events/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Eras_EventStream.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameEras_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::GameEras::EventStream {

// Linux XP2 RVA 0x274d0d0
void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_XP2_CACHE("Cache_Game_Eras_EventStream.cpp"),
        30, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ERAS");
    RegisterEvents();
}

// Linux XP2 RVA 0x274d2b0
const char * Manager::GetName() const {
    return "GameEras";
}

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 74336> ms_aEventInstances;

// Linux XP2 RVA 0x274d290
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

// Linux XP2 RVA 0x274d480
void Manager::OnGameErasCacheUpdate(const GameCore::Events::CacheEventData & kEvent) {
    if (kEvent.kStreamID.hType == 0x5ecabc4b) {
        Process(kEvent.kStreamID.uiID);
        return;
    }
}

// Linux XP2 RVA 0x274d360
uint Manager::Add(const GameCore::Game::Instance * pkGame, bool bChildObjects) {
    const auto alloc = ms_aEventInstances.Alloc();
    GameCore::Cache::Game::Eras::Fill(&GameCore::Game::Eras::Get(), ms_aEventInstances[static_cast<unsigned int>(alloc)].data.m_kValues, true);
    return static_cast<uint>(alloc);
}

// Linux XP2 RVA 0x274d2c0
void Manager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.push_back(GameCore::Cache::System::EventStream::EntryStatus());
    kList.back().m_hType = 0x5ecabc4b;
    kList.back().m_uiAllocated = ms_aEventInstances.size();
    kList.back().m_uiReserved = ms_aEventInstances.capacity();
    kList.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    kList.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

// Linux XP2 RVA 0x274d5c0
void Manager::OnTurnBegin(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x5ecabc4b, add));
    }
}

// Linux XP2 RVA 0x274d420
void Manager::OnGameEraChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x5ecabc4b, add));
    }
}

// Linux XP2 RVA 0x274d4a0
void Manager::OnPlayerAgeChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x5ecabc4b, add));
    }
}

// Linux XP2 RVA 0x274d500
void Manager::OnPlayerEraScoreChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x5ecabc4b, add));
    }
}

// Linux XP2 RVA 0x274d560
void Manager::PlayerEraTransitionBegins(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap) {
    const auto add = Add(GameCore::Context::Globals::GetGame(), C6_CACHE_FULL);
    if (add != 0xffffffff) {
        auto* engineUtility = GameCore::Context::Globals::GetEngineUtility();
        engineUtility->SendCacheUpdate(hEvent, GameCore::Events::CacheEventStreamID(0x5ecabc4b, add));
    }
}

// Linux XP2 RVA 0x274d3a0
void Manager::Process(uint uiID) {
    if (ms_aEventInstances.is_element_valid(uiID)) {
        auto& value = ms_aEventInstances[uiID];
        auto& eras = GameCore::Cache::Context::EditGame().EditEras();
        eras.Update(value.data);
        Destroy(uiID);
    }
}

// Linux XP2 RVA 0x274d120
void Manager::RegisterEvents() {
    GameCore::Cache::Dispatcher::Register(0xf50673b7, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameEraChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x2c333ac8, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameEras::EventStream::Manager::OnPlayerAgeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa7e78c7a, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameEras::EventStream::Manager::OnPlayerAgeChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x788b7534, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameEras::EventStream::Manager::OnPlayerEraScoreChanged), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0xa47d34e3, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameEras::EventStream::Manager::PlayerEraTransitionBegins), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate));
    GameCore::Cache::Dispatcher::Register(0x21535587, fastdelegate::FastDelegate3<unsigned int, GameCore::Events::EventData1 const*, Data::TypedVariantMap const*, void>(GameCore::Cache::GameEras::EventStream::Manager::OnTurnBegin), fastdelegate::FastDelegate1<GameCore::Events::CacheEventData const&, void>(GameCore::Cache::GameEras::EventStream::Manager::OnGameErasCacheUpdate));
}

// Linux XP2 RVA 0x274d400
void Manager::Destroy(uint uiID) {
    GameCore::Cache::EventStreamPolicy::FreeNode<GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameEras::EventStream::Entry>, 74336> >(ms_aEventInstances, uiID);
}

} // namespace GameCore::Cache::GameEras::EventStream

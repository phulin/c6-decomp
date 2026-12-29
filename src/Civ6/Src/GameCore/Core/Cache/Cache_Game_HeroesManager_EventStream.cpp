#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream { struct Entry; }

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {

using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>, 1280>;

} // namespace GameCore::Cache::GameHeroesManager::EventStream

namespace GameCore::Cache::GameHeroesManager::EventStream { struct Entry; }

namespace GameCore::Cache::GameHeroesManager::EventStream {

using EntryNode = GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::GameHeroesManager::EventStream::Entry>;

} // namespace GameCore::Cache::GameHeroesManager::EventStream

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager_EventStream.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Cache\Cache_Game_HeroesManager_EventStream.cpp)", "Core/Cache/Cache_Game_HeroesManager_EventStream.cpp");

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {

static KeyedBlockContainer<BlockAllocatorEventStreamNodePolicy<Entry>, 1280> ms_aEventInstances;

// Linux XP2 RVA 0x275c3b0
void Manager::Uninitialize() {
    ms_aEventInstances.destroy();
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
namespace GameCore::Cache::GameHeroesManager::EventStream {

void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        kSourceFile,
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HEROESMANAGER");
    RegisterEvents();
}

void Manager::RegisterEvents() {
    Dispatcher::Register(0xf133f3c8, Dispatcher::SendEventHandler(OnHeroDiscovered),
                         Dispatcher::CacheEventHandler(OnGameHeroesManagerCacheUpdate));
    Dispatcher::Register(0x9b294d70, Dispatcher::SendEventHandler(OnHeroUnitCreated),
                         Dispatcher::CacheEventHandler(OnGameHeroesManagerCacheUpdate));
    Dispatcher::Register(0xa8dbf775, Dispatcher::SendEventHandler(OnPlayerCanConstructChanged),
                         Dispatcher::CacheEventHandler(OnGameHeroesManagerCacheUpdate));
}

void Manager::GetStatus(System::EventStream::EntryStatusList& list) const {
    list.push_back(System::EventStream::EntryStatus());
    list.back().m_hType = 0xa1fce661;
    list.back().m_uiAllocated = ms_aEventInstances.size();
    list.back().m_uiReserved = ms_aEventInstances.capacity();
    list.back().m_uiNodeSize = ms_aEventInstances.entry_size();
    list.back().m_uiMaxAllocated = ms_aEventInstances.max_allocated();
}

void Manager::OnGameHeroesManagerCacheUpdate(const Events::CacheEventData& event) {
    if (event.kStreamID.hType == 0xa1fce661) Process(event.kStreamID.uiID);
}

void Manager::Process(uint id) {
    if (ms_aEventInstances.is_element_valid(id)) {
        const auto& entry = ms_aEventInstances[id].data;
        Context::EditGame().EditHeroesManager().Update(entry.m_kValues);
        Destroy(id);
    }
}

void Manager::Destroy(uint id) {
    EventStreamPolicy::FreeNode<decltype(ms_aEventInstances)>(ms_aEventInstances, id);
}

uint Manager::Add(const GameCore::Game::Instance*, bool) {
    const uint id = ms_aEventInstances.Alloc();
    auto& entry = ms_aEventInstances[id].data;
    Game::HeroesManager::Fill(&GameCore::Game::HeroesManager::Get(), entry.m_kValues);
    return id;
}

static void PublishHeroes(uint event) {
    uint id = Manager::Add(GameCore::Context::Globals::GetGame(), true);
    if (id != ~0u)
        GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(event, Events::CacheEventStreamID(0xa1fce661, id));
}

void Manager::OnHeroDiscovered(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishHeroes(event);
}

void Manager::OnHeroUnitCreated(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishHeroes(event);
}

void Manager::OnPlayerCanConstructChanged(uint event, const Events::EventData1* data, const ::Data::TypedVariantMap*) {
    PublishHeroes(event);
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream
#endif

namespace GameCore::Cache::GameHeroesManager::EventStream {

// Linux XP2 RVA 0x275c3d0
const char * Manager::GetName() const {
    return "GameHeroesManager";
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream

#ifndef _MSC_VER
namespace GameCore::Cache::GameHeroesManager::EventStream {

void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        kSourceFile,
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HEROESMANAGER");
    RegisterEvents();
}

} // namespace GameCore::Cache::GameHeroesManager::EventStream
#endif

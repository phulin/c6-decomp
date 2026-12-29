#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::GameHeroesManager::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1577261471), };

} // namespace GameCore::Cache::GameHeroesManager::EventStream

#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {

struct Entry {
    GameCore::Cache::Game::HeroesManager::Values m_kValues;
};

} // namespace GameCore::Cache::GameHeroesManager::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

namespace GameCore::Cache::GameHeroesManager::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x275c480
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x275c4c0
    static void Process(uint uiID);
    // XP2 declaration 0x275c520
    static void Destroy(uint uiID);
    // XP2 declaration 0x275c530
    static void Clear();
    // XP2 declaration 0x275c2a0
    static void Initialize();
    // XP2 declaration 0x275c3b0
    static void Uninitialize();
    // XP2 declaration 0x275c3d0
    virtual const char * GetName() const;
    // XP2 declaration 0x275c3e0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x275c2f0
    static void RegisterEvents();
    // XP2 declaration 0x275c3c0
    static void UnregisterEvents();
    // XP2 declaration 0x275c540
    static void OnHeroDiscovered(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x275c5c0
    static void OnHeroUnitCreated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x275c620
    static void OnPlayerCanConstructChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x275c5a0
    static void OnGameHeroesManagerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameHeroesManager::EventStream

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Cache::GameHeroesManager::EventStream {
#ifndef _MSC_VER
inline void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Game_HeroesManager_EventStream.cpp"),
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HEROESMANAGER");
    RegisterEvents();
}
#endif
}
namespace GameCore::Cache::GameHeroesManager::EventStream {
inline const char * Manager::GetName() const {
    return "GameHeroesManager";
}
}

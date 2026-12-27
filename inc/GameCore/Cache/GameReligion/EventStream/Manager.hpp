#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Game { class Instance; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::GameReligion::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27686c0
    static uint Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x2768700
    static void Process(uint uiID);
    // XP2 declaration 0x2768760
    static void Destroy(uint uiID);
    // XP2 declaration 0x2768770
    static void Clear();
    // XP2 declaration 0x27684e0
    static void Initialize();
    // XP2 declaration 0x27685f0
    static void Uninitialize();
    // XP2 declaration 0x2768610
    virtual const char * GetName() const;
    // XP2 declaration 0x2768620
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2768530
    static void RegisterEvents();
    // XP2 declaration 0x2768600
    static void UnregisterEvents();
    // XP2 declaration 0x2768780
    static void OnReligionChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27687e0
    static void OnGameReligionCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::GameReligion::EventStream

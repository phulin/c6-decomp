#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Cache::PlayerAi::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27c67d0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27c6980
    static void Process(uint uiID);
    // XP2 declaration 0x27c6a30
    static void Destroy(uint uiID);
    // XP2 declaration 0x27c6a40
    static void Clear();
    // XP2 declaration 0x27c66a0
    static void Initialize();
    // XP2 declaration 0x27c6700
    static void Uninitialize();
    // XP2 declaration 0x27c6720
    virtual const char * GetName() const;
    // XP2 declaration 0x27c6730
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27c6a50
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27c66f0
    static void RegisterEvents();
    // XP2 declaration 0x27c6710
    static void UnregisterEvents();
    // XP2 declaration 0x27c6ac0
    static void OnAiAdvisorUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27c6ad0
    static void OnAiAdvisorCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    Manager();
};

} // namespace GameCore::Cache::PlayerAi::EventStream

namespace GameCore::Cache::PlayerAi::EventStream {

// Linux XP2 RVA 0x27c6b70
[[gnu::used]] inline Manager::Manager() = default;

} // namespace GameCore::Cache::PlayerAi::EventStream

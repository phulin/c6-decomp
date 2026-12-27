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

namespace GameCore::Cache::AiGrandStrategic::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2706b50
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x2706be0
    static void Process(uint uiID);
    // XP2 declaration 0x2706c40
    static void Destroy(uint uiID);
    // XP2 declaration 0x2706c50
    static void Clear();
    // XP2 declaration 0x27069a0
    static void Initialize();
    // XP2 declaration 0x2706a80
    static void Uninitialize();
    // XP2 declaration 0x2706aa0
    virtual const char * GetName() const;
    // XP2 declaration 0x2706ab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2706c90
    static void PublishUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x27069f0
    static void RegisterEvents();
    // XP2 declaration 0x2706a90
    static void UnregisterEvents();
    // XP2 declaration 0x2706c60
    static void OnAiUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2706c70
    static void OnPlayerCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    Manager();
};

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

namespace GameCore::Cache::AiGrandStrategic::EventStream {

// Linux XP2 RVA 0x2706d80
[[gnu::used]] inline Manager::Manager() = default;

} // namespace GameCore::Cache::AiGrandStrategic::EventStream

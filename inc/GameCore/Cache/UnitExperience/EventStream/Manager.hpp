#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore::Unit { class Instance; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::UnitExperience::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x28018c0
    static uint Add(const GameCore::Unit::Instance * pkUnit, bool bChildObjects);
    // XP2 declaration 0x2801930
    static void Process(uint uiID);
    // XP2 declaration 0x2801990
    static void Destroy(uint uiID);
    // XP2 declaration 0x28019a0
    static void Clear();
    // XP2 declaration 0x28016e0
    static void Initialize();
    // XP2 declaration 0x28017f0
    static void Uninitialize();
    // XP2 declaration 0x28019b0
    static void PublishUpdate(uint hEvent, const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x2801810
    virtual const char * GetName() const;
    // XP2 declaration 0x2801820
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2801730
    static void RegisterEvents();
    // XP2 declaration 0x2801800
    static void UnregisterEvents();
    // XP2 declaration 0x2801a10
    static void OnUnitExperienceChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2801a20
    static void OnUnitExperienceCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::UnitExperience::EventStream

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerCulture::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27cbd50
    static void Initialize();
protected:
    // XP2 declaration 0x27cbda0
    static void RegisterEvents();
public:
    // XP2 declaration 0x27cc3d0
    static void Uninitialize();
protected:
    // XP2 declaration 0x27cc3e0
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27cc3f0
    virtual const char * GetName() const;
    // XP2 declaration 0x27cc400
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27cc4a0
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27cc530
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27cc590
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27cc5a0
    static void Clear();
protected:
    // XP2 declaration 0x27cc5b0
    // DWARF: static void OnCultureYieldChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCultureYieldChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cc5c0
    static void OnPlayerCultureCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x27cc5e0
    // DWARF: static void OnGovernmentChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernmentChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cc5f0
    // DWARF: static void OnGovernmentPolicyChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernmentPolicyChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cc630
    // DWARF: static void OnGovernmentPolicyObsoleted(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnGovernmentPolicyObsoleted(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cc670
    // DWARF: static void OnCivicsUnlocked(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCivicsUnlocked(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cc680
    // DWARF: static void OnCultureUpdated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCultureUpdated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27cc690
    // DWARF: static void OnCultureChangedByCity(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnCultureChangedByCity(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
public:
    // XP2 declaration 0x27cc6e0
    static void PublishUpdate(unsigned int hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27cc7d0
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerCulture::EventStream

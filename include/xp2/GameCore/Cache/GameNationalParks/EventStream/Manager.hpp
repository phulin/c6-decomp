#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::GameNationalParks::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2765320
    static void Initialize();
protected:
    // XP2 declaration 0x2765370
    static void RegisterEvents();
public:
    // XP2 declaration 0x2765400
    static void Uninitialize();
protected:
    // XP2 declaration 0x2765410
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2765420
    virtual const char * GetName() const;
    // XP2 declaration 0x2765430
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27654d0
    static unsigned int Add(const GameCore::Game::Instance * pkGame, bool bChildObjects);
    // XP2 declaration 0x2765510
    static void Process(unsigned int uiID);
    // XP2 declaration 0x2765570
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x2765580
    static void Clear();
protected:
    // XP2 declaration 0x2765590
    // DWARF: static void OnNationalParksChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnNationalParksChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27655f0
    static void OnGameNationalParksCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2765690
    Manager();
};

} // namespace xp2::GameCore::Cache::GameNationalParks::EventStream

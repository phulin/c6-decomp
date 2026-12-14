#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::Game::Fallout::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2752e20
    static void Initialize();
protected:
    // XP2 declaration 0x2752e80
    static void RegisterEvents();
public:
    // XP2 declaration 0x2752f00
    static void Uninitialize();
protected:
    // XP2 declaration 0x2752f20
    static void UnregisterEvents();
public:
    // XP2 declaration 0x2752f30
    virtual const char * GetName() const;
    // XP2 declaration 0x2752f40
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x2753060
    static unsigned int AddFalloutEntry(int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork);
    // XP2 declaration 0x27530a0
    static unsigned int AddReactorEntry(int iPlotID);
    // XP2 declaration 0x27530d0
    static void ProcessFallout(unsigned int uiID);
    // XP2 declaration 0x2753130
    static void Destroy(GameCore::Cache::Game::Fallout::EventStream::Type eType, unsigned int uiID);
    // XP2 declaration 0x2753160
    static void ProcessReactor(unsigned int uiID);
    // XP2 declaration 0x27531c0
    static void Clear();
protected:
    // XP2 declaration 0x27531e0
    // DWARF: static void OnFalloutChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnFalloutChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2753220
    static void OnFalloutCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2753240
    // DWARF: static void OnReactorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnReactorChanged(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x2753270
    static void OnReactorCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x2753290
    static void PublishFalloutUpdate(unsigned int hEvent, int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork);
    // XP2 declaration 0x27532e0
    static void PublishReactorUpdate(unsigned int hEvent, int iPlotID);
    // XP2 declaration 0x2753430
    Manager();
};

} // namespace xp2::GameCore::Cache::Game::Fallout::EventStream

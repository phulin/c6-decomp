#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "GameCore/Cache/Game/Fallout/EventStream/Type.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x2753060
    static uint AddFalloutEntry(int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork);
    // XP2 declaration 0x27530a0
    static uint AddReactorEntry(int iPlotID);
    // XP2 declaration 0x27530d0
    static void ProcessFallout(uint uiID);
    // XP2 declaration 0x2753160
    static void ProcessReactor(uint uiID);
    // XP2 declaration 0x2753130
    static void Destroy(GameCore::Cache::Game::Fallout::EventStream::Type eType, uint uiID);
    // XP2 declaration 0x27531c0
    static void Clear();
    // XP2 declaration 0x2753290
    static void PublishFalloutUpdate(uint hEvent, int iPlotID, int iFalloutTurnsRemaining, bool bPreventWork);
    // XP2 declaration 0x27532e0
    static void PublishReactorUpdate(uint hEvent, int iPlotID);
    // XP2 declaration 0x2752e20
    static void Initialize();
    // XP2 declaration 0x2752f00
    static void Uninitialize();
    // XP2 declaration 0x2752f30
    virtual const char * GetName() const;
    // XP2 declaration 0x2752f40
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x2752e80
    static void RegisterEvents();
    // XP2 declaration 0x2752f20
    static void UnregisterEvents();
    // XP2 declaration 0x27531e0
    static void OnFalloutChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2753240
    static void OnReactorChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x2753220
    static void OnFalloutCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
    // XP2 declaration 0x2753270
    static void OnReactorCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::Game::Fallout::EventStream

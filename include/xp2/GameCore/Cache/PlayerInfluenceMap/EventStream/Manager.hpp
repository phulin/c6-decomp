#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace xp2::GameCore::Cache::PlayerInfluenceMap::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27de9e0
    static void Initialize();
protected:
    // XP2 declaration 0x27dea30
    static void RegisterEvents();
public:
    // XP2 declaration 0x27dea80
    static void Uninitialize();
protected:
    // XP2 declaration 0x27dea90
    static void UnregisterEvents();
public:
    // XP2 declaration 0x27deaa0
    virtual const char * GetName() const;
    // XP2 declaration 0x27deab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
    // XP2 declaration 0x27deb50
    static unsigned int Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27debb0
    static void Process(unsigned int uiID);
    // XP2 declaration 0x27dec10
    static void Destroy(unsigned int uiID);
    // XP2 declaration 0x27dec20
    static void Clear();
protected:
    // XP2 declaration 0x27dec30
    // DWARF: static void OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const Data::TypedVariantMap * pkEventVariantMap);
    static void OnPlayerTurnActivated(unsigned int hEvent, const GameCore::Events::EventData1 * pkEventData, const xp2::Type<"Data::TypedVariantMap"> * pkEventVariantMap);
    // XP2 declaration 0x27dec90
    static void OnPlayerInfluenceMapCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
public:
    // XP2 declaration 0x27ded30
    Manager();
};

} // namespace xp2::GameCore::Cache::PlayerInfluenceMap::EventStream

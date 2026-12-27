#pragma once

#include "Libraries.hpp"

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "uint.hpp"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27deb50
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27debb0
    static void Process(uint uiID);
    // XP2 declaration 0x27dec10
    static void Destroy(uint uiID);
    // XP2 declaration 0x27dec20
    static void Clear();
    // XP2 declaration 0x27de9e0
    static void Initialize();
    // XP2 declaration 0x27dea80
    static void Uninitialize();
    // XP2 declaration 0x27deaa0
    virtual const char * GetName() const;
    // XP2 declaration 0x27deab0
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27dea30
    static void RegisterEvents();
    // XP2 declaration 0x27dea90
    static void UnregisterEvents();
    // XP2 declaration 0x27dec30
    static void OnPlayerTurnActivated(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27dec90
    static void OnPlayerInfluenceMapCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

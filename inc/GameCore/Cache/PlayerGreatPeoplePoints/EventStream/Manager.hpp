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

namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream {

class Manager : public GameCore::Cache::System::EventStream::IComponentManager {
public:
    // XP2 declaration 0x27db0f0
    static uint Add(const GameCore::Player::Instance * pkPlayer, bool bChildObjects);
    // XP2 declaration 0x27db200
    static void Process(uint uiID);
    // XP2 declaration 0x27db260
    static void Destroy(uint uiID);
    // XP2 declaration 0x27db270
    static void Clear();
    // XP2 declaration 0x27db030
    static void Initialize();
    // XP2 declaration 0x27db0d0
    static void Uninitialize();
    // XP2 declaration 0x27db2b0
    static void PublishGreatPeoplePointsCacheUpdate(uint hEvent, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x27db150
    virtual const char * GetName() const;
    // XP2 declaration 0x27db160
    virtual void GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const;
protected:
    // XP2 declaration 0x27db080
    static void RegisterEvents();
    // XP2 declaration 0x27db0e0
    static void UnregisterEvents();
    // XP2 declaration 0x27db280
    static void OnGreatPeoplePointsChanged(uint hEvent, const GameCore::Events::EventData1 * pkEventData, const ::Data::TypedVariantMap * pkEventVariantMap);
    // XP2 declaration 0x27db290
    static void OnPlayerGreatPeoplePointsCacheUpdate(const GameCore::Events::CacheEventData & kEvent);
};

} // namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream

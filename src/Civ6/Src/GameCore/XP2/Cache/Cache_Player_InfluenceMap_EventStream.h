#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

enum class Type : uint { STREAM_TYPE = static_cast<uint>(-1857314712), };

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::AI::InfluenceMap::ShortArray m_kInfluenceMap;
};

} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }
namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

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

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::PlayerInfluenceMap::EventStream {
using EventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::PlayerInfluenceMap::EventStream::Entry>, 768>;
} // namespace GameCore::Cache::PlayerInfluenceMap::EventStream

#pragma once

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Cache::Game::Fallout::EventStream {

enum class Type : uint { GAME_FALLOUT_MANAGER = static_cast<uint>(-539973141), GAME_REACTOR_MANAGER = static_cast<uint>(-207943433), };

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

struct FalloutEntry {
    int m_iPlotID;
    int m_iFalloutTurnsRemaining;
    bool m_bPreventWork;
};

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {

struct ReactorEntry {
    int m_iPlotID;
};

} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace Data { class TypedVariantMap; }
namespace GameCore::Events { struct CacheEventData; }
namespace GameCore::Events { struct EventData1; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"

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

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"

namespace GameCore::Cache::Game::Fallout::EventStream {
using FalloutEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::FalloutEntry>, 512>;
} // namespace GameCore::Cache::Game::Fallout::EventStream

namespace GameCore::Cache::Game::Fallout::EventStream {
using ReactorEventEntryVector = GameCore::Cache::KeyedBlockContainer<GameCore::Cache::BlockAllocatorEventStreamNodePolicy<GameCore::Cache::Game::Fallout::EventStream::ReactorEntry>, 384>;
} // namespace GameCore::Cache::Game::Fallout::EventStream

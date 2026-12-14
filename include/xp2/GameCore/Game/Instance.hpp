#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/IInstance.hpp"

namespace xp2::GameCore::Game {

class Instance : public GameCore::Game::IInstance {
public:
    class ComponentEntry;
    // XP2 declaration 0x1fcc330
    GameCore::AI::GlobalAi & GetGlobalAi();
    // XP2 declaration 0x21043d0
    const GameCore::AI::GlobalAi & GetGlobalAi() const;
    // XP2 declaration 0x21043e0
    GameCore::AI::GlobalAi & EditGlobalAi();
    // XP2 declaration 0x21043f0
    bool HasGlobalAi() const;
    // XP2 declaration 0x2660bf0
    virtual ~Instance();
    // XP2 declaration 0x2661690
    bool RestoreVisualState();
    // XP2 declaration 0x26617c0
    bool InitializeVisualState();
    // XP2 declaration 0x2661d00
    const char * GetCurrentTurnPhaseName() const;
    // XP2 declaration 0x2661d20
    const char * GetCurrentTurnSegmentName() const;
    // XP2 declaration 0x2661dc0
    uint32_t GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn);
    // XP2 declaration 0x2661dd0
    uint32_t CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers);
    // XP2 declaration 0x2661de0
    uint32_t GetBasePhaseTimeLimit();
    // XP2 declaration 0x2667800
    GameCore::GameSummary::Instance & EditGameSummary();
    // XP2 declaration 0x2667a40
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2667a50
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x27a1060
    const GameCore::Analysis::Manager & GetAnalysisManager() const;
    // XP2 declaration 0x290d950
    GameCore::GameSummary::Instance & GetGameSummary();
    // XP2 declaration 0x2cb3d90
    GameCore::Game::GameID GetComponentID() const;
    // XP2 declaration 0x2d7b500
    const GameCore::GameSummary::Instance & GetGameSummary() const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::Instance>"> m_syncArchive;  // 0x20
    xp2::Type<"FAutoVariable<int, GameCore::Game::Instance>"> m_iCurrentTurn;  // 0xb8
    xp2::Type<"FAutoVariable<int, GameCore::Game::Instance>"> m_iMaxTurns;  // 0xd0
    xp2::Type<"FAutoVariable<GameCore::Random, GameCore::Game::Instance>"> m_kSyncRandom;  // 0xe8
    xp2::Type<"FAutoVariable<Data::VariantMap, GameCore::Game::Instance>"> m_kKeyedParameters;  // 0x118
    xp2::Type<"FAutoVariable<Data::TypedVariantMap, GameCore::Game::Instance>"> m_kProperties;  // 0x1b0
    xp2::Type<"FAutoVariable<bool, GameCore::Game::Instance>"> m_gamePaused;  // 0x218
    xp2::Type<"GameCore::Game::Instance::ComponentRegistry"> m_kComponentRegistry;  // 0x230
    GameCore::Player::Manager * m_pkPlayers;  // 0x248
    GameCore::Map::Instance * m_pkMap;  // 0x250
    GameCore::AI::GlobalAi * m_pkGlobalAi;  // 0x258
    GameCore::Game::VictoryManager * m_pkVictoryManager;  // 0x260
    xp2::Type<"std::__1::unique_ptr<GameEffects::Instance, std::__1::default_delete<GameEffects::Instance> >"> m_GameEffects;  // 0x268
    GameCore::GameSummary::Instance * m_pkGameSummary;  // 0x270
    GameCore::Context::Instance * m_pkParent;  // 0x278
    GameCore::Game::GlobalParameters * m_pkFixedParameters;  // 0x280
    xp2::Type<"std::__1::unique_ptr<GameCore::Game::Signals, std::__1::default_delete<GameCore::Game::Signals> >"> m_pkGameSignals;  // 0x288
    GameCore::Analysis::Manager * m_pkAnalysisManager;  // 0x290
    xp2::Type<"GameCore::Message::Handle"> m_kMapInitializedSignal;  // 0x298
    unsigned int m_uiGameStateLock;  // 0x2a8
    bool m_Initialized;  // 0x2ac
    bool m_Initializing;  // 0x2ad
    bool m_Uninitializing;  // 0x2ae
    bool m_autoPlayerGame;  // 0x2af
};

class Instance::ComponentEntry {
public:
    // XP2 declaration 0x2662420
    ComponentEntry();
    // XP2 declaration 0x2662440
    ~ComponentEntry();
    // XP2 declaration 0x2694ec0
    ComponentEntry(Instance::ComponentEntry &&);
private:
    unsigned int m_uiID;  // 0x0
    String::BasicA m_szID;  // 0x8
    GameCore::Game::CreateComponentFunc m_kCreator;  // 0x10
};

} // namespace xp2::GameCore::Game

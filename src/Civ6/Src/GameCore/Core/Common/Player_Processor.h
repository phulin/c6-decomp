#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Lists.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Player {

class Processor {
public:
    struct UnitCounts;
    struct UnitCounts {
        uint m_uiTotalUnits;
        uint m_uiCanMoveCount;
        uint m_uiAutomatedMoveCount;
        uint m_uiNeedsAttentionCount;
        // XP2 declaration 0x27a9f20
        UnitCounts();
    };
    // XP2 declaration 0x2b5a7b0
    static void Initialize(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2b5c720
    static void Update(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5adc0
    static void SetTurnActive(GameCore::Player::Instance & kPlayer, bool bState);
    // XP2 declaration 0x2b5b7d0
    static void SetNeedsTurnActivate(GameCore::Player::Instance & kPlayer, bool bState);
    // XP2 declaration 0x2b5b7f0
    static void SetPlayerRevived(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5b8d0
    static bool RequestTurnUnready(GameCore::PlayerTypes ePlayer, GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // XP2 declaration 0x2b5bb00
    static bool RequestTurnUnready(GameCore::Player::Instance & kPlayer, GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // XP2 declaration 0x2b5c0d0
    static void GetUnitCounts(const GameCore::Player::Instance & kPlayer, GameCore::Player::Processor::UnitCounts & kCounts);
    // XP2 declaration 0x2b5c230
    static bool HasProcessedAutomation(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5c250
    static uint GetUnprocessedAutomationCount(bool ignoreGameTurnComplete);
    // XP2 declaration 0x2b5c300
    static GameCore::Player::IDList GetUnprocessedAutomationIDList();
    // XP2 declaration 0x2b5c3c0
    static GameCore::PlayerTypes GetPlayerProcessingAutomation();
    // XP2 declaration 0x2b5c610
    static uint GetActivePlayerCount();
    // XP2 declaration 0x2b5c620
    static uint GetActiveAIPlayerCount();
    // XP2 declaration 0x2b5c6a0
    static uint GetActiveHumanPlayerCount();
    // XP2 declaration 0x2b5bb60
    static bool IsTurnComplete(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5b840
    static bool SetTurnComplete(GameCore::Player::Instance & kPlayer, bool bState, GameCore::Events::TurnRequest::RequestSubTypes eRequestType);
    // XP2 declaration 0x2b5bb80
    static bool IsGameTurnComplete(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bba0
    static bool SetGameTurnComplete(GameCore::Player::Instance & kPlayer, bool bState);
    // XP2 declaration 0x2b5bbc0
    static bool PreviouslyActiveThisTurn(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5c890
    static bool AnyNeedTurnActivate();
    // XP2 declaration 0x2b5bbf0
    static bool NeedsTurnActivate(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bc30
    static bool NeedsTurnActivateUpdate(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bc70
    static bool IsTurnActiveAndUpdated(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bcb0
    static bool NeedsSimultaneousActivate(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bce0
    static bool NeedsSequentialActivate(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bd10
    static uint GetPhaseUpdateCount(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bd30
    static uint GetTurnUpdateCount(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5bd50
    static uint GetAITurnUpdateCount(const GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5be80
    static void SetSimultaneousTurns(GameCore::PlayerTypes ePlayer, bool bState);
    // XP2 declaration 0x2b5ad20
    static void DoTurnDeactivate(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5b1a0
    static void DoAutomation(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5c3d0
    static void DoOverstackedCheck(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5a8c0
    static void BeginTurn();
    // XP2 declaration 0x2b5aa00
    static void EndTurn();
    // XP2 declaration 0x2b5ab10
    static void BeginPhase();
    // XP2 declaration 0x2b5abe0
    static void EndPhase();
    // XP2 declaration 0x2b5bd70
    static void UpdateEndTurnBlockingState(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5be10
    static void SetEndTurnBlockingState(GameCore::Player::Instance & kPlayer, GameCore::EndTurnBlockingTypes eEndTurnBlockingType);
    // XP2 declaration 0x2b5be70
    static bool IsHumanFirstActivated();
    // XP2 declaration 0x2b5caa0
    static void PlayerTypeChanged(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2b5c8f0
    static uint32 GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn);
    // XP2 declaration 0x2b5c990
    static uint32 CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers);
    // XP2 declaration 0x2b5a620
    static void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2b5a6f0
    static void Write(::Serialization::OStream & stream);
protected:
    // XP2 declaration 0x2b5ac00
    static void DoTurnActivate(GameCore::Player::Instance & kPlayer);
    // XP2 declaration 0x2b5acb0
    static void DoTurn(GameCore::Player::Instance & kPlayer);
};

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x27a9f20
inline Processor::UnitCounts::UnitCounts() {
    m_uiTotalUnits = m_uiCanMoveCount = m_uiAutomatedMoveCount = m_uiNeedsAttentionCount = 0;
}

} // namespace GameCore::Player

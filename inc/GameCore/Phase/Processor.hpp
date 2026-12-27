#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Definition/TurnPhaseReference.hpp"
#include "GameCore/Phase/TurnPhaseReferenceVec.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/TurnModeTypes.hpp"
#include "GameCore/TurnSegmentTypes.hpp"
#include "uint32.hpp"

namespace GameCore::Phase {

class Processor {
public:
    // XP2 declaration 0x2a54810
    static void Initialize(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2a54850
    static void Uninitialize();
    // XP2 declaration 0x2a54860
    static void BeginTurn();
    // XP2 declaration 0x2a54870
    static void EndTurn();
    // XP2 declaration 0x2a54880
    static bool ActivateNextTurnPhase(bool & phaseChanged);
    static void BeginPhase();
    static void EndPhase();
    // XP2 declaration 0x2a55220
    static int GetCurrentPhase();
    // XP2 declaration 0x2a54f20
    static const GameCore::Phase::TurnPhaseReferenceVec & GetTurnPhases();
    // XP2 declaration 0x2a55260
    static bool IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a54f30
    static bool IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a55290
    static bool IsAllowTurnUnready(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a552c0
    static bool HasDynamicTurnPhases();
    // XP2 declaration 0x2a55320
    static GameCore::TurnModeTypes GetPhaseTurnMode();
    // XP2 declaration 0x2a54fe0
    static const char * GetPhaseName();
    // XP2 declaration 0x2a55340
    static const char * GetPhaseSound();
    // XP2 declaration 0x2a55370
    static uint32 GetPhaseTimeLimit();
    // XP2 declaration 0x2a55380
    static void SetTurnSegmentDisabled(GameCore::TurnSegmentTypes eSegment, bool bNewValue);
    // XP2 declaration 0x2a54f90
    static bool IsTurnSegmentDisabled(GameCore::TurnSegmentTypes eSegment);
    // XP2 declaration 0x2a54f60
    static GameCore::TurnSegmentTypes GetCurrentTurnSegment();
    // XP2 declaration 0x2a553c0
    static bool IsCurrentTurnSegment(GameCore::TurnSegmentTypes eSegment);
    // XP2 declaration 0x2a553d0
    static const char * GetCurrentTurnSegmentName();
    // XP2 declaration 0x2a54690
    static void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2a547c0
    static void Write(::Serialization::OStream & stream);
protected:
    // XP2 declaration 0x2a55230
    static const GameCore::Definition::TurnPhaseReference GetCurrentPhaseDefinition();
    // XP2 declaration 0x2a55010
    static uint32 CalcPhaseTimeLimit();
    // XP2 declaration 0x2a54700
    static void InitializeTurnPhaseData();
};

} // namespace GameCore::Phase

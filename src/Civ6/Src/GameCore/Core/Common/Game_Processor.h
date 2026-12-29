#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::Game {

using PlayerArray = ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::DefaultInline<GameCore::PlayerTypes, 64, 51, 0> >;

} // namespace GameCore::Game

namespace GameCore::Game { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Game {

class Processor {
public:
    // XP2 declaration 0x2a0b240
    static void Initialize(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x2a0b2d0
    static void Uninitialize();
    // XP2 declaration 0x2a0cb70
    static void Update();
    // XP2 declaration 0x2a0c430
    static bool IsNewTurn();
    // XP2 declaration 0x2a0c460
    static void BeginTurn();
    // XP2 declaration 0x2a0c750
    static void EndTurn();
    // XP2 declaration 0x2a0c9d0
    static bool IsTurnProcessing();
    // XP2 declaration 0x2a0d4c0
    static bool NeedsTurnAdvance();
    // XP2 declaration 0x2a0cae0
    static void DoAutomation();
    // XP2 declaration 0x2a0c9e0
    static void BeginPhase(int iPreviousPhase);
    // XP2 declaration 0x2a0ca90
    static void EndPhase();
    // XP2 declaration 0x2a0cac0
    static int GetPlayerIDForTurnOrder(uint turnOrderIdx);
    // XP2 declaration 0x2a0d4b0
    static void SetNeedsUpdate(bool bState);
    // XP2 declaration 0x2a0d4a0
    static bool NeedsUpdate();
    // XP2 declaration 0x2a0d490
    static void PostInitialize(bool bWasLoad);
    // XP2 declaration 0x2a0b390
    static void InitializePostLoad();
    // XP2 declaration 0x2a0b120
    static void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2a0b1c0
    static void Write(::Serialization::OStream & stream);
protected:
    // XP2 declaration 0x2a0bef0
    static void ActivatePlayersAtTurnStart();
    // XP2 declaration 0x2a0bf90
    static bool ActivateNextPlayer();
    // XP2 declaration 0x2a0c0c0
    static void GetPlayersToProcess(GameCore::Game::PlayerArray & kPlayersToProcess);
    // XP2 declaration 0x2a0c2b0
    static void GetPlayersToDeactivate(GameCore::Game::PlayerArray & kPlayersToProcess);
    // XP2 declaration 0x2a0beb0
    static void SetAIProcessed();
    // XP2 declaration 0x2a0b2e0
    static void SetInitialAIProcessed(GameCore::PlayerTypes ePlayer);
};

} // namespace GameCore::Game

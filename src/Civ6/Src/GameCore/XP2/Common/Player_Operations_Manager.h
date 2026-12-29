#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player::Operations { class BaseHandler; }

namespace GameCore::Player::Operations {

using CreateHandlerFunc = std::function<GameCore::Player::Operations::BaseHandler *()>;

} // namespace GameCore::Player::Operations

class AutoVariableString;
namespace GameCore::Player::Operations { class BaseHandler; }
namespace GameCore::Player::Operations { struct Request; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Player::Operations {

class Manager {
public:
    // XP2 declaration 0x2b56990
    static void Initialize();
    // XP2 declaration 0x2b56d50
    static void Uninitialize();
    // XP2 declaration 0x2b56d60
    static bool CanStart(const GameCore::PlayerTypes ePlayer, GameCore::Player::Operations::Types::TypeHash eType, const GameCore::Player::Operations::ParameterMap & kParameters, const bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2b57570
    static bool CanStart(const GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest, const bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2b577a0
    static bool CanStart(GameCore::Player::Operations::BaseHandler * pkHandler, const bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2b56e20
    static bool MakeRequest(GameCore::PlayerTypes ePlayer, GameCore::Player::Operations::Types::TypeHash eType, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest);
    // XP2 declaration 0x2b57890
    static void Process(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b59510
    static void RegisterHandler(GameCore::Player::Operations::Types::TypeHash eType, GameCore::Player::Operations::CreateHandlerFunc kFunc);
    // XP2 declaration 0x2b56c40
    static void RegisterHandler(const char * pszName, GameCore::Player::Operations::CreateHandlerFunc kFunc);
    // XP2 declaration 0x2b577c0
    static GameCore::Player::Operations::BaseHandler * CreateHandler(GameCore::Player::Operations::Types::TypeHash eType);
    // XP2 declaration 0x2b57540
    static GameCore::Player::Operations::BaseHandler * CreateHandler(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b562f0
    static AutoVariableString toString(const GameCore::Player::Operations::Request & kRequest);
    // XP2 declaration 0x2b56860
    static void RegisterName(const char * szName);
    // XP2 declaration 0x2b568f0
    static const char * GetKeyName(uint hID);
    // XP2 declaration 0x2b56970
    static const char * GetSafeKeyName(uint uiKey);
    // XP2 declaration 0x2b567e0
    static const char * GetKeyNameOrNumber(uint uiKey, char * pszBuffer, uint uiBufferSize);
};

} // namespace GameCore::Player::Operations

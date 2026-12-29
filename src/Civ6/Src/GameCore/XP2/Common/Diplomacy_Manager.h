#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Diplomacy::Statement { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy {

using StatementCreatorFunc = GameCore::Diplomacy::Statement::Instance *(GameCore::Diplomacy::Statement::Types::Type);

} // namespace GameCore::Diplomacy

namespace GameCore::Diplomacy::Action { class Instance; }

namespace GameCore::Diplomacy {

using ActionCreatorFunc = GameCore::Diplomacy::Action::Instance *(GameCore::Diplomacy::Action::Types::Type);

} // namespace GameCore::Diplomacy

namespace Data { class TypedVariantMap; }
namespace GameCore::Diplomacy::AI { struct AiStateInformation; }
namespace GameCore::Diplomacy::Action { class Instance; }
namespace GameCore::Diplomacy::Session { class Instance; }
namespace GameCore::Diplomacy::Statement { class Instance; }
namespace GameCore::Game { class Instance; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Diplomacy {

class Manager {
    enum DiplomacyAllowedTypes { CURRENT_GAME = 0, SINGLE = 1, ASYNC_MP = 2, SYNC_MP = 4, HOTSEAT = 8, ANY_MP = 14, };
public:
    // XP2 declaration 0x29112c0
    static void Initialize(GameCore::Game::Instance * pkGame);
    // XP2 declaration 0x29115f0
    static void Uninitialize();
    // XP2 declaration 0x2913420
    static void Process();
    // XP2 declaration 0x2913510
    static void ProcessPending();
    // XP2 declaration 0x2911670
    static bool HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2911740
    static bool HasOpenSession(GameCore::PlayerControlTypes ePlayerControl);
    // XP2 declaration 0x29117f0
    static bool HasOpenSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2911800
    static GameCore::Diplomacy::Session::Instance * FindOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer);
    // XP2 declaration 0x2911810
    static uint GetOpenSessionCount(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2911870
    static GameCore::Diplomacy::Session::Instance * GetOpenSession(uint uiIndex);
    // XP2 declaration 0x29116f0
    static GameCore::Diplomacy::Session::Instance * FindOpenSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x29118b0
    static GameCore::Diplomacy::Session::Instance * FindClosedSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2911d60
    static bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2911dd0
    static bool HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2911e60
    static bool HasPendingSessionStatements(GameCore::PlayerControlTypes ePlayerControl, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2913ef0
    static bool HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2913290
    static bool HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2913f90
    static bool HasPendingSessionStatements();
    // XP2 declaration 0x2913fa0
    static bool HasPendingActions();
    // XP2 declaration 0x2911900
    static bool ProcessPendingSessionStatement(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer, GameCore::Diplomacy::DiplomacyDirection eDirection);
    // XP2 declaration 0x2913fc0
    static GameCore::Diplomacy::Session::MemberTypes::Type GetSessionMemberType(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2911fa0
    static bool RequestSession(GameCore::Diplomacy::Statement::Instance * pkInitialStatement);
    // XP2 declaration 0x29126f0
    static bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Diplomacy::Statement::ParameterMap * pkValues);
    // XP2 declaration 0x2912c20
    static GameCore::Diplomacy::Session::Instance * GetActiveSession();
    // XP2 declaration 0x2912d00
    static void SetActiveSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2912a20
    static bool AddStatement(GameCore::Diplomacy::SessionID id, GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2912ab0
    static bool AddStatement(GameCore::Diplomacy::SessionID id, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Diplomacy::Statement::ParameterMap * pkValues);
    // XP2 declaration 0x2912ae0
    static bool AddResponse(GameCore::Diplomacy::SessionID id, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const GameCore::Diplomacy::Statement::ParameterMap * pkValues);
    // XP2 declaration 0x2912b10
    static bool AddCommand(GameCore::Diplomacy::SessionID id, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Diplomacy::Statement::ParameterMap * pkValues);
    // XP2 declaration 0x29132a0
    static bool CloseSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2913300
    static void CloseAllOpenSessions();
    // XP2 declaration 0x2912eb0
    static bool HasQueuedSession(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2913b00
    static bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues);
    // XP2 declaration 0x2913b70
    static bool SendAction(GameCore::Diplomacy::Action::Instance * pkAction);
    // XP2 declaration 0x2913dd0
    static bool SendAction(GameCore::Diplomacy::Action::Instance * pkAction, uint uiOptionFlags);
    // XP2 declaration 0x2913e10
    static bool SendActionFrom(GameCore::PlayerTypes eSender, GameCore::Diplomacy::Action::Instance * pkAction, uint uiOptionFlags);
    // XP2 declaration 0x2913e80
    static bool TestAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2913e40
    static bool TestAction(GameCore::Diplomacy::Action::Instance * pkAction, ::Data::TypedVariantMap * pkResults);
    // XP2 declaration 0x2912b40
    static bool ProcessStatement(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer, const GameCore::Diplomacy::Statement::ParameterMap & kValues);
    // XP2 declaration 0x29119b0
    static bool ProcessStatement(GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x2912d20
    static bool ProcessSession(GameCore::Diplomacy::SessionID id, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Diplomacy::Statement::ParameterMap & kValues);
    // XP2 declaration 0x2912f20
    static bool ProcessAction(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer, const ::Data::TypedVariantMap & kValues);
    // XP2 declaration 0x29124f0
    static bool RestoreSession(GameCore::Diplomacy::Statement::Instance * pkStatement);
    // XP2 declaration 0x29135d0
    static bool Register(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::Diplomacy::StatementCreatorFunc * pFunc);
    // XP2 declaration 0x2912ba0
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x2912940
    static GameCore::Diplomacy::Statement::Instance * Create(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::AI::AiStateInformation * xAiInfo);
    // XP2 declaration 0x29128e0
    static bool IsValidStatementType(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID);
    // XP2 declaration 0x2913620
    static bool IsStatementTypeInGroup(GameCore::Diplomacy::Statement::Types::Type eStatementTypeID, GameCore::Diplomacy::Statement::Groups::Group eStatementGroupID);
    // XP2 declaration 0x2913950
    static bool Register(GameCore::Diplomacy::Action::Types::Type eActionTypeID, GameCore::Diplomacy::ActionCreatorFunc * pFunc);
    // XP2 declaration 0x29139a0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eActionTypeID);
    // XP2 declaration 0x2912fa0
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eActionTypeID, GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const GameCore::Diplomacy::AI::AiStateInformation * xAiInfo);
    // XP2 declaration 0x2913a20
    static GameCore::Diplomacy::Action::Instance * CreateAction(const ::Data::TypedVariantMap & kValues);
    // XP2 declaration 0x2913aa0
    static bool IsValidActionType(GameCore::Diplomacy::Action::Types::Type eActionTypeID);
    // XP2 declaration 0x2912270
    static void Log(const GameCore::Diplomacy::Statement::Instance * pkStatement, const char * szMessage);
    // XP2 declaration 0x2912990
    static void Log(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, const char * szMessage);
    // XP2 declaration 0x2912fe0
    static void Log(const GameCore::Diplomacy::Action::Instance * pkAction, const char * szMessage);
    // XP2 declaration 0x29111a0
    static const char * GetKeyName(uint hID);
    // XP2 declaration 0x2911220
    static const char * GetSafeKeyName(uint uiKey);
    // XP2 declaration 0x2911240
    static const char * GetKeyNameOrNumber(uint uiKey, char * pszBuffer, uint uiBufferSize);
    // XP2 declaration 0x2911110
    static void RegisterName(const char * szName);
    // XP2 declaration 0x2914040
    static bool FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x29143a0
    static bool FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2914760
    static Localization::String FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2912200
    static bool IsDiplomacyAllowed(GameCore::Diplomacy::Manager::DiplomacyAllowedTypes eType);
    // XP2 declaration 0x2913d30
    static bool IsActionAllowed(GameCore::Diplomacy::Action::Types::Type eActionTypeID, GameCore::Diplomacy::Manager::DiplomacyAllowedTypes eType);
    // XP2 declaration 0x2914bd0
    static void OnGameTurnEnded(uint currentTurn);
    // XP2 declaration 0x2914aa0
    static void ValidatePending(GameCore::PlayerTypes ePlayer);
protected:
    // XP2 declaration 0x2912d70
    static bool HandleCloseSession(GameCore::Diplomacy::SessionID id, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x2912c30
    static bool AbandonSession(GameCore::Diplomacy::SessionID id, GameCore::PlayerTypes eFromPlayer);
    // XP2 declaration 0x29131c0
    static void RemovePendingAction(const GameCore::Diplomacy::Action::Instance * pkAction);
};

} // namespace GameCore::Diplomacy

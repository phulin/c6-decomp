#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Diplomacy {

class Manager {
public:
    // XP2 declaration 0x2722e50
    static const char * GetKeyName(unsigned int uiKey);
    // XP2 declaration 0x2722e60
    static bool RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues);
    // XP2 declaration 0x2722e70
    static bool AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues);
    // XP2 declaration 0x2722e80
    static bool AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, unsigned int uiResponseKey, const GameCore::Cache::Diplomacy::ParameterMap * pkValues);
    // XP2 declaration 0x2722e90
    static bool AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Cache::Diplomacy::ParameterMap * pkValues);
    // XP2 declaration 0x2722ea0
    static bool CloseSession(GameCore::Diplomacy::SessionID sessionID);
    // XP2 declaration 0x2722ed0
    // DWARF: static bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues);
    static bool SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const xp2::Type<"Data::TypedVariantMap"> * pkValues);
    // XP2 declaration 0x2722ee0
    // DWARF: static bool TestAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const Data::TypedVariantMap * pkValues, Data::TypedVariantMap * pkResults);
    static bool TestAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const xp2::Type<"Data::TypedVariantMap"> * pkValues, xp2::Type<"Data::TypedVariantMap"> * pkResults);
    // XP2 declaration 0x2722ef0
    static bool FindTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer);
    // XP2 declaration 0x2722f00
    static bool FindReasonTextKey(char * pszOutputBuffer, unsigned int uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2722f10
    // DWARF: static Localization::String FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    static xp2::Type<"Localization::String"> FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason);
    // XP2 declaration 0x2722f20
    static GameCore::Diplomacy::SessionID FindOpenSessionID(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer);
    // XP2 declaration 0x2722f40
    static const GameCore::Diplomacy::Session::Instance * FindOpenSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2722f50
    static const GameCore::Diplomacy::Session::Instance * FindClosedSession(GameCore::Diplomacy::SessionID id);
    // XP2 declaration 0x2722f60
    static bool HasQueuedSession(GameCore::PlayerTypes ePlayer);
};

} // namespace xp2::GameCore::Cache::Diplomacy

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Reconstruction/inc/GameCore/Diplomacy/Session/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.parts/Instance.auto.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

namespace GameCore::Cache::Diplomacy {

// Linux XP2 RVA 0x2722e90
bool Manager::AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    return GameCore::Diplomacy::Manager::AddCommand(sessionID, eCommand, eFromPlayer, pkValues);
}

// Linux XP2 RVA 0x2722e80
bool Manager::AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    return GameCore::Diplomacy::Manager::AddResponse(sessionID, eFromPlayer, uiResponseKey, pkValues);
}

// Linux XP2 RVA 0x2722e70
bool Manager::AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    return GameCore::Diplomacy::Manager::AddStatement(sessionID, eFromPlayer, eType, pkValues);
}

// Linux XP2 RVA 0x2722ea0
bool Manager::CloseSession(GameCore::Diplomacy::SessionID sessionID) {
    return GameCore::Diplomacy::Manager::AddCommand(sessionID, static_cast<GameCore::Diplomacy::Session::CommandTypes::Type>(464174219), GameCore::Cache::Player::Manager::GetInstance().GetLocalPlayer(), nullptr);
}

// Linux XP2 RVA 0x2722f50
const GameCore::Diplomacy::Session::Instance * Manager::FindClosedSession(GameCore::Diplomacy::SessionID id) {
    return GameCore::Diplomacy::Manager::FindClosedSession(id);
}

// Linux XP2 RVA 0x2722f40
const GameCore::Diplomacy::Session::Instance * Manager::FindOpenSession(GameCore::Diplomacy::SessionID id) {
    return GameCore::Diplomacy::Manager::FindOpenSession(id);
}

// Linux XP2 RVA 0x2722f20
GameCore::Diplomacy::SessionID Manager::FindOpenSessionID(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer) {
    auto* openSession = GameCore::Diplomacy::Manager::FindOpenSession(eFromPlayer, eToPlayer);
    if (openSession) return openSession->GetID();
    return static_cast<GameCore::Diplomacy::SessionID>(-1);
}

// Linux XP2 RVA 0x2722f10
Localization::String Manager::FindReasonAgendaTextKey(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    return GameCore::Diplomacy::Manager::FindReasonAgendaTextKey(eFromPlayer, eToPlayer, eReason, eSubReason);
}

// Linux XP2 RVA 0x2722f00
bool Manager::FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    return GameCore::Diplomacy::Manager::FindReasonTextKey(pszOutputBuffer, uiOutputLength, pszKey, ePlayer, eReason, eSubReason);
}

// Linux XP2 RVA 0x2722ef0
bool Manager::FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    return GameCore::Diplomacy::Manager::FindTextKey(pszOutputBuffer, uiOutputLength, pszKey, ePlayer, eMood, toPlayer);
}

// Linux XP2 RVA 0x2722e50
const char * Manager::GetKeyName(uint uiKey) {
    return GameCore::Diplomacy::Manager::GetKeyName(uiKey);
}

// Linux XP2 RVA 0x2722f60
bool Manager::HasQueuedSession(GameCore::PlayerTypes ePlayer) {
    return GameCore::Diplomacy::Manager::HasQueuedSession(ePlayer);
}

// Linux XP2 RVA 0x2722e60
bool Manager::RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const GameCore::Cache::Diplomacy::ParameterMap * pkValues) {
    return GameCore::Diplomacy::Manager::RequestSession(eFromPlayer, eToPlayer, eType, pkValues);
}

// Linux XP2 RVA 0x2722ed0
bool Manager::SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues) {
    return GameCore::Diplomacy::Manager::SendAction(eFromPlayer, eToPlayer, eType, pkValues);
}

// Linux XP2 RVA 0x2722ee0
bool Manager::TestAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues, ::Data::TypedVariantMap * pkResults) {
    return GameCore::Diplomacy::Manager::TestAction(eFromPlayer, eToPlayer, eType, pkValues, pkResults);
}

} // namespace GameCore::Cache::Diplomacy

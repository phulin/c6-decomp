#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Session/Functions.hpp"
#include "GameCore/Diplomacy/Session/Instance.hpp"

namespace GameCore::Diplomacy {

// Linux XP2 RVA 0x2911220
const char* Manager::GetSafeKeyName(uint uiKey) {
    const auto* name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}

// Linux XP2 RVA 0x29117f0
bool Manager::HasOpenSession(SessionID id) { return FindOpenSession(id) != nullptr; }

// Linux XP2 RVA 0x2911800
Session::Instance* Manager::FindOpenSession(PlayerTypes ePlayer, PlayerTypes eOtherPlayer) { return FindOpenSession(Session::MakeID(ePlayer, eOtherPlayer)); }

// Linux XP2 RVA 0x2913290
bool Manager::HasPendingDeal(PlayerTypes ePlayer, DiplomacyDirection eDirection) { return Deal::Manager::HasPendingDeal(ePlayer, PlayerTypes::NO_PLAYER); }

// Linux XP2 RVA 0x2912ab0
bool Manager::AddStatement(SessionID id, PlayerTypes eFromPlayer, Statement::Types::Type eType, const Statement::ParameterMap* pkValues) {
    auto* session = FindOpenSession(id);
    if (!session) return false;
    session->AddStatement(eFromPlayer, eType, pkValues);
    return true;
}

// Linux XP2 RVA 0x2912ae0
bool Manager::AddResponse(SessionID id, PlayerTypes eFromPlayer, uint uiResponseKey, const Statement::ParameterMap* pkValues) {
    auto* session = FindOpenSession(id);
    return session && session->AddResponse(eFromPlayer, uiResponseKey, pkValues);
}

// Linux XP2 RVA 0x2912b10
bool Manager::AddCommand(SessionID id, Session::CommandTypes::Type eCommand, PlayerTypes eFromPlayer, const Statement::ParameterMap* pkValues) {
    auto* session = FindOpenSession(id);
    return session && session->AddCommand(eCommand, eFromPlayer, pkValues);
}

// Linux XP2 RVA 0x2913dd0
bool Manager::SendAction(Action::Instance* pkAction, uint uiOptionFlags) {
    if (!pkAction) return false;
    pkAction->SetFlags(pkAction->GetFlags() | uiOptionFlags);
    return SendAction(pkAction);
}

// Linux XP2 RVA 0x2913e10
bool Manager::SendActionFrom(PlayerTypes eSender, Action::Instance* pkAction, uint uiOptionFlags) {
    if (pkAction->GetFromPlayer() != eSender) uiOptionFlags |= 2u;
    return SendAction(pkAction, uiOptionFlags);
}

// Linux XP2 RVA 0x2913e40
bool Manager::TestAction(Action::Instance* pkAction, ::Data::TypedVariantMap* pkResults) { return IsDiplomacyAllowed(CURRENT_GAME) && pkAction && pkAction->TestProcess(pkResults); }

// Linux XP2 RVA 0x2913e80
bool Manager::TestAction(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, Action::Types::Type eType, const ::Data::TypedVariantMap* pkValues, ::Data::TypedVariantMap* pkResults) {
    auto* action = Create(eType);
    if (!action) return false;
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    if (pkValues) action->FromVariants(*pkValues);
    TestAction(action, pkResults);
    delete action;
    return false;
}

// Linux XP2 RVA 0x2913b00
bool Manager::SendAction(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, Action::Types::Type eType, const ::Data::TypedVariantMap* pkValues) {
    auto* action = Create(eType);
    if (!action) return false;
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    if (pkValues) action->FromVariants(*pkValues);
    return SendAction(action);
}

} // namespace GameCore::Diplomacy

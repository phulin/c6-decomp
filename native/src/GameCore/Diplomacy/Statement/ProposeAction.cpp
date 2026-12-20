#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b980
// Linux XP2 RVA 0x291b9c0
ProposeAction::~ProposeAction() {
    delete m_pkProposedAction;
    delete m_pkCounterAction;
}

// Linux XP2 RVA 0x291b900
ProposeAction::ProposeAction(Types::Type eType)
    : Instance(eType), m_pkProposedAction(nullptr), m_pkCounterAction(nullptr), m_bAllowCounterAction(false) {}

// Linux XP2 RVA 0x291b930
ProposeAction::ProposeAction(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : Instance(eType), m_pkProposedAction(nullptr), m_pkCounterAction(nullptr), m_bAllowCounterAction(false) {
    SetFromPlayer(eFromPlayer);
    SetToPlayer(eToPlayer);
    SetInitiator(eFromPlayer);
}

// Linux XP2 RVA 0x291bc20
Action::Types::Type ProposeAction::GetActionType() const { return m_pkProposedAction ? m_pkProposedAction->GetType() : Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }

// Linux XP2 RVA 0x291bc40
bool ProposeAction::ActionRequiresResponse() const { return GetResponseType() == ResponseTypes::Type::INITIAL; }

// Linux XP2 RVA 0x291bc50
bool ProposeAction::IsValid() const { return !m_pkProposedAction || m_pkProposedAction->IsValid(); }

} // namespace GameCore::Diplomacy::Statement

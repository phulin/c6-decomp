#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919590
void Delegation::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetDelegation::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x29196e0
void Delegation::Register() { Manager::Register(Types::Type::DIPLOMATIC_DELEGATION, &Delegation::Create); }

// Linux XP2 RVA 0x29194e0
Delegation::Delegation(Types::Type eType)
    : ProposeAction(eType) {}

// Linux XP2 RVA 0x2919500
Delegation::Delegation(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetDelegation::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291beb0
void RenewAlliance::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::RenewAlliance::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x291c000
void RenewAlliance::Register() { Manager::Register(Types::Type::RENEW_ALLIANCE, &RenewAlliance::Create); }

// Linux XP2 RVA 0x291be00
RenewAlliance::RenewAlliance(Types::Type eType)
    : ProposeAction(eType) {}

// Linux XP2 RVA 0x291be20
RenewAlliance::RenewAlliance(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::RenewAlliance::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a7a0
void MakeAlliance::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetAllied::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x291a8f0
void MakeAlliance::Register() { Manager::Register(Types::Type::MAKE_ALLIANCE, &MakeAlliance::Create); }

// Linux XP2 RVA 0x291a6f0
MakeAlliance::MakeAlliance(Types::Type eType)
    : ProposeAction(eType) {}

// Linux XP2 RVA 0x291a710
MakeAlliance::MakeAlliance(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetAllied::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

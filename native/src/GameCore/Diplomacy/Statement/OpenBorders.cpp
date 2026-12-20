#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b770
void OpenBorders::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetOpenBorders::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x291b8c0
void OpenBorders::Register() { Manager::Register(Types::Type::OPEN_BORDERS, &OpenBorders::Create); }

// Linux XP2 RVA 0x291b6c0
OpenBorders::OpenBorders(Types::Type eType)
    : ProposeAction(eType) {}

// Linux XP2 RVA 0x291b6e0
OpenBorders::OpenBorders(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetOpenBorders::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

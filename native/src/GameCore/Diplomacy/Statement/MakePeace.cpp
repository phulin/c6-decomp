#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b530
void MakePeace::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetWarState::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), WarTypes::NO_WAR, false);
    }
}

// Linux XP2 RVA 0x291b680
void MakePeace::Register() { Manager::Register(Types::Type::MAKE_PEACE, &MakePeace::Create); }

// Linux XP2 RVA 0x291b480
MakePeace::MakePeace(Types::Type eType)
    : ProposeAction(eType) {}

// Linux XP2 RVA 0x291b4a0
MakePeace::MakePeace(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetWarState::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), WarTypes::NO_WAR, false);
}

} // namespace GameCore::Diplomacy::Statement

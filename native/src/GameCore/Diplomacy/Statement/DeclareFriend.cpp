#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Manager.hpp"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918cc0
void DeclareFriend::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetFriend::Create(GetInitiator(), GetOtherPlayer(GetInitiator()),
                GetResponseType() != ResponseTypes::Type::NEGATIVE,
                GetResponseType() == ResponseTypes::Type::REJECTED_PERMANENT);
    }
}

// Linux XP2 RVA 0x2918e40
void DeclareFriend::Register() { Manager::Register(Types::Type::DECLARE_FRIEND, &DeclareFriend::Create); }

// Linux XP2 RVA 0x2918c10
DeclareFriend::DeclareFriend(Types::Type eType)
    : ProposeAction(eType) {}

// Linux XP2 RVA 0x2918c30
DeclareFriend::DeclareFriend(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetFriend::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true, false);
}

} // namespace GameCore::Diplomacy::Statement

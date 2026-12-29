#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919570
bool Delegation::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("SEND_DELEGATION", kMessage, kSummary);
}

// Linux XP2 RVA 0x2919590
void Delegation::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetDelegation::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x29195e0
Instance* Delegation::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_Delegation.cpp"),
        55, 51, 0) Delegation(eStatementTypeID);
}

// Linux XP2 RVA 0x2919650
Delegation* Delegation::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_Delegation.cpp"),
        63, 51, 0) Delegation(Types::Type::DIPLOMATIC_DELEGATION, eFromPlayer, eToPlayer);
}

// Linux XP2 RVA 0x29196e0
void Delegation::Register() { Manager::Register(Types::Type::DIPLOMATIC_DELEGATION, &Delegation::Create); }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

Delegation::Delegation(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline Delegation::Delegation(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetDelegation::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

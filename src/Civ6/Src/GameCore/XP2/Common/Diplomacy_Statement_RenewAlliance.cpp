#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291be90
bool RenewAlliance::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("RENEW_ALLIANCE", kMessage, kSummary);
}

// Linux XP2 RVA 0x291bf00
Instance* RenewAlliance::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_RenewAlliance.cpp"),
        61, 51, 0) RenewAlliance(eStatementTypeID);
}

// Linux XP2 RVA 0x291bf70
RenewAlliance* RenewAlliance::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_RenewAlliance.cpp"),
        69, 51, 0) RenewAlliance(Types::Type::RENEW_ALLIANCE, eFromPlayer, eToPlayer);
}

// Linux XP2 RVA 0x291beb0
void RenewAlliance::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::RenewAlliance::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x291c000
void RenewAlliance::Register() { Manager::Register(Types::Type::RENEW_ALLIANCE, &RenewAlliance::Create); }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

RenewAlliance::RenewAlliance(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline RenewAlliance::RenewAlliance(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::RenewAlliance::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b750
bool OpenBorders::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("OPEN_BORDERS", kMessage, kSummary);
}

// Linux XP2 RVA 0x291b770
void OpenBorders::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetOpenBorders::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x291b7c0
Instance* OpenBorders::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_OpenBorders.cpp"),
        55, 51, 0) OpenBorders(eStatementTypeID);
}

// Linux XP2 RVA 0x291b830
OpenBorders* OpenBorders::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_OpenBorders.cpp"),
        63, 51, 0) OpenBorders(Types::Type::OPEN_BORDERS, eFromPlayer, eToPlayer);
}

// Linux XP2 RVA 0x291b8c0
void OpenBorders::Register() { Manager::Register(Types::Type::OPEN_BORDERS, &OpenBorders::Create); }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

OpenBorders::OpenBorders(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline OpenBorders::OpenBorders(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetOpenBorders::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

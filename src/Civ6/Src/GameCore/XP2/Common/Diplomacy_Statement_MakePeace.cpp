#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.inl"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291b510
bool MakePeace::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("MAKE_PEACE", kMessage, kSummary);
}

// Linux XP2 RVA 0x291b530
void MakePeace::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetWarState::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), WarTypes::NO_WAR, false);
    }
}

// Linux XP2 RVA 0x291b580
Instance* MakePeace::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_MakePeace.cpp"),
        58, 51, 0) MakePeace(eStatementTypeID);
}

// Linux XP2 RVA 0x291b5f0
MakePeace* MakePeace::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_MakePeace.cpp"),
        66, 51, 0) MakePeace(Types::Type::MAKE_PEACE, eFromPlayer, eToPlayer);
}

// Linux XP2 RVA 0x291b680
void MakePeace::Register() { Manager::Register(Types::Type::MAKE_PEACE, &MakePeace::Create); }

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

MakePeace::MakePeace(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakePeace::MakePeace(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetWarState::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), WarTypes::NO_WAR, false);
}

} // namespace GameCore::Diplomacy::Statement

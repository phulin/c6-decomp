#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Diplomacy/Statement/MakeAlliance.cpp.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a780
bool MakeAlliance::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("MAKE_ALLIANCE", kMessage, kSummary);
}

// Linux XP2 RVA 0x291a7f0
Instance* MakeAlliance::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.cpp",
        56, 51, 0) MakeAlliance(eStatementTypeID);
}

// Linux XP2 RVA 0x291a860
MakeAlliance* MakeAlliance::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.cpp",
        64, 51, 0) MakeAlliance(Types::Type::MAKE_ALLIANCE, eFromPlayer, eToPlayer);
}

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

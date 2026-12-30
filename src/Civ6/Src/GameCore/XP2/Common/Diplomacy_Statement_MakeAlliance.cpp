#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_MakeAlliance.cpp)", "XP2/Common/Diplomacy_Statement_MakeAlliance.cpp");

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x291a780
bool MakeAlliance::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("MAKE_ALLIANCE", kMessage, kSummary);
}

// Linux XP2 RVA 0x291a7f0
Instance* MakeAlliance::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        56, 51, 0) MakeAlliance(eStatementTypeID);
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

MakeAlliance::MakeAlliance(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakeAlliance::MakeAlliance(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetAllied::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

namespace GameCore::Diplomacy::Statement {

MakeAlliance* MakeAlliance::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        64, 51, 0) MakeAlliance(Types::Type::MAKE_ALLIANCE, eFromPlayer, eToPlayer);
}

} // namespace GameCore::Diplomacy::Statement

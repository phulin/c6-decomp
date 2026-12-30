#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_MakePeace.cpp)", "XP2/Common/Diplomacy_Statement_MakePeace.cpp");

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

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
        kSourceFile,
        58, 51, 0) MakePeace(eStatementTypeID);
}

// Linux XP2 RVA 0x291b5f0
MakePeace* MakePeace::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        66, 51, 0) MakePeace(Types::Type::MAKE_PEACE, eFromPlayer, eToPlayer);
}

// Linux XP2 RVA 0x291b680
void MakePeace::Register() { Manager::Register(Types::Type::MAKE_PEACE, &MakePeace::Create); }

MakePeace::MakePeace(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline MakePeace::MakePeace(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetWarState::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), WarTypes::NO_WAR, false);
}

} // namespace GameCore::Diplomacy::Statement

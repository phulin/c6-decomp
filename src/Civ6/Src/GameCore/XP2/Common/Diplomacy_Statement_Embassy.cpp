#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_Embassy.cpp)", "XP2/Common/Diplomacy_Statement_Embassy.cpp");

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2919a70
bool Embassy::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("EMBASSY", kMessage, kSummary);
}

// Linux XP2 RVA 0x2919ae0
Instance* Embassy::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        56, 51, 0) Embassy(eStatementTypeID);
}

// Linux XP2 RVA 0x2919b50
Embassy* Embassy::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        64, 51, 0) Embassy(Types::Type::RESIDENT_EMBASSY, eFromPlayer, eToPlayer);
}

// Linux XP2 RVA 0x2919a90
void Embassy::FromVariants(const ParameterMap& kMap) {
    ProposeAction::FromVariants(kMap);
    if (!m_pkProposedAction) {
        m_pkProposedAction = Action::SetEmbassy::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
    }
}

// Linux XP2 RVA 0x2919be0
void Embassy::Register() { Manager::Register(Types::Type::RESIDENT_EMBASSY, &Embassy::Create); }

Embassy::Embassy(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline Embassy::Embassy(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetEmbassy::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true);
}

} // namespace GameCore::Diplomacy::Statement

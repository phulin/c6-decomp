#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Statement_DeclareFriend.cpp)", "XP2/Common/Diplomacy_Statement_DeclareFriend.cpp");

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy::Statement {

// Linux XP2 RVA 0x2918ca0
bool DeclareFriend::GetNotificationText(Localization::String& kMessage, Localization::String& kSummary) const {
    return GetDefaultNotificationText("DECLARE_FRIEND", kMessage, kSummary);
}

// Linux XP2 RVA 0x2918d40
Instance* DeclareFriend::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        61, 51, 0) DeclareFriend(eStatementTypeID);
}

// Linux XP2 RVA 0x2918db0
DeclareFriend* DeclareFriend::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        69, 51, 0) DeclareFriend(Types::Type::DECLARE_FRIEND, eFromPlayer, eToPlayer);
}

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

DeclareFriend::DeclareFriend(Types::Type eType)
    : ProposeAction(eType) {}
}
namespace GameCore::Diplomacy::Statement {
inline DeclareFriend::DeclareFriend(Types::Type eType, PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
    : ProposeAction(eType, eFromPlayer, eToPlayer) {
    m_pkProposedAction = Action::SetFriend::Create(GetInitiator(), GetOtherPlayer(GetInitiator()), true, false);
}

} // namespace GameCore::Diplomacy::Statement

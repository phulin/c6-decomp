#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Action/Instance.hpp"
#include "GameCore/Diplomacy/Action/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Action/SetDelegation.hpp"
#include "GameCore/Diplomacy/Action/SetDenounced.hpp"
#include "GameCore/Diplomacy/Action/SetEmbassy.hpp"
#include "GameCore/Diplomacy/Action/SetFriend.hpp"
#include "GameCore/Diplomacy/Action/SetOpenBorders.hpp"
#include "GameCore/Diplomacy/Action/SetPromise.hpp"
#include "GameCore/Diplomacy/Action/SetWarState.hpp"
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/DeclareFriend.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Delegation.hpp"
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Embassy.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Statement/MakePeace.hpp"
#include "GameCore/Diplomacy/Statement/OpenBorders.hpp"
#include "GameCore/Diplomacy/Statement/ProposeAction.hpp"
#include "GameCore/Diplomacy/Statement/RenewAlliance.hpp"
#include "GameCore/Diplomacy/Statement/Response.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d22550
bool GameCore::Messages::DiplomacyAction::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* DiplomacyAction::ms_szIntanceName = "DiplomacyAction";

// Linux XP2 RVA 0x2d22200
DiplomacyAction::DiplomacyAction()
    : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d224b0
const char * DiplomacyAction::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d224e0
BaseMessage* DiplomacyAction::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h",
                30, 51, 0) DiplomacyAction();
}

} // namespace GameCore::Messages

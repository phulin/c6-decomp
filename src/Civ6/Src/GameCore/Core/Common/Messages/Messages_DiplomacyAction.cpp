#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDelegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetDenounced.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetEmbassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetOpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetPromise.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_StatementResult.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareFriend.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Defeat.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Delegation.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Denounce.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Embassy.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Greeting.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakePeace.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_OpenBorders.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_ProposeAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_RenewAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Response.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Messages/DiplomacyAction.cpp.h"

namespace Data {
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
}

// Linux XP2 RVA 0x2d22550
bool GameCore::Messages::DiplomacyAction::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* DiplomacyAction::ms_szIntanceName = "DiplomacyAction";

// Linux XP2 RVA 0x2d22200
DiplomacyAction::DiplomacyAction()
    : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d22360
void DiplomacyAction::Init(
    const GameCore::Diplomacy::Action::Instance& kAction) {
    m_eFromPlayer = kAction.GetFromPlayer();
    m_eToPlayer = kAction.GetToPlayer();
    kAction.ToVariants(m_kValues);
}

// Linux XP2 RVA 0x2d223a0
void DiplomacyAction::Execute() const {
    GameCore::Diplomacy::Manager::ProcessAction(
        m_eFromPlayer, m_eToPlayer, m_kValues);
    GameCore::Game::GetInstance().Update();
}

// Linux XP2 RVA 0x2d223c0
void DiplomacyAction::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_eFromPlayer);
    Serialization::EnumToStream(kStream, m_eToPlayer);
    Data::operator<<(kStream, m_kValues);
}

// Linux XP2 RVA 0x2d22400
void DiplomacyAction::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_eFromPlayer);
    Serialization::EnumFromStream(kStream, m_eToPlayer);
    Data::operator>>(kStream, m_kValues);
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22440
void DiplomacyAction::DebugPrintBody(char* buffer, size_t size) const {
    const uint type = m_kValues.GetVariant(0xecdf8382u);
    const char* name = Diplomacy::Manager::GetKeyName(type);
    Platform::snprintf(buffer, size, "eFromPlayer=%i, eToPlayer=%i, Type=%s (%d)", m_eFromPlayer, m_eToPlayer,
                       name ? name : "Unknown", type);
}

} // namespace GameCore::Messages

#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "au/GameCore/Messages/DiplomacyStatement.cpp.h"

namespace Data {
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantVectorMap&);
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantVectorMap&);
}

// Linux XP2 RVA 0x2d230c0
bool GameCore::Messages::DiplomacyStatement::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22d70
DiplomacyStatement::DiplomacyStatement()
    : BaseMessage(HashValue, GetInstanceName()) {}

const char* DiplomacyStatement::ms_szIntanceName = "DiplomacyStatement";

// Linux XP2 RVA 0x2d22ed0
void DiplomacyStatement::Init(const Diplomacy::Statement::Instance& statement) {
    m_eFromPlayer = statement.GetFromPlayer();
    m_eToPlayer = statement.GetToPlayer();
    statement.ToVariants(m_kValues, nullptr);
}

// Linux XP2 RVA 0x2d22f10
void DiplomacyStatement::Execute() const {
    GameCore::Diplomacy::Manager::ProcessStatement(
        m_eFromPlayer, m_eToPlayer, m_kValues);
    GameCore::Diplomacy::Manager::ProcessPending();
}

// Linux XP2 RVA 0x2d22f30
void DiplomacyStatement::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_eFromPlayer);
    Serialization::EnumToStream(kStream, m_eToPlayer);
    Data::operator<<(kStream, m_kValues);
}

// Linux XP2 RVA 0x2d22f70
void DiplomacyStatement::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_eFromPlayer);
    Serialization::EnumFromStream(kStream, m_eToPlayer);
    Data::operator>>(kStream, m_kValues);
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22fb0
void DiplomacyStatement::DebugPrintBody(char* buffer, size_t size) const {
    const uint type = m_kValues.GetVariant(0xbaef29beu);
    const char* name = Diplomacy::Manager::GetKeyName(type);
    Platform::snprintf(buffer, size, "eFromPlayer=%i, eToPlayer=%i, Type=%s (%d)", m_eFromPlayer, m_eToPlayer,
                       name ? name : "Unknown", type);
}

} // namespace GameCore::Messages

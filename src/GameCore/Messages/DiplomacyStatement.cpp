#include "Platform/String.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Congress/Manager.hpp"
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
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Localization/String.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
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

// Linux XP2 RVA 0x2d22dc0
DiplomacyStatement::DiplomacyStatement(
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const ::Data::TypedVariantVectorMap& kValues)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eFromPlayer, eToPlayer, kValues);
}

// Linux XP2 RVA 0x2d22e60
DiplomacyStatement::DiplomacyStatement(
    const GameCore::Diplomacy::Statement::Instance& kStatement)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(kStatement);
}

const char* DiplomacyStatement::ms_szIntanceName = "DiplomacyStatement";

// Linux XP2 RVA 0x2d23020
const char * DiplomacyStatement::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d23050
BaseMessage* DiplomacyStatement::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h",
                30, 51, 0) DiplomacyStatement();
}

// Linux XP2 RVA 0x2d22ed0
void DiplomacyStatement::Init(const Diplomacy::Statement::Instance& statement) {
    m_eFromPlayer = statement.GetFromPlayer();
    m_eToPlayer = statement.GetToPlayer();
    statement.ToVariants(m_kValues, nullptr);
}

// Linux XP2 RVA 0x2d22e40
void DiplomacyStatement::Init(
    GameCore::PlayerTypes eFromPlayer,
    GameCore::PlayerTypes eToPlayer,
    const ::Data::TypedVariantVectorMap& kValues) {
    m_eFromPlayer = eFromPlayer;
    m_eToPlayer = eToPlayer;
    m_kValues = kValues;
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

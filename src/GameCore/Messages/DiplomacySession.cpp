#include "Platform/String.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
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
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Notification/DiplomacySession.hpp"
#include "GameCore/Reporting/Notification/PlayerNotifications.hpp"
#include "Localization/String.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Messages/DiplomacySession.cpp.h"

namespace Data {
Serialization::OStream& operator<<(Serialization::OStream&,
                                  const TypedVariantVectorMap&);
Serialization::IStream& operator>>(Serialization::IStream&,
                                  TypedVariantVectorMap&);
}

// Linux XP2 RVA 0x2d22d60
bool GameCore::Messages::DiplomacySession::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* DiplomacySession::ms_szIntanceName = "DiplomacySession";

// Linux XP2 RVA 0x2d22850
DiplomacySession::DiplomacySession()
    : BaseMessage(HashValue, GetInstanceName())
    , m_eCommand(GameCore::Diplomacy::Session::CommandTypes::Type::NO_COMMAND)
    , m_eFromPlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d228d0
DiplomacySession::DiplomacySession(GameCore::Diplomacy::SessionID id)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(id, GameCore::Diplomacy::Session::CommandTypes::Type::NO_COMMAND,
         GameCore::PlayerTypes::NO_PLAYER);
}

// Linux XP2 RVA 0x2d22950
void DiplomacySession::Init(
    GameCore::Diplomacy::SessionID id,
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    GameCore::PlayerTypes eFromPlayer) {
    m_id = id;
    m_eCommand = eCommand;
    m_eFromPlayer = eFromPlayer;
}

// Linux XP2 RVA 0x2d22960
DiplomacySession::DiplomacySession(
    GameCore::Diplomacy::SessionID id,
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    GameCore::PlayerTypes eFromPlayer)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(id, eCommand, eFromPlayer);
}

// Linux XP2 RVA 0x2d229f0
DiplomacySession::DiplomacySession(
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    const GameCore::Diplomacy::Statement::Instance* pkStatement)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eCommand, pkStatement);
}

// Linux XP2 RVA 0x2d22a80
void DiplomacySession::Init(
    GameCore::Diplomacy::Session::CommandTypes::Type eCommand,
    const GameCore::Diplomacy::Statement::Instance* pkStatement) {
    m_id = pkStatement->GetSessionID();
    m_eCommand = eCommand;
    m_eFromPlayer = pkStatement->GetFromPlayer();
    pkStatement->ToVariants(m_kStatement, nullptr);
}

// Linux XP2 RVA 0x2d22ac0
void DiplomacySession::Execute() const {
    const auto members = GameCore::Diplomacy::Manager::GetSessionMemberType(m_id);
    if (m_eCommand == GameCore::Diplomacy::Session::CommandTypes::Type::RESTORE) {
        const auto* value = m_kStatement.FindVariant(0xbaef29beu);
        if (!value) return;

        const auto type = GameCore::Diplomacy::Statement::Types::Type(
            static_cast<uint>(*value));
        auto* statement = GameCore::Diplomacy::Manager::Create(type);
        if (!statement) return;

        statement->FromVariants(m_kStatement);
        GameCore::Reporting::Notification::DiplomacySession::DismissMatching(
            statement);
        if (statement->GetToPlayer() == GameCore::Context::Globals::GetLocalPlayer()) {
            GameCore::Diplomacy::Manager::RestoreSession(statement);
            GameCore::Diplomacy::Manager::Process();
        } else {
            delete statement;
        }
        return;
    }

    GameCore::Diplomacy::Manager::ProcessSession(
        m_id, m_eCommand, m_eFromPlayer, m_kValues);
    if (members != GameCore::Diplomacy::Session::MemberTypes::Type::HUMAN_VS_HUMAN &&
        m_eCommand == GameCore::Diplomacy::Session::CommandTypes::Type::CLOSE &&
        GameCore::Player::Processor::GetActiveHumanPlayerCount() == 0) {
        GameCore::Game::GetInstance().Update();
    }
}

// Linux XP2 RVA 0x2d22b90
void DiplomacySession::PutInBufferBody(Serialization::OStream& kStream) const {
    kStream << m_id;
    Serialization::EnumToStream(kStream, m_eCommand);
    Serialization::EnumToStream(kStream, m_eFromPlayer);
    Data::operator<<(kStream, m_kValues);
    Data::operator<<(kStream, m_kStatement);
}

// Linux XP2 RVA 0x2d22be0
void DiplomacySession::SetFromBufferBody(Serialization::IStream& kStream) {
    kStream >> m_id;
    Serialization::EnumFromStream(kStream, m_eCommand);
    Serialization::EnumFromStream(kStream, m_eFromPlayer);
    Data::operator>>(kStream, m_kValues);
    Data::operator>>(kStream, m_kStatement);
}

// Linux XP2 RVA 0x2d22c80
const char * DiplomacySession::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d22cf0
BaseMessage* DiplomacySession::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h",
                31, 51, 0) DiplomacySession();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d22c30
void DiplomacySession::DebugPrintBody(char* buffer, size_t size) const {
    const char* name = Diplomacy::Manager::GetKeyName(uint(m_eCommand));
    Platform::snprintf(buffer, size, "Type=%s (%d), FromPlayer=%d", name ? name : "Unknown", m_eCommand, m_eFromPlayer);
}

} // namespace GameCore::Messages

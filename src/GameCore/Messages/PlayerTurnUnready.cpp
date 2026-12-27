#include "Platform/String.hpp"
#include "GameCore/Messages/PlayerTurnUnready.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Platform/Logging.hpp"
#include "Platform/String.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"

// Linux XP2 RVA 0x2d28520
bool GameCore::Messages::PlayerTurnUnready::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28140
PlayerTurnUnready::PlayerTurnUnready()
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d28170
PlayerTurnUnready::PlayerTurnUnready(GameCore::PlayerTypes ePlayer)
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(ePlayer) {}

const char* PlayerTurnUnready::ms_szIntanceName = "PlayerTurnUnready";

// Linux XP2 RVA 0x2d284b0
const char * PlayerTurnUnready::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d284e0
BaseMessage* PlayerTurnUnready::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.h",
                28, 51, 0) PlayerTurnUnready();
}

// Linux XP2 RVA 0x2d281c0
void PlayerTurnUnready::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) > 63) return;

    GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(m_ePlayer);
    if (player.CanUnreadyTurn()) {
        if (!GameCore::Player::Processor::RequestTurnUnready(
                player, GameCore::Events::TurnRequest::RequestSubTypes::MESSAGE_UNREADY)) {
            return;
        }

        GameCore::Player::Processor::SetTurnComplete(
            player, false, GameCore::Events::TurnRequest::RequestSubTypes::NONE);
        GameCore::Player::Processor::SetTurnActive(player, true);

        if (player.GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x1100e2cbu),
                static_cast<int>(player.GetID()));
        } else {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x24e93f28u),
                static_cast<int>(player.GetID()));
        }
        return;
    }

    unsigned long long loggingEnabled = 1;
    unsigned long long loggingOptions = 1;
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::DateTime time;
        char message[0x117];
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

        uint eventLength = Platform::vscprintf_dargs(
            "PlayerTurnReady: Unable to unready player %i's turn.\r\n",
            static_cast<int>(m_ePlayer));
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        eventLength += timeLength;
        if (eventLength >= 0x118) {
            const uint allocationSize = eventLength + 1;
            const unsigned long long bufferSize = allocationSize;
            char* event = static_cast<char*>(Platform::Malloc(
                bufferSize,
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.cpp",
                0x4c, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                bufferSize,
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.cpp",
                0x4c, 3, 0));
            Platform::memset(event, 0, bufferSize);
            Platform::memset(fullMessage, 0, bufferSize);
            Platform::snprintf(
                event, eventLength,
                "PlayerTurnReady: Unable to unready player %i's turn.\r\n",
                static_cast<int>(m_ePlayer));
            Platform::strncat(fullMessage, message, eventLength);
            Platform::strncat(fullMessage, event, eventLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, eventLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(
                event, sizeof(event),
                "PlayerTurnReady: Unable to unready player %i's turn.\r\n",
                static_cast<int>(m_ePlayer));
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug.log", message, eventLength);
        }
    } else {
        char message[0x117];
        const int eventLength = Platform::snprintf(
            message, sizeof(message),
            "PlayerTurnReady: Unable to unready player %i's turn.\r\n",
            static_cast<int>(m_ePlayer));
        Platform::LogEvent(L"net_message_debug.log", message, eventLength);
    }
}

// Linux XP2 RVA 0x2d28470
void PlayerTurnUnready::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
}

// Linux XP2 RVA 0x2d28480
void PlayerTurnUnready::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
}

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d281b0
void GameCore::Messages::PlayerTurnUnready::Init(GameCore::PlayerTypes value) { this->m_ePlayer = value; }

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28490
void PlayerTurnUnready::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i", m_ePlayer);
}

} // namespace GameCore::Messages

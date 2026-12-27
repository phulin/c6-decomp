#include "GameCore/Messages/PlayerTurnComplete.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/TurnRequest/RequestSubTypes.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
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
#include "au/GameCore/Messages/PlayerTurnComplete.cpp.h"

// Linux XP2 RVA 0x2d28130
bool GameCore::Messages::PlayerTurnComplete::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerTurnComplete::ms_szIntanceName = "PlayerTurnComplete";

// Linux XP2 RVA 0x2d27a80
PlayerTurnComplete::PlayerTurnComplete()
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER),
      m_eReason(Reason::NONE) {}

// Linux XP2 RVA 0x2d27ac0
PlayerTurnComplete::PlayerTurnComplete(GameCore::PlayerTypes ePlayer)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_eReason(Reason::NONE) {}

// Linux XP2 RVA 0x2d27b00
PlayerTurnComplete::PlayerTurnComplete(GameCore::PlayerTypes ePlayer, Reason eReason)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_eReason(eReason) {}

// Linux XP2 RVA 0x2d27b40
void PlayerTurnComplete::Init(GameCore::PlayerTypes ePlayer, Reason eReason) {
    m_ePlayer = ePlayer;
    m_eReason = eReason;
}

// Linux XP2 RVA 0x2d27b50
void PlayerTurnComplete::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) <= 0x3f) {

        GameCore::Player::Instance& player =
            GameCore::Context::Globals::GetPlayer(m_ePlayer);
        GameCore::Game::Instance& game = GameCore::Game::GetInstance();
        if (player.IsHuman() && game.IsPaused()) {
            unsigned long long loggingEnabled = 1;
            unsigned long long loggingOptions = 1;
            Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
            if (loggingEnabled) {
                Platform::DateTime time;
                char message[0x117];
                Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

                uint eventLength = Platform::vscprintf_dargs(
                    "PlayerTurnComplete ignored due to game paused.\r\n");
                const uint timeLength = Platform::snprintf(
                    message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
                    time.Month, time.Day, time.Hour, time.Minute, time.Second);
                eventLength += timeLength;
                if (eventLength >= 0x118) {
                    const uint allocationSize = eventLength + 1;
                    const unsigned long long bufferSize = allocationSize;
                    char* event = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.cpp",
                        0x49, 3, 0));
                    char* fullMessage = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.cpp",
                        0x49, 3, 0));
                    Platform::memset(event, 0, bufferSize);
                    Platform::memset(fullMessage, 0, bufferSize);
                    Platform::snprintf(
                        event, eventLength,
                        "PlayerTurnComplete ignored due to game paused.\r\n");
                    Platform::strncat(fullMessage, message, eventLength);
                    Platform::strncat(fullMessage, event, eventLength);
                    Platform::LogEvent(L"net_message_debug.log", fullMessage, eventLength);
                    Platform::Free(event);
                    Platform::Free(fullMessage);
                } else {
                    char event[0x100];
                    Platform::snprintf(
                        event, sizeof(event),
                        "PlayerTurnComplete ignored due to game paused.\r\n");
                    Platform::strncat(message, event, 0x117 - timeLength);
                    Platform::LogEvent(L"net_message_debug.log", message, eventLength);
                }
            } else {
                char message[0x117];
                const int eventLength = Platform::snprintf(
                    message, sizeof(message),
                    "PlayerTurnComplete ignored due to game paused.\r\n");
                Platform::LogEvent(L"net_message_debug.log", message, eventLength);
            }

            GameCore::Reporting::Event::Send(
                0xa7b85261u,
                static_cast<int>(player.GetID()));
        } else if (GameCore::Player::Processor::IsTurnComplete(player)) {
            unsigned long long loggingEnabled = 1;
            unsigned long long loggingOptions = 1;
            Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
            if (loggingEnabled) {
                Platform::DateTime time;
                char message[0x117];
                Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

                uint eventLength = Platform::vscprintf_dargs(
                    "PlayerTurnComplete ignored because player %i is already turn complete.\r\n",
                    static_cast<int>(player.GetID()));
                const uint timeLength = Platform::snprintf(
                    message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
                    time.Month, time.Day, time.Hour, time.Minute, time.Second);
                eventLength += timeLength;
                if (eventLength >= 0x118) {
                    const uint allocationSize = eventLength + 1;
                    const unsigned long long bufferSize = allocationSize;
                    char* event = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.cpp",
                        0x51, 3, 0));
                    char* fullMessage = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.cpp",
                        0x51, 3, 0));
                    Platform::memset(event, 0, bufferSize);
                    Platform::memset(fullMessage, 0, bufferSize);
                    Platform::snprintf(
                        event, eventLength,
                        "PlayerTurnComplete ignored because player %i is already turn complete.\r\n",
                        static_cast<int>(player.GetID()));
                    Platform::strncat(fullMessage, message, eventLength);
                    Platform::strncat(fullMessage, event, eventLength);
                    Platform::LogEvent(L"net_message_debug.log", fullMessage, eventLength);
                    Platform::Free(event);
                    Platform::Free(fullMessage);
                } else {
                    char event[0x100];
                    Platform::snprintf(
                        event, sizeof(event),
                        "PlayerTurnComplete ignored because player %i is already turn complete.\r\n",
                        static_cast<int>(player.GetID()));
                    Platform::strncat(message, event, 0x117 - timeLength);
                    Platform::LogEvent(L"net_message_debug.log", message, eventLength);
                }
            } else {
                char message[0x117];
                const int eventLength = Platform::snprintf(
                    message, sizeof(message),
                    "PlayerTurnComplete ignored because player %i is already turn complete.\r\n",
                    static_cast<int>(player.GetID()));
                Platform::LogEvent(L"net_message_debug.log", message, eventLength);
            }
        } else {
            GameCore::Player::Processor::SetTurnComplete(player, true, m_eReason);
            GameCore::Game::GetInstance().Update();
            if (player.IsTurnActive()) {
                GameCore::Game::GetInstance().Update();
            }
        }
    }
}

// Linux XP2 RVA 0x2d28000
void PlayerTurnComplete::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
    Serialization::EnumToStream(kStream, m_eReason);
}

// Linux XP2 RVA 0x2d28030
void PlayerTurnComplete::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
    Serialization::EnumFromStream(kStream, m_eReason);
}

// Linux XP2 RVA 0x2d28080
const char * PlayerTurnComplete::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d280f0
BaseMessage* PlayerTurnComplete::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.h",
                31, 51, 0) PlayerTurnComplete();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28060
void PlayerTurnComplete::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, eReason=0x%08x", m_ePlayer, m_eReason);
}

} // namespace GameCore::Messages

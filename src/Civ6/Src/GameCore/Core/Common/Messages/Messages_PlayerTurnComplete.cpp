#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyAction.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacySession.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyStatement.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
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

// Linux XP2 RVA 0x2d27b00
PlayerTurnComplete::PlayerTurnComplete(GameCore::PlayerTypes ePlayer, Reason eReason)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_eReason(eReason) {}

// Linux XP2 RVA 0x2d27b50
void PlayerTurnComplete::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) <= 0x3f) {

        GameCore::Player::Instance& player =
            GameCore::Context::Globals::GetPlayer(m_ePlayer);
        GameCore::Game::Instance& game = GameCore::Game::GetInstance();
        if (player.IsHuman() && game.IsPaused()) {
            std::uint64_t loggingEnabled = 1;
            std::uint64_t loggingOptions = 1;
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
                    const std::uint64_t bufferSize = allocationSize;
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
            std::uint64_t loggingEnabled = 1;
            std::uint64_t loggingOptions = 1;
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
                    const std::uint64_t bufferSize = allocationSize;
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

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28060
void PlayerTurnComplete::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, eReason=0x%08x", m_ePlayer, m_eReason);
}

} // namespace GameCore::Messages

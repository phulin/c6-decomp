#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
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
#include "au/GameCore/Messages/PlayerTurnUnready.cpp.h"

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

// Linux XP2 RVA 0x2d281c0
void PlayerTurnUnready::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) >= 64) return;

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
                0x1100e2cbu,
                static_cast<int>(player.GetID()));
        } else {
            GameCore::Reporting::Event::Send(
                0x24e93f28u,
                static_cast<int>(player.GetID()));
        }
        return;
    }

    std::uint64_t loggingEnabled = 1;
    std::uint64_t loggingOptions = 1;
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
            const std::uint64_t bufferSize = allocationSize;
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

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28490
void PlayerTurnUnready::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i", m_ePlayer);
}

} // namespace GameCore::Messages

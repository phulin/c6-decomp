#include "GameCore/Messages/GameUpdate.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/ActionTypes.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "Platform/Memory.hpp"
#include "Platform/Logging.hpp"
#include "Platform/String.hpp"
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
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Messages/GameUpdate.cpp.h"

namespace Serialization {
OStream& operator<<(OStream& stream, const GameCore::PlayerTypes& player);
IStream& operator>>(IStream& stream, GameCore::PlayerTypes& player);
}

// Linux XP2 RVA 0x2d237d0
bool GameCore::Messages::GameUpdate::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d233d0
GameUpdate::GameUpdate()
    : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d23400
GameUpdate::GameUpdate(GameCore::PlayerTypes eFrom,
                       bool m_bInitialTurnProcessing, uint uiPasses)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(eFrom, m_bInitialTurnProcessing, uiPasses);
}

// Linux XP2 RVA 0x2d23450
void GameUpdate::Init(GameCore::PlayerTypes eFrom,
                      bool bInitialTurnProcessing, uint uiPasses) {
    m_eFrom = eFrom;
    m_uiPasses = uiPasses > 1 ? uiPasses : 1;
    m_bInitialTurnProcessing = bInitialTurnProcessing;
}

// Linux XP2 RVA 0x2d23470
void GameUpdate::Execute() const {
    uint passes = m_uiPasses;
    if (GameCore::Game::Processor::NeedsTurnAdvance() &&
        !m_bInitialTurnProcessing) {
        goto logIgnoredUpdate;
    }

    while (passes != 0) {
        GameCore::Game::GetInstance().Update();
        --passes;
    }
    goto updateProcessed;

logIgnoredUpdate:
    {
        unsigned long long loggingEnabled = 1;
        unsigned long long loggingOptions = 1;
        Platform::DateTime time;
        char message[0x117];
        Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
        if (loggingEnabled) {
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

            uint messageLength = Platform::vscprintf_dargs(
                "GameUpdate (Ignored): Received non-initial turn processing game update while outside a game turn.\r\n");
            const uint timeLength = Platform::snprintf(
                message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
                time.Month, time.Day, time.Hour, time.Minute, time.Second);
            messageLength += timeLength;
            if (messageLength >= 0x118) {
                const uint allocationSize = messageLength + 1;
                const unsigned long long bufferSize = allocationSize;
                char* event = static_cast<char*>(Platform::Malloc(
                    bufferSize,
                    "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.cpp",
                    0x50, 3, 0));
                char* fullMessage = static_cast<char*>(Platform::Malloc(
                    bufferSize,
                    "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.cpp",
                    0x50, 3, 0));
                Platform::memset(event, 0, bufferSize);
                Platform::memset(fullMessage, 0, bufferSize);
                Platform::snprintf(
                    event, messageLength,
                    "GameUpdate (Ignored): Received non-initial turn processing game update while outside a game turn.\r\n");
                Platform::strncat(fullMessage, message, messageLength);
                Platform::strncat(fullMessage, event, messageLength);
                Platform::LogEvent(L"net_message_debug.log", fullMessage, messageLength);
                Platform::Free(event);
                Platform::Free(fullMessage);
            } else {
                char event[0x100];
                Platform::snprintf(
                    event, sizeof(event),
                    "GameUpdate (Ignored): Received non-initial turn processing game update while outside a game turn.\r\n");
                Platform::strncat(message, event, 0x117 - timeLength);
                Platform::LogEvent(L"net_message_debug.log", message, messageLength);
            }
        } else {
            const int messageLength = Platform::snprintf(
                message, sizeof(message),
                "GameUpdate (Ignored): Received non-initial turn processing game update while outside a game turn.\r\n");
            Platform::LogEvent(L"net_message_debug.log", message,
                               static_cast<unsigned int>(messageLength));
        }
    }

updateProcessed:
    GameCore::Context::Globals::GetEngineUtility()->ActionProcessed(
        GameCore::ActionTypes::ACTION_GAME_UPDATE);
}

const char* GameUpdate::ms_szIntanceName = "GameUpdate";

// Linux XP2 RVA 0x2d23760
const char * GameUpdate::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d236b0
void GameUpdate::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::operator<<(kStream, m_eFrom);
    kStream << m_uiPasses;
    kStream << m_bInitialTurnProcessing;
}

// Linux XP2 RVA 0x2d236f0
void GameUpdate::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::operator>>(kStream, m_eFrom);
    kStream >> m_uiPasses;
    kStream >> m_bInitialTurnProcessing;
}

// Linux XP2 RVA 0x2d23790
BaseMessage* GameUpdate::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h",
                27, 51, 0) GameUpdate();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d23730
void GameUpdate::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "From=%i, Passes=%d, InitialTurnProcessing=%i", m_eFrom, m_uiPasses, m_bInitialTurnProcessing);
}

} // namespace GameCore::Messages

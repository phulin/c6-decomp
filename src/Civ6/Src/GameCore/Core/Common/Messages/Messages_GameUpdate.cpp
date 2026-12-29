#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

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
        std::uint64_t loggingEnabled = 1;
        std::uint64_t loggingOptions = 1;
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
                const std::uint64_t bufferSize = allocationSize;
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

// Linux XP2 RVA 0x2d23730
void GameUpdate::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "From=%i, Passes=%d, InitialTurnProcessing=%i", m_eFrom, m_uiPasses, m_bInitialTurnProcessing);
}

// Linux XP2 RVA 0x2d23450
void GameUpdate::Init(GameCore::PlayerTypes eFrom,
                      bool bInitialTurnProcessing, uint uiPasses) {
    m_eFrom = eFrom;
    m_uiPasses = uiPasses > 1 ? uiPasses : 1;
    m_bInitialTurnProcessing = bInitialTurnProcessing;
}

} // namespace GameCore::Messages

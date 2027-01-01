#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameUpdate.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Platform/Common/Platform_Log.h"

#include "CivTech/Libs/Platform/Common/Platform_String.h"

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

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Common\Messages\Messages_GameUpdate.cpp)", "Core/Common/Messages/Messages_GameUpdate.cpp");

namespace Serialization {

OStream& operator<<(OStream& stream, const GameCore::PlayerTypes& player);

IStream& operator>>(IStream& stream, GameCore::PlayerTypes& player);

} // namespace Serialization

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
    uint uiPasses = m_uiPasses;
#ifdef _MSC_VER
    if (GameCore::Game::IsInstanced())
#endif
    {
        if (!GameCore::Game::Processor::NeedsTurnAdvance() || m_bInitialTurnProcessing) {
            while (uiPasses--) {
                GameCore::Game::GetInstance().Update();
            }
        } else {
            LOG_EVENT(L"net_message_debug.log", kSourceFile, C6_SOURCE_LINE(82, 80),
                      "GameUpdate (Ignored): Received non-initial turn processing game update while outside a game turn.\r\n");
        }
    }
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

} // namespace GameCore::Messages

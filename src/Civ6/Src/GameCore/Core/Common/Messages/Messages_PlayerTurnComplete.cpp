#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnComplete.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"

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

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Platform/Common/Platform_Log.h"

#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Common\Messages\Messages_PlayerTurnComplete.cpp)", "Core/Common/Messages/Messages_PlayerTurnComplete.cpp");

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

// Linux XP2 RVA 0x2d27b40
void PlayerTurnComplete::Init(GameCore::PlayerTypes ePlayer, Reason eReason) {
    m_ePlayer = ePlayer;
    m_eReason = eReason;
}

// Linux XP2 RVA 0x2d27b50
void PlayerTurnComplete::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) < 64) {
        auto* pkPlayer = GameCore::Context::Globals::FindPlayer(m_ePlayer);
        if (!pkPlayer) return;
        GameCore::Player::Instance& player = *pkPlayer;
        GameCore::Game::Instance& game = GameCore::Game::GetInstance();
        if (player.IsHuman() && game.IsPaused()) {
            LOG_EVENT(L"net_message_debug.log", kSourceFile, C6_SOURCE_LINE(74, 73),
                      "PlayerTurnComplete ignored due to game paused.\r\n");

#ifdef _MSC_VER
            GameCore::Reporting::Event::Send(
                0xa7b85261u,
                static_cast<int>(m_ePlayer));
#else
            GameCore::Reporting::Event::Send(
                0xa7b85261u,
                static_cast<int>(player.GetID()));
#endif
        } else if (GameCore::Player::Processor::IsTurnComplete(player)) {
#ifdef _MSC_VER
            LOG_EVENT(L"net_message_debug.log", kSourceFile, C6_SOURCE_LINE(82, 81),
                      "PlayerTurnComplete ignored because player %i is already turn complete.\r\n", static_cast<int>(m_ePlayer));
#else
            LOG_EVENT(L"net_message_debug.log", kSourceFile, C6_SOURCE_LINE(82, 81),
                      "PlayerTurnComplete ignored because player %i is already turn complete.\r\n", static_cast<int>(player.GetID()));
#endif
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

// Linux XP2 RVA 0x2d28060
void PlayerTurnComplete::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, eReason=0x%08x", m_ePlayer, m_eReason);
}

PlayerTurnComplete::PlayerTurnComplete(GameCore::PlayerTypes ePlayer)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_eReason(Reason::NONE) {}

} // namespace GameCore::Messages

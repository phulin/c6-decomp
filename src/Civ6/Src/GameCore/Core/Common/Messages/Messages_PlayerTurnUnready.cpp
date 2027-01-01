#include "CivTech/Libs/Platform/Common/Platform_String.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerTurnUnready.h"

#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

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

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/Platform/Common/Platform_Log.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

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

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(Core\Common\Messages\Messages_PlayerTurnUnready.cpp)", "Core/Common/Messages/Messages_PlayerTurnUnready.cpp");

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28140
PlayerTurnUnready::PlayerTurnUnready()
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d28170
PlayerTurnUnready::PlayerTurnUnready(GameCore::PlayerTypes ePlayer)
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(ePlayer) {}

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d281b0
void GameCore::Messages::PlayerTurnUnready::Init(GameCore::PlayerTypes value) { this->m_ePlayer = value; }

namespace GameCore::Messages {

const char* PlayerTurnUnready::ms_szIntanceName = "PlayerTurnUnready";

// Linux XP2 RVA 0x2d281c0
void PlayerTurnUnready::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) >= 64) return;

    auto* player = GameCore::Context::Globals::FindPlayer(m_ePlayer);
    if (player && player->CanUnreadyTurn()) {
        if (GameCore::Player::Processor::RequestTurnUnready(
                *player, GameCore::Events::TurnRequest::RequestSubTypes::MESSAGE_UNREADY)) {
            GameCore::Player::Processor::SetTurnComplete(
                *player, false, GameCore::Events::TurnRequest::RequestSubTypes::NONE);
            GameCore::Player::Processor::SetTurnActive(*player, true);

            if (player->GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
                GameCore::Reporting::Event::Send(
                    0x1100e2cbu,
                    static_cast<int>(player->GetID()));
            } else {
                GameCore::Reporting::Event::Send(
                    0x24e93f28u,
                    static_cast<int>(player->GetID()));
            }
        }
    } else {
        LOG_EVENT(L"net_message_debug.log", kSourceFile, 76,
                  "PlayerTurnReady: Unable to unready player %i's turn.\r\n", static_cast<int>(m_ePlayer));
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

// Linux XP2 RVA 0x2d28490
void PlayerTurnUnready::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i", m_ePlayer);
}

} // namespace GameCore::Messages

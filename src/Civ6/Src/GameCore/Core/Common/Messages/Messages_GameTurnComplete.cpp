#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameTurnComplete.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.parts/BaseMessage.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Definitions.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "au/GameCore/Messages/GameTurnComplete.cpp.h"

// Linux XP2 RVA 0x2d233c0
bool GameCore::Messages::GameTurnComplete::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* GameTurnComplete::ms_szIntanceName = "GameTurnComplete";

// Linux XP2 RVA 0x2d23230
GameTurnComplete::GameTurnComplete()
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d23260
GameTurnComplete::GameTurnComplete(GameCore::PlayerTypes ePlayer)
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(ePlayer) {}

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d232b0
void GameCore::Messages::GameTurnComplete::Execute() const {
    if (GameCore::Game::Processor::NeedsTurnAdvance() ||
        static_cast<unsigned int>(m_ePlayer) > 0x3f) {
        return;
    }

    GameCore::Player::Instance& player = GameCore::Context::Globals::GetPlayer(m_ePlayer);
    GameCore::Player::Processor::SetGameTurnComplete(player, true);
    GameCore::Game::GetInstance().Update();
    if (player.IsTurnActive()) {
        GameCore::Game::GetInstance().Update();
    }
}

// Linux XP2 RVA 0x2d23310
void GameCore::Messages::GameTurnComplete::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
}

// Linux XP2 RVA 0x2d23320
void GameCore::Messages::GameTurnComplete::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d23330
void GameTurnComplete::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i", m_ePlayer);
}

} // namespace GameCore::Messages

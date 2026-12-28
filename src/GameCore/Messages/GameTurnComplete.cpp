#include "Platform/String.hpp"
#include "GameCore/Messages/GameTurnComplete.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/Context/Globals.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Processor.hpp"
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
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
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

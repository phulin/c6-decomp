#include "Platform/String.hpp"
#include "GameCore/Messages/PlayerRetire.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/Context/Globals.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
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
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
#include "au/GameCore/Messages/PlayerRetire.cpp.h"

// Linux XP2 RVA 0x2d27110
bool GameCore::Messages::PlayerRetire::GetUnreadiesTurn() const {
    return false;
}

namespace GameCore::Messages {

const char* PlayerRetire::ms_szIntanceName = "PlayerRetire";

// Linux XP2 RVA 0x2d270a0
const char * PlayerRetire::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d26fb0
PlayerRetire::PlayerRetire()
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x2d26fe0
PlayerRetire::PlayerRetire(GameCore::PlayerTypes ePlayer)
    : BaseMessage(HashValue, GetInstanceName()), m_ePlayer(ePlayer) {}

// Linux XP2 RVA 0x2d270d0
BaseMessage* PlayerRetire::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerRetire.h",
                28, 51, 0) PlayerRetire();
}

// Linux XP2 RVA 0x2d27030
void PlayerRetire::Execute() const {
    if (static_cast<unsigned int>(m_ePlayer) <=
        static_cast<unsigned int>(GameCore::PlayerTypes::BARBARIAN_PLAYER)) {
        GameCore::Context::Globals::GetGame()->GetVictoryManager().RetirePlayer(m_ePlayer);
    }
}

// Linux XP2 RVA 0x2d27060
void PlayerRetire::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
}

// Linux XP2 RVA 0x2d27070
void PlayerRetire::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
}

} // namespace GameCore::Messages

// Linux XP2 RVA 0x2d27020
void GameCore::Messages::PlayerRetire::Init(GameCore::PlayerTypes value) { this->m_ePlayer = value; }

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d27080
void PlayerRetire::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i", m_ePlayer);
}

} // namespace GameCore::Messages

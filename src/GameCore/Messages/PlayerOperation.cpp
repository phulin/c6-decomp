#include "AutoVariableString.hpp"
#include "Platform/String.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/Enum.inl"
#include "au/GameCore/Messages/PlayerOperation.cpp.h"

// Linux XP2 RVA 0x2d26fa0
bool GameCore::Messages::PlayerOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* PlayerOperation::ms_szIntanceName = "PlayerOperation";

// Linux XP2 RVA 0x2d26c90
PlayerOperation::PlayerOperation()
    : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d26ce0
PlayerOperation::PlayerOperation(
    GameCore::PlayerTypes ePlayer,
    const GameCore::Player::Operations::Request& kRequest)
    : BaseMessage(HashValue, GetInstanceName()) {
    Init(ePlayer, kRequest);
}

// Linux XP2 RVA 0x2d26d60
void PlayerOperation::Init(
    GameCore::PlayerTypes ePlayer,
    const GameCore::Player::Operations::Request& kRequest) {
    m_ePlayer = ePlayer;
    m_kRequest = kRequest;
}

// Linux XP2 RVA 0x2d26d70
void PlayerOperation::Execute() const {
    GameCore::Player::Operations::Manager::Process(m_ePlayer, m_kRequest);
}

// Linux XP2 RVA 0x2d26d80
void PlayerOperation::PutInBufferBody(Serialization::OStream& kStream) const {
    Serialization::EnumToStream(kStream, m_ePlayer);
    ::operator<<(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d26db0
void PlayerOperation::SetFromBufferBody(Serialization::IStream& kStream) {
    Serialization::EnumFromStream(kStream, m_ePlayer);
    ::operator>>(kStream, m_kRequest);
}

// Linux XP2 RVA 0x2d26ee0
const char * PlayerOperation::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d26f30
BaseMessage* PlayerOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h",
                28, 51, 0) PlayerOperation();
}

} // namespace GameCore::Messages

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d26de0
void PlayerOperation::DebugPrintBody(char* buffer, size_t size) const {
    Platform::snprintf(buffer, size, "ePlayer=%i, %s", m_ePlayer,
                       Player::Operations::Manager::toString(m_kRequest).c_str());
}

} // namespace GameCore::Messages

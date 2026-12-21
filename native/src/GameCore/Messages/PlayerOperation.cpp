#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d26fa0
bool GameCore::Messages::PlayerOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* PlayerOperation::ms_szIntanceName = "PlayerOperation";

// Linux XP2 RVA 0x2d26c90
PlayerOperation::PlayerOperation()
    : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d26ee0
const char * PlayerOperation::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d26f30
BaseMessage* PlayerOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h",
                28, 51, 0) PlayerOperation();
}

} // namespace GameCore::Messages

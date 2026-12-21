#include "GameCore/Messages/CityCommand.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Messages/BaseMessage.inl"

// Linux XP2 RVA 0x2d21440
bool GameCore::Messages::CityCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CityCommand::ms_szIntanceName = "CityCommand";

// Linux XP2 RVA 0x2d21010
CityCommand::CityCommand() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21350
const char * CityCommand::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d213d0
BaseMessage* CityCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h",
                28, 51, 0) CityCommand();
}

} // namespace GameCore::Messages

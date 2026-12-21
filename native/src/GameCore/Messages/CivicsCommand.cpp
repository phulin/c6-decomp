#include "GameCore/Messages/CivicsCommand.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "GameCore/PlayerCulture/Reflection/SlotValuePair.hpp"
#include "Types/Vector.inl"

// Linux XP2 RVA 0x2d22180
bool GameCore::Messages::CivicsCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CivicsCommand::ms_szIntanceName = "CivicsCommand";

// Linux XP2 RVA 0x2d21990
CivicsCommand::CivicsCommand() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21fd0
const char * CivicsCommand::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d22110
BaseMessage* CivicsCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CivicsCommand.h",
                41, 51, 0) CivicsCommand();
}

} // namespace GameCore::Messages

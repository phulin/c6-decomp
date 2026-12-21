#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d21910
bool GameCore::Messages::CityOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* CityOperation::ms_szIntanceName = "CityOperation";

// Linux XP2 RVA 0x2d215b0
CityOperation::CityOperation() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d21840
const char * CityOperation::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d218a0
BaseMessage* CityOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h",
                28, 51, 0) CityOperation();
}

} // namespace GameCore::Messages

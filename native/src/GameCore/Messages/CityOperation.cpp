#include "GameCore/Messages/CityOperation.hpp"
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

// Linux XP2 RVA 0x2d21840
const char * CityOperation::GetInstanceName() {
    return "CityOperation";
}

// Linux XP2 RVA 0x2d218a0
GameCore::Messages::BaseMessage * CityOperation::CreateMessage() { return new CityOperation(); }

} // namespace GameCore::Messages

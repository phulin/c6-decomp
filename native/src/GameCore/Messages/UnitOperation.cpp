#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d28e00
bool GameCore::Messages::UnitOperation::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d28cc0
const char * UnitOperation::GetInstanceName() { return "UnitOperation"; }

// Linux XP2 RVA 0x2d28d90
GameCore::Messages::BaseMessage * UnitOperation::CreateMessage() { return new UnitOperation(); }

} // namespace GameCore::Messages

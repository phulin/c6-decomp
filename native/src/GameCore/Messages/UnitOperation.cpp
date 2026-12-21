#include "GameCore/Messages/UnitOperation.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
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

const char* UnitOperation::ms_szIntanceName = "UnitOperation";

// Linux XP2 RVA 0x2d28970
UnitOperation::UnitOperation() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d28cc0
const char * UnitOperation::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d28d90
BaseMessage* UnitOperation::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitOperation.h",
                29, 51, 0) UnitOperation();
}

} // namespace GameCore::Messages

#include "GameCore/Messages/UnitCommand.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2d28870
bool GameCore::Messages::UnitCommand::GetUnreadiesTurn() const {
    return true;
}

namespace GameCore::Messages {

const char* UnitCommand::ms_szIntanceName = "UnitCommand";

// Linux XP2 RVA 0x2d285c0
UnitCommand::UnitCommand() : BaseMessage(HashValue, GetInstanceName()) {}

// Linux XP2 RVA 0x2d287d0
const char * UnitCommand::GetInstanceName() { return ms_szIntanceName; }

// Linux XP2 RVA 0x2d28800
BaseMessage* UnitCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitCommand.h",
                29, 51, 0) UnitCommand();
}

} // namespace GameCore::Messages

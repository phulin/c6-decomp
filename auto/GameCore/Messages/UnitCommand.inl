#pragma once
#include "GameCore/Messages/UnitCommand.hpp"
#include "Platform/String.hpp"
#include "GameCore/Messages/BaseMessage.inl"
#include "Functions.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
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
#include "Serialization/Functions.hpp"
#include "Serialization/OStream.hpp"
namespace GameCore::Messages {
inline const char * UnitCommand::GetInstanceName() { return ms_szIntanceName; }
}
namespace GameCore::Messages {
inline BaseMessage* UnitCommand::CreateMessage() {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Messages/Messages_UnitCommand.h",
                29, 51, 0) UnitCommand();
}
}

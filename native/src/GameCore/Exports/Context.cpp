#include "GameCore/Exports/Context.hpp"
#include "Data/TypedVariant.hpp"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Exports/Calendar.hpp"
#include "GameCore/Exports/Definitions.hpp"
#include "GameCore/Exports/DiplomacyManager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Interfaces/ICalendar1.hpp"
#include "GameCore/Interfaces/ICityCommands1.hpp"
#include "GameCore/Interfaces/ICityOperations1.hpp"
#include "GameCore/Interfaces/IDefinitions1.hpp"
#include "GameCore/Interfaces/IDiplomacyManager1.hpp"
#include "GameCore/Interfaces/IGame1.hpp"
#include "GameCore/Interfaces/IGameAsynch1.hpp"
#include "GameCore/Interfaces/IGameCapabilities1.hpp"
#include "GameCore/Interfaces/IMap1.hpp"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/Interfaces/IPlayerVisibilityManager1.hpp"
#include "GameCore/Interfaces/IScriptSystemUtility1.hpp"
#include "GameCore/Interfaces/IUnitCommands1.hpp"
#include "GameCore/Interfaces/IUnitOperations1.hpp"
#include "GameCore/Interfaces/IWorldBuilder1.hpp"
#include "GameCore/Interfaces/IYieldManager1.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/CivicsCommand.hpp"
#include "GameCore/Messages/DiplomacyAction.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Messages/DiplomacySession.hpp"
#include "GameCore/Messages/DiplomacyStatement.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Allocator.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7c690
void Context::Free(void * p) {
    Platform::Free(p);
}

// Linux XP2 RVA 0x2c7c6b0
void * Context::Allocate(size_t bytes) {
    return Platform::Malloc(bytes,
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.cpp",
        251, 51, 0);
}

} // namespace GameCore::Exports

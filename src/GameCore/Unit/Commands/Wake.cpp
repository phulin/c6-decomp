#include "GameCore/Unit/Commands/Wake.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Commands/PetTheDog.hpp"
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Wake.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d920e0
GameCore::Unit::Commands::Wake * Wake::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Wake.cpp",
        17, 51, 0) Wake();
}

// Linux XP2 RVA 0x2d92060
void Wake::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d92120
Wake::Wake() {
    m_uiCommandTypeHash = Types::WAKE;
}

// Linux XP2 RVA 0x2d92140
bool Wake::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* pkResults) {
    bool canStart = true;
    if (pkUnit->GetActivityType() == UnitActivityTypes::ACTIVITY_INTERCEPT ||
        pkUnit->GetEspionage().IsEscapingSpy() || pkUnit->IsAutomated() ||
        !pkUnit->IsWaiting()) {
        canStart = false;
    }
    return canStart;
}

// Linux XP2 RVA 0x2d92190
void Wake::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (pkUnit->HasPendingOperations()) Operations::Manager::Edit().Clear(pkUnit);
    Operations::Manager::Edit().SetActivityType(pkUnit, UnitActivityTypes::ACTIVITY_AWAKE);
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

#include "GameCore/Unit/Commands/Cancel.hpp"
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
#include "GameCore/Unit/Commands/Request.hpp"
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
#include "au/GameCore/Unit/Commands/Cancel.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7eff0
GameCore::Unit::Commands::Cancel * Cancel::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Cancel.cpp",
        16, 51, 0) Cancel();
}

// Linux XP2 RVA 0x2d7ef70
void Cancel::Register() {
    Manager{}.Edit().Register(Create());
}

// Linux XP2 RVA 0x2d7f030
Cancel::Cancel() {
    m_uiCommandTypeHash = Types::CANCEL;
}

// Linux XP2 RVA 0x2d7f050
bool Cancel::CanStart(const GameCore::Unit::Instance* pkUnit, const Command& kRequest, bool bIsExclusionTest, ResultsType* kResults) {
    if (!pkUnit->IsAutomated()) {
        if (pkUnit->HasPendingOperations()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d7f080
void Cancel::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    Operations::Manager::Edit().Clear(pkUnit);
    BaseHandler::Start(pkUnit, kCommand);
}

// Linux XP2 RVA 0x2d7f0c0
Request Cancel::MakeRequest() {
    Request request;
    request.eCommand = Manager::Get().GetHandlerIDFromHash(Types::CANCEL);
    return request;
}

} // namespace GameCore::Unit::Commands

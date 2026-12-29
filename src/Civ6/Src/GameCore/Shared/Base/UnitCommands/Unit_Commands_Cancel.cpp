#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Cancel.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PetTheDog.h"
#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Cancel.cpp.h"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d7ef70
void Cancel::Register() {
    Manager{}.Edit().Register(Create());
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

} // namespace GameCore::Unit::Commands

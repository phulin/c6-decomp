#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Unlevy.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "au/GameCore/Unit/Commands/Unlevy.cpp.h"

namespace GameCore::Unit::Commands {

void Unlevy::Register() {
    Manager{}.Edit().Register(Create());
}

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands {

void Unlevy::Start(GameCore::Unit::Instance* pkUnit, const Command& kCommand) {
    if (!pkUnit) return;

    GameCore::Unit::Manager::Edit().ChangeOwner(
        pkUnit, pkUnit->GetOriginalOwner(), false, true, nullptr);
    BaseHandler::Start(pkUnit, kCommand);
}

} // namespace GameCore::Unit::Commands

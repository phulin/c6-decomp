#pragma once

#include "Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands::XP2 {
inline GameCore::Unit::Commands::XP2::NameUnit * NameUnit::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON_UNIT_COMMANDS("XP2_Unit_Commands_NameUnit.cpp"),
        28, 51, 0) NameUnit();
}
}
namespace GameCore::Unit::Commands::XP2 {
inline NameUnit::NameUnit() {
    m_uiCommandTypeHash = Types::NAME_UNIT;
}
}

#pragma once

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
namespace GameCore::Unit::Commands {
inline EnterFormation* EnterFormation::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Formation.cpp"),
        25, 51, 0) EnterFormation();
}
}
namespace GameCore::Unit::Commands {
inline EnterFormation::EnterFormation() {
    m_uiCommandTypeHash = Types::ENTER_FORMATION;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes EnterFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::ENTER_FORMATION);
}
}
namespace GameCore::Unit::Commands {
inline EnterFormation::ClassParameters* EnterFormation::EditParameters(SharedParameters::InstanceRef pkParameters) {
    return static_cast<ClassParameters*>(pkParameters.get());
}
}
namespace GameCore::Unit::Commands {
inline const EnterFormation::ClassParameters* EnterFormation::GetParameters(const SharedParameters::InstanceRef pkParameters) {
    return static_cast<const ClassParameters*>(pkParameters.get());
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
namespace GameCore::Unit::Commands {
inline ExitFormation* ExitFormation::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Formation.cpp"),
        224, 51, 0) ExitFormation();
}
}
namespace GameCore::Unit::Commands {
inline ExitFormation::ExitFormation() {
    m_uiCommandTypeHash = Types::EXIT_FORMATION;
}
}
namespace GameCore::Unit::Commands {
inline GameCore::UnitCommandTypes ExitFormation::GetCommandType() {
    return Manager::Get().GetHandlerIDFromHash(Types::EXIT_FORMATION);
}
}

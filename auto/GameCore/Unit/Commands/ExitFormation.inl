#pragma once
#include "GameCore/Unit/Commands/ExitFormation.hpp"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline ExitFormation* ExitFormation::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.cpp",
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

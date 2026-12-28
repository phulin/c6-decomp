#pragma once
#include "GameCore/Unit/Commands/XP2/NameUnit.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Commands::XP2 {
inline GameCore::Unit::Commands::XP2::NameUnit * NameUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/UnitCommands/XP2_Unit_Commands_NameUnit.cpp",
        28, 51, 0) NameUnit();
}
}
namespace GameCore::Unit::Commands::XP2 {
inline NameUnit::NameUnit() {
    m_uiCommandTypeHash = Types::NAME_UNIT;
}
}

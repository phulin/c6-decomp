#pragma once
#include "GameCore/Unit/Commands/ExecuteScript.hpp"
#include "GameCore/Unit/Commands/ExecuteScript.inl"
#include "Data/VariantSerializationOptions.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Unit/Commands/Request.hpp"
#include "GameCore/Unit/Commands/Command.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameCore/Unit/Commands/Types/TypeHash.hpp"
#include "GameCore/Unit/Commands/Manager.hpp"
#include "Platform/Memory.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "String/BasicT.inl"
namespace GameCore::Unit::Commands {
inline ExecuteScript* ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ExecuteScript.cpp",
        22, 51, 0) ExecuteScript();
}
}
namespace GameCore::Unit::Commands {
inline ExecuteScript::ExecuteScript() {
    m_uiCommandTypeHash = Types::EXECUTE_SCRIPT;
}
}

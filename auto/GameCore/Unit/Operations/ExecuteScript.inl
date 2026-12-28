#pragma once
#include "GameCore/Unit/Operations/ExecuteScript.hpp"
#include "Data/TypedVariantMap.hpp"
#include "Data/VariantSerializationOptions.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "String/BasicU8.hpp"
#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline ExecuteScript * ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExecuteScript.cpp",
        30, 51, 0) ExecuteScript();
}
}
namespace GameCore::Unit::Operations {
inline ExecuteScript::ExecuteScript() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline ExecuteScript::ClassParameters * ExecuteScript::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const ExecuteScript::ClassParameters * ExecuteScript::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}

#pragma once
#include "GameCore/Unit/Operations/MoveToUnit.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/MoveTo.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/ProcessingData.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline MoveToUnit * MoveToUnit::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveToUnit.cpp",
        20, 51, 0) MoveToUnit();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes MoveToUnit::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline MoveToUnit::MoveToUnit() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
namespace GameCore::Unit::Operations {
inline MoveToUnit::ClassParameters * MoveToUnit::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}
}
namespace GameCore::Unit::Operations {
inline const MoveToUnit::ClassParameters * MoveToUnit::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}
}

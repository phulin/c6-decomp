#pragma once
#include "GameCore/Unit/Operations/Disembark.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Node.hpp"
#include "GameCore/Unit/Operations/Operation.hpp"
#include "GameCore/Unit/Operations/StartData.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Unit::Operations {
inline GameCore::Unit::Operations::Disembark * Disembark::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Disembark.cpp",
        17, 51, 0) Disembark();
}
}
namespace GameCore::Unit::Operations {
inline UnitOperationTypes Disembark::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations {
inline Disembark::Disembark() {
    m_uiOperationTypeHash = GetOperationHash();
}
}

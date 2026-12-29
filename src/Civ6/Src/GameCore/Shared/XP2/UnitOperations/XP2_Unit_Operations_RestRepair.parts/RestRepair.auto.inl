#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}

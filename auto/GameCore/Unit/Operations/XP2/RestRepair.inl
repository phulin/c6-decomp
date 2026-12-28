#pragma once
#include "GameCore/Unit/Operations/XP2/RestRepair.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
namespace GameCore::Unit::Operations::XP2 {
inline UnitOperationTypes RestRepair::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}

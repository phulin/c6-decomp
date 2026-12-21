#include "GameCore/Unit/Operations/XP1/SpyStealTechBoost.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dc10f0
void SpyStealTechBoost::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc1120
SpyStealTechBoost * SpyStealTechBoost::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyStealTechBoost.cpp",
        40, 51, 0) SpyStealTechBoost();
}

// Linux XP2 RVA 0x2dc1190
UnitOperationTypes SpyStealTechBoost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc11c0
SpyStealTechBoost::SpyStealTechBoost() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1

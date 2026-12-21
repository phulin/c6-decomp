#include "GameCore/Unit/Operations/XP2/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc6900
void MakeTradeRoute::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc6930
MakeTradeRoute * MakeTradeRoute::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_MakeTradeRoute.cpp",
        37, 51, 0) MakeTradeRoute();
}

// Linux XP2 RVA 0x2dc69a0
UnitOperationTypes MakeTradeRoute::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc69d0
MakeTradeRoute::MakeTradeRoute() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP2

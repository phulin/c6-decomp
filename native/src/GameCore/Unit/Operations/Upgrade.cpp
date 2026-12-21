#include "GameCore/Unit/Operations/Upgrade.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8db0
void Upgrade::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db8de0
Upgrade * Upgrade::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Upgrade.cpp",
        35, 51, 0) Upgrade();
}

// Linux XP2 RVA 0x2db8e20
UnitOperationTypes Upgrade::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2db8e50
Upgrade::Upgrade() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2db8e80
bool Upgrade::CanStart(const Unit::Instance * pkUnit, const Operation & kRequest, const Map::Plot::Instance * pkPlot, bool bIsExclusionTest, ResultsType * pkResults) const {
    return false;
}

// Linux XP2 RVA 0x2db9360
Request Upgrade::MakeRequest() {
    return Request(GetOperationType());
}

} // namespace GameCore::Unit::Operations

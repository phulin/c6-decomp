#include "GameCore/Unit/Operations/Upgrade.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2db8db0
void Upgrade::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2db8de0
Upgrade * Upgrade::Create() {
    return new Upgrade();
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

// Linux XP2 RVA 0x2db9380
Types::TypeHash Upgrade::GetOperationHash() {
    return Types::TypeHash::UPGRADE;
}

} // namespace GameCore::Unit::Operations

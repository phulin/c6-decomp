#include "GameCore/Unit/Operations/LaunchInquisition.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9ffa0
void LaunchInquisition::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2d9ffd0
LaunchInquisition * LaunchInquisition::Create() {
    return new LaunchInquisition();
}

// Linux XP2 RVA 0x2da0010
UnitOperationTypes LaunchInquisition::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da0040
LaunchInquisition::LaunchInquisition() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da03e0
Types::TypeHash LaunchInquisition::GetOperationHash() {
    return Types::TypeHash::LAUNCH_INQUISITION;
}

} // namespace GameCore::Unit::Operations

#include "GameCore/Unit/Operations/XP2/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc5dc0
void CoastalRaid::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc5df0
CoastalRaid * CoastalRaid::Create() {
    return new CoastalRaid();
}

// Linux XP2 RVA 0x2dc5e60
UnitOperationTypes CoastalRaid::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc5e90
CoastalRaid::CoastalRaid() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc68d0
Types::TypeHash CoastalRaid::GetOperationHash() {
    return Types::TypeHash::COASTAL_RAID;
}

} // namespace GameCore::Unit::Operations::XP2

#include "GameCore/Unit/Operations/XP2/RemoveFeature.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc72b0
void RemoveFeature::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc72e0
RemoveFeature * RemoveFeature::Create() {
    return new RemoveFeature();
}

// Linux XP2 RVA 0x2dc7350
UnitOperationTypes RemoveFeature::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc7380
RemoveFeature::RemoveFeature() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dc78b0
Types::TypeHash RemoveFeature::GetOperationHash() {
    return Types::TypeHash::REMOVE_FEATURE;
}

} // namespace GameCore::Unit::Operations::XP2

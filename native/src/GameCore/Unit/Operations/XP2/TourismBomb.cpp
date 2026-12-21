#include "GameCore/Unit/Operations/XP2/TourismBomb.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc9f10
void TourismBomb::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dc9f40
TourismBomb * TourismBomb::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.cpp",
        45, 51, 0) TourismBomb();
}

// Linux XP2 RVA 0x2dc9f80
UnitOperationTypes TourismBomb::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc9fb0
TourismBomb::TourismBomb() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dca760
SharedParameters::InstanceRef TourismBomb::MakeParameters() const {
    return SharedParameters::InstanceRef(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/UnitOperations/XP2_Unit_Operations_TourismBomb.cpp",
        240, 51, 0) ClassParameters());
}

// Linux XP2 RVA 0x2dca9c0
TourismBomb::ClassParameters * TourismBomb::EditParameters(SharedParameters::Instance * pkParameters) const {
    return static_cast<ClassParameters *>(pkParameters);
}

// Linux XP2 RVA 0x2dca9d0
const TourismBomb::ClassParameters * TourismBomb::GetParameters(const SharedParameters::Instance * pkParameters) const {
    return static_cast<const ClassParameters *>(pkParameters);
}

} // namespace GameCore::Unit::Operations::XP2

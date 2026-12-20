#include "GameCore/Unit/Operations/PlantForest.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2da6220
void PlantForest::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2da6250
PlantForest * PlantForest::Create() {
    return new PlantForest();
}

// Linux XP2 RVA 0x2da6290
UnitOperationTypes PlantForest::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2da62c0
PlantForest::PlantForest() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2da6650
Request PlantForest::MakeRequest() {
    return Request(GetOperationType());
}

// Linux XP2 RVA 0x2da6670
Types::TypeHash PlantForest::GetOperationHash() {
    return Types::TypeHash::PLANT_FOREST;
}

} // namespace GameCore::Unit::Operations

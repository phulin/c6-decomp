#include "GameCore/Unit/Operations/XP1/SpyDisruptRocketry.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbaa50
void SpyDisruptRocketry::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbaa80
SpyDisruptRocketry * SpyDisruptRocketry::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyDisruptRocketry.cpp",
        35, 51, 0) SpyDisruptRocketry();
}

// Linux XP2 RVA 0x2dbaaf0
UnitOperationTypes SpyDisruptRocketry::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbab20
SpyDisruptRocketry::SpyDisruptRocketry() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1

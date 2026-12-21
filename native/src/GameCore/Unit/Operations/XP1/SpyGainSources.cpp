#include "GameCore/Unit/Operations/XP1/SpyGainSources.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "Platform/Memory.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbde90
void SpyGainSources::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbdec0
SpyGainSources * SpyGainSources::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyGainSources.cpp",
        31, 51, 0) SpyGainSources();
}

// Linux XP2 RVA 0x2dbdf30
UnitOperationTypes SpyGainSources::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbdf60
SpyGainSources::SpyGainSources() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1

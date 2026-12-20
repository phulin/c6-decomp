#include "GameCore/Unit/Operations/XP1/SpyGainSources.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbde90
void SpyGainSources::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbdec0
SpyGainSources * SpyGainSources::Create() {
    return new SpyGainSources();
}

// Linux XP2 RVA 0x2dbdf30
UnitOperationTypes SpyGainSources::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbdf60
SpyGainSources::SpyGainSources() {
    m_uiOperationTypeHash = GetOperationHash();
}

// Linux XP2 RVA 0x2dbe160
Types::TypeHash SpyGainSources::GetOperationHash() {
    return Types::TypeHash::SPY_GAIN_SOURCES;
}

} // namespace GameCore::Unit::Operations::XP1

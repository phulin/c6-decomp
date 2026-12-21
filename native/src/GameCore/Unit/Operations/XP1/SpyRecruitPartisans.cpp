#include "GameCore/Unit/Operations/XP1/SpyRecruitPartisans.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Unit::Operations::XP1 {

// Linux XP2 RVA 0x2dbf9e0
void SpyRecruitPartisans::Register() {
    Manager::Edit().Register(Create());
}

// Linux XP2 RVA 0x2dbfa10
SpyRecruitPartisans * SpyRecruitPartisans::Create() {
    return new SpyRecruitPartisans();
}

// Linux XP2 RVA 0x2dbfa80
UnitOperationTypes SpyRecruitPartisans::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dbfab0
SpyRecruitPartisans::SpyRecruitPartisans() {
    m_uiOperationTypeHash = GetOperationHash();
}

} // namespace GameCore::Unit::Operations::XP1

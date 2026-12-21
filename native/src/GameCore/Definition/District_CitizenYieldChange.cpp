#include "String/BasicT.inl"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22306f0
void GameCore::Definition::District_CitizenYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2230700
void GameCore::Definition::District_CitizenYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x228e0c0
int32 GameCore::Definition::District_CitizenYieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c3c50
void GameCore::Definition::District_CitizenYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2bf6940
uint32 GameCore::Definition::District_CitizenYieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x2bf6950
int32 GameCore::Definition::District_CitizenYieldChange::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f57d0
void District_CitizenYieldChange::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f57f0
void District_CitizenYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x228fb70
void District_CitizenYieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x228fba0
void District_CitizenYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231bab0
void District_CitizenYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2230690
District_CitizenYieldChange::District_CitizenYieldChange() = default;

// Linux XP2 RVA 0x227b1e0
// Linux XP2 RVA 0x227b210
District_CitizenYieldChange::~District_CitizenYieldChange() = default;

} // namespace GameCore::Definition

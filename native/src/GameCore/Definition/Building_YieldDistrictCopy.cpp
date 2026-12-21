#include "String/BasicT.inl"
#include "GameCore/Definition/Building_YieldDistrictCopy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x2228020
void GameCore::Definition::Building_YieldDistrictCopy::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2286db0
int32 GameCore::Definition::Building_YieldDistrictCopy::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b3720
void GameCore::Definition::Building_YieldDistrictCopy::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee8f0
void Building_YieldDistrictCopy::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21ee910
void Building_YieldDistrictCopy::SetNewYieldType(const char * newYieldType) {
    if (newYieldType) {
        m_NewYieldType = newYieldType;
    } else {
        m_NewYieldType.Empty();
    }
}

// Linux XP2 RVA 0x21ee930
void Building_YieldDistrictCopy::SetOldYieldType(const char * oldYieldType) {
    if (oldYieldType) {
        m_OldYieldType = oldYieldType;
    } else {
        m_OldYieldType.Empty();
    }
}

// Linux XP2 RVA 0x2287cc0
void Building_YieldDistrictCopy::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x2287cf0
void Building_YieldDistrictCopy::SetNewYieldTypeReference(const GameCore::Definition::Yield * newYieldTypeReference) { m_NewYieldTypeReference = newYieldTypeReference; }

// Linux XP2 RVA 0x2287d20
void Building_YieldDistrictCopy::SetOldYieldTypeReference(const GameCore::Definition::Yield * oldYieldTypeReference) { m_OldYieldTypeReference = oldYieldTypeReference; }

// Linux XP2 RVA 0x231b0e0
void Building_YieldDistrictCopy::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2869a70
const GameCore::Definition::Yield * Building_YieldDistrictCopy::GetOldYieldTypeReference() const { return m_OldYieldTypeReference; }

// Linux XP2 RVA 0x2869a80
const GameCore::Definition::Yield * Building_YieldDistrictCopy::GetNewYieldTypeReference() const { return m_NewYieldTypeReference; }

// Linux XP2 RVA 0x2227fa0
Building_YieldDistrictCopy::Building_YieldDistrictCopy() = default;

// Linux XP2 RVA 0x22797c0
// Linux XP2 RVA 0x2279800
Building_YieldDistrictCopy::~Building_YieldDistrictCopy() = default;

} // namespace GameCore::Definition

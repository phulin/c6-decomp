#include "String/BasicT.inl"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20dd9c0
int32 GameCore::Definition::Building_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}

// Linux XP2 RVA 0x2227d00
void GameCore::Definition::Building_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2227d10
void GameCore::Definition::Building_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2286a30
int32 GameCore::Definition::Building_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b3120
void GameCore::Definition::Building_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20dd9b0
const GameCore::Definition::Yield * Building_YieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x21ee650
void Building_YieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ee690
void Building_YieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2287c10
void Building_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231b0c0
void Building_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2227ca0
Building_YieldChange::Building_YieldChange() = default;

// Linux XP2 RVA 0x2279720
// Linux XP2 RVA 0x2279750
Building_YieldChange::~Building_YieldChange() = default;

} // namespace GameCore::Definition

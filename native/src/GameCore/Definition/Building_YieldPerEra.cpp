#include "String/BasicT.inl"
#include "GameCore/Definition/Building_YieldPerEra.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2228390
void GameCore::Definition::Building_YieldPerEra::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22283a0
void GameCore::Definition::Building_YieldPerEra::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2287130
int32 GameCore::Definition::Building_YieldPerEra::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b3a20
void GameCore::Definition::Building_YieldPerEra::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x289c3a0
uint32 GameCore::Definition::Building_YieldPerEra::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x289c3b0
uint32 GameCore::Definition::Building_YieldPerEra::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x289c3c0
int32 GameCore::Definition::Building_YieldPerEra::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eea60
void Building_YieldPerEra::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21eeaa0
void Building_YieldPerEra::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231b110
void Building_YieldPerEra::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2228330
Building_YieldPerEra::Building_YieldPerEra() = default;

// Linux XP2 RVA 0x2279820
// Linux XP2 RVA 0x2279850
Building_YieldPerEra::~Building_YieldPerEra() = default;

} // namespace GameCore::Definition

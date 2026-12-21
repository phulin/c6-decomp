#include "String/BasicT.inl"
#include "GameCore/Definition/Building_YieldChangeBonusWithPower.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2227e80
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2227e90
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2287c50
int32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b3420
void GameCore::Definition::Building_YieldChangeBonusWithPower::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x289c310
uint32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x289c330
int32 GameCore::Definition::Building_YieldChangeBonusWithPower::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee7a0
void Building_YieldChangeBonusWithPower::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ee7e0
void Building_YieldChangeBonusWithPower::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2287c70
void Building_YieldChangeBonusWithPower::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231b0d0
void Building_YieldChangeBonusWithPower::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x289c320
const GameCore::Definition::Yield * Building_YieldChangeBonusWithPower::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2227e20
Building_YieldChangeBonusWithPower::Building_YieldChangeBonusWithPower() = default;

// Linux XP2 RVA 0x2279770
// Linux XP2 RVA 0x22797a0
Building_YieldChangeBonusWithPower::~Building_YieldChangeBonusWithPower() = default;

} // namespace GameCore::Definition

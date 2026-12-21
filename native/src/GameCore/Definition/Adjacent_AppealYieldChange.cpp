#include "String/BasicT.inl"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2220640
void GameCore::Definition::Adjacent_AppealYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2220650
void GameCore::Definition::Adjacent_AppealYieldChange::SetMaximumValue(int32 maximumValue) {
    this->m_MaximumValue = maximumValue;
}

// Linux XP2 RVA 0x2220660
void GameCore::Definition::Adjacent_AppealYieldChange::SetMinimumValue(int32 minimumValue) {
    this->m_MinimumValue = minimumValue;
}

// Linux XP2 RVA 0x2220670
void GameCore::Definition::Adjacent_AppealYieldChange::SetIsUnimproved(bool unimproved) {
    this->m_Unimproved = unimproved;
}

// Linux XP2 RVA 0x2220680
void GameCore::Definition::Adjacent_AppealYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}

// Linux XP2 RVA 0x2282240
int32 GameCore::Definition::Adjacent_AppealYieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22a6b10
void GameCore::Definition::Adjacent_AppealYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2bf6b20
bool GameCore::Definition::Adjacent_AppealYieldChange::IsUnimproved() const {
    return m_Unimproved;
}

// Linux XP2 RVA 0x2bf6b30
uint32 GameCore::Definition::Adjacent_AppealYieldChange::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2bf6b40
int32 GameCore::Definition::Adjacent_AppealYieldChange::GetMinimumValue() const {
    return m_MinimumValue;
}

// Linux XP2 RVA 0x2bf6b50
int32 GameCore::Definition::Adjacent_AppealYieldChange::GetMaximumValue() const {
    return m_MaximumValue;
}

// Linux XP2 RVA 0x2bf6b60
int32 GameCore::Definition::Adjacent_AppealYieldChange::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7d50
void Adjacent_AppealYieldChange::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e7d90
void Adjacent_AppealYieldChange::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21e7db0
void Adjacent_AppealYieldChange::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21e7dd0
void Adjacent_AppealYieldChange::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x2282260
void Adjacent_AppealYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231a980
void Adjacent_AppealYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2bf6b10
const GameCore::Definition::Yield * Adjacent_AppealYieldChange::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x22205b0
Adjacent_AppealYieldChange::Adjacent_AppealYieldChange() = default;

// Linux XP2 RVA 0x22780f0
// Linux XP2 RVA 0x2278130
Adjacent_AppealYieldChange::~Adjacent_AppealYieldChange() = default;

} // namespace GameCore::Definition

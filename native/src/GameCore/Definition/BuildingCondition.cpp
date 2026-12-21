#include "String/BasicT.inl"
#include "GameCore/Definition/BuildingCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x22268b0
void GameCore::Definition::BuildingCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22268c0
void GameCore::Definition::BuildingCondition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}

// Linux XP2 RVA 0x2287440
int32 GameCore::Definition::BuildingCondition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b3d40
void GameCore::Definition::BuildingCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22b4270
uint32 GameCore::Definition::BuildingCondition::GetTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2a5d240
uint32 GameCore::Definition::BuildingCondition::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2a5d250
bool GameCore::Definition::BuildingCondition::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed6f0
void BuildingCondition::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2287460
void BuildingCondition::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x231b120
void BuildingCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b150
const char * BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}

// Linux XP2 RVA 0x2226870
BuildingCondition::BuildingCondition() = default;

// Linux XP2 RVA 0x22793b0
// Linux XP2 RVA 0x22793e0
BuildingCondition::~BuildingCondition() = default;

} // namespace GameCore::Definition

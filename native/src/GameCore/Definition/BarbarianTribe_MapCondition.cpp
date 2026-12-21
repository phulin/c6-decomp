#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2222a20
void GameCore::Definition::BarbarianTribe_MapCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2222a30
void GameCore::Definition::BarbarianTribe_MapCondition::SetIsInvert(bool invert) {
    this->m_Invert = invert;
}

// Linux XP2 RVA 0x2222a40
void GameCore::Definition::BarbarianTribe_MapCondition::SetRange(int32 range) {
    this->m_Range = range;
}

// Linux XP2 RVA 0x2283c20
int32 GameCore::Definition::BarbarianTribe_MapCondition::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22acc00
void GameCore::Definition::BarbarianTribe_MapCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x263d010
uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const {
    return m_MapConditionSetTypeHash;
}

// Linux XP2 RVA 0x263d030
int32 GameCore::Definition::BarbarianTribe_MapCondition::GetRange() const {
    return m_Range;
}

// Linux XP2 RVA 0x263d040
bool GameCore::Definition::BarbarianTribe_MapCondition::IsInvert() const {
    return m_Invert;
}

// Linux XP2 RVA 0x263d080
uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}

// Linux XP2 RVA 0x263d0c0
uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x263d100
uint32 GameCore::Definition::BarbarianTribe_MapCondition::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea790
void BarbarianTribe_MapCondition::SetFeatureType(const char * featureType) {
    if (featureType) m_FeatureType = featureType;
    else m_FeatureType.Clear();
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x21ea810
void BarbarianTribe_MapCondition::SetMapConditionSetType(const char * mapConditionSetType) {
    if (mapConditionSetType) {
        m_MapConditionSetType = mapConditionSetType;
        m_MapConditionSetTypeHash = GameCore::Utilities::MakeHash(mapConditionSetType);
    } else {
        m_MapConditionSetType.Empty();
        m_MapConditionSetTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ea850
void BarbarianTribe_MapCondition::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Clear();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x21ea8d0
void BarbarianTribe_MapCondition::SetTerrainType(const char * terrainType) {
    if (terrainType) m_TerrainType = terrainType;
    else m_TerrainType.Clear();
    m_TerrainTypeHash = terrainType ? GameCore::Utilities::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x2283ca0
void BarbarianTribe_MapCondition::SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference) { m_MapConditionSetTypeReference = mapConditionSetTypeReference; }

// Linux XP2 RVA 0x231ad70
void BarbarianTribe_MapCondition::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x263d050
const char * BarbarianTribe_MapCondition::GetTerrainType() const {
    return m_TerrainType.IsValid() ? m_TerrainType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x263d090
const char * BarbarianTribe_MapCondition::GetFeatureType() const {
    return m_FeatureType.IsValid() ? m_FeatureType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x263d0d0
const char * BarbarianTribe_MapCondition::GetResourceType() const {
    return m_ResourceType.IsValid() ? m_ResourceType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2222990
BarbarianTribe_MapCondition::BarbarianTribe_MapCondition() = default;

// Linux XP2 RVA 0x2278a10
// Linux XP2 RVA 0x2278a50
BarbarianTribe_MapCondition::~BarbarianTribe_MapCondition() = default;

} // namespace GameCore::Definition

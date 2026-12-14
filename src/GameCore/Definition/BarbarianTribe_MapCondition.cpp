#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea790
void BarbarianTribe_MapCondition::SetFeatureType(const char* featureType) {
    if (featureType) m_FeatureType = featureType;
    else m_FeatureType.reset();
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x21ea810
void BarbarianTribe_MapCondition::SetMapConditionSetType(const char* mapConditionSetType) {
    m_MapConditionSetType = mapConditionSetType ? mapConditionSetType : "";
    m_MapConditionSetTypeHash = mapConditionSetType ? GameCore::Utilities::MakeHash(mapConditionSetType) : 0;
}

// Linux XP2 RVA 0x21ea850
void BarbarianTribe_MapCondition::SetResourceType(const char* resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.reset();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x21ea8d0
void BarbarianTribe_MapCondition::SetTerrainType(const char* terrainType) {
    if (terrainType) m_TerrainType = terrainType;
    else m_TerrainType.reset();
    m_TerrainTypeHash = terrainType ? GameCore::Utilities::MakeHash(terrainType) : 0;
}

// Linux XP2 RVA 0x2222990
BarbarianTribe_MapCondition::BarbarianTribe_MapCondition() = default;

// Linux XP2 RVA 0x2278a10
// Linux XP2 RVA 0x2278a50
BarbarianTribe_MapCondition::~BarbarianTribe_MapCondition() = default;

// Linux XP2 RVA 0x231ad70
void BarbarianTribe_MapCondition::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x263d050
const char* BarbarianTribe_MapCondition::GetTerrainType() const {
    return m_TerrainType ? m_TerrainType->c_str() : nullptr;
}

// Linux XP2 RVA 0x263d090
const char* BarbarianTribe_MapCondition::GetFeatureType() const {
    return m_FeatureType ? m_FeatureType->c_str() : nullptr;
}

// Linux XP2 RVA 0x263d0d0
const char* BarbarianTribe_MapCondition::GetResourceType() const {
    return m_ResourceType ? m_ResourceType->c_str() : nullptr;
}

} // namespace GameCore::Definition

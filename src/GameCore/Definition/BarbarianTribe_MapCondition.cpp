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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2283c20
    [[nodiscard]] std::int32_t BarbarianTribe_MapCondition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2222a20
    void BarbarianTribe_MapCondition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22acc00
    void BarbarianTribe_MapCondition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x263d0c0
    [[nodiscard]] std::uint32_t BarbarianTribe_MapCondition::GetFeatureTypeHash() const { return m_FeatureTypeHash; }

    // Linux XP2 RVA 0x263d040
    [[nodiscard]] bool BarbarianTribe_MapCondition::IsInvert() const { return m_Invert; }

    // Linux XP2 RVA 0x2222a30
    void BarbarianTribe_MapCondition::SetIsInvert(bool invert) { m_Invert = invert; }

    // Linux XP2 RVA 0x263d010
    [[nodiscard]] std::uint32_t BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const { return m_MapConditionSetTypeHash; }

    // Linux XP2 RVA 0x263d030
    [[nodiscard]] std::int32_t BarbarianTribe_MapCondition::GetRange() const { return m_Range; }

    // Linux XP2 RVA 0x2222a40
    void BarbarianTribe_MapCondition::SetRange(std::int32_t range) { m_Range = range; }

    // Linux XP2 RVA 0x263d100
    [[nodiscard]] std::uint32_t BarbarianTribe_MapCondition::GetResourceTypeHash() const { return m_ResourceTypeHash; }

    // Linux XP2 RVA 0x263d080
    [[nodiscard]] std::uint32_t BarbarianTribe_MapCondition::GetTerrainTypeHash() const { return m_TerrainTypeHash; }

    // Linux XP2 RVA 0x2283ca0
    void BarbarianTribe_MapCondition::SetMapConditionSetTypeReference(const BarbarianTribe_MapConditionSet* mapConditionSetTypeReference) { m_MapConditionSetTypeReference = mapConditionSetTypeReference; }

    [[nodiscard]] const BarbarianTribe_MapConditionSet* BarbarianTribe_MapCondition::map_condition_set_type_reference() const { return m_MapConditionSetTypeReference; }

}

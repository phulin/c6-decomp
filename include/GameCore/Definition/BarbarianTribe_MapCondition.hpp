#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BarbarianTribe_MapCondition : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2283c20
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2222a20
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22acc00
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x263d0c0
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x263d040
    [[nodiscard]] bool IsInvert() const { return m_Invert; }
    // Linux XP2 RVA 0x2222a30
    void SetIsInvert(bool invert) { m_Invert = invert; }
    // Linux XP2 RVA 0x263d010
    [[nodiscard]] std::uint32_t GetMapConditionSetTypeHash() const { return m_MapConditionSetTypeHash; }
    // Linux XP2 RVA 0x263d030
    [[nodiscard]] std::int32_t GetRange() const { return m_Range; }
    // Linux XP2 RVA 0x2222a40
    void SetRange(std::int32_t range) { m_Range = range; }
    // Linux XP2 RVA 0x263d100
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const { return m_ResourceTypeHash; }
    // Linux XP2 RVA 0x263d080
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const { return m_TerrainTypeHash; }
    // Linux XP2 RVA 0x2283ca0
    void SetMapConditionSetTypeReference(const BarbarianTribe_MapConditionSet* mapConditionSetTypeReference) { m_MapConditionSetTypeReference = mapConditionSetTypeReference; }

    // XP2 declaration 0x21ea790
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21ea810
    void SetMapConditionSetType(const char * mapConditionSetType);
    // XP2 declaration 0x21ea850
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x21ea8d0
    void SetTerrainType(const char * terrainType);
    BarbarianTribe_MapCondition();
    virtual ~BarbarianTribe_MapCondition();
    // XP2 declaration 0x231ad70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x263d050
    const char * GetTerrainType() const;
    // XP2 declaration 0x263d090
    const char * GetFeatureType() const;
    // XP2 declaration 0x263d0d0
    const char * GetResourceType() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MapConditionSetTypeHash;  // 0x18
    std::uint32_t m_FeatureTypeHash;  // 0x1c
    std::uint32_t m_ResourceTypeHash;  // 0x20
    std::uint32_t m_TerrainTypeHash;  // 0x24
    std::int32_t m_Range;  // 0x28
    std::string m_MapConditionSetType;  // 0x30
    std::optional<std::string> m_FeatureType;  // 0x38
    std::optional<std::string> m_ResourceType;  // 0x48
    std::optional<std::string> m_TerrainType;  // 0x58
    bool m_Invert;  // 0x68
    const BarbarianTribe_MapConditionSet* m_MapConditionSetTypeReference;  // 0x70
};

} // namespace GameCore::Definition

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {

class BarbarianTribe_MapCondition : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const;
    [[nodiscard]] bool IsInvert() const;
    void SetIsInvert(bool invert);
    [[nodiscard]] std::uint32_t GetMapConditionSetTypeHash() const;
    [[nodiscard]] std::int32_t GetRange() const;
    void SetRange(std::int32_t range);
    [[nodiscard]] std::uint32_t GetResourceTypeHash() const;
    [[nodiscard]] std::uint32_t GetTerrainTypeHash() const;
    void SetMapConditionSetTypeReference(const BarbarianTribe_MapConditionSet* mapConditionSetTypeReference);

    void SetFeatureType(const char * featureType);
    void SetMapConditionSetType(const char * mapConditionSetType);
    void SetResourceType(const char * resourceType);
    void SetTerrainType(const char * terrainType);
    BarbarianTribe_MapCondition();
    virtual ~BarbarianTribe_MapCondition();
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetTerrainType() const;
    const char * GetFeatureType() const;
    const char * GetResourceType() const;

    [[nodiscard]] const BarbarianTribe_MapConditionSet* map_condition_set_type_reference() const;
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

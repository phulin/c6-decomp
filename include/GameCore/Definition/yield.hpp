#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Yield : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    float m_DefaultValue{};
    float m_OccupiedCityChange{};
    Feature_YieldChangeReferenceCollection m_FeatureChange_Refs{};
    Improvement_BonusYieldChangeReferenceCollection m_ImprovementChange_Refs{};
    Resource_YieldChangeReferenceCollection m_ResourceChange_Refs{};
    Terrain_YieldChangeReferenceCollection m_TerrainChange_Refs{};

    // Linux XP2 RVA 0x2110120
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2277b20
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x231a190
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x206f3a0
    [[nodiscard]] float GetDefaultValue() const { return m_DefaultValue; }
    // Linux XP2 RVA 0x2277b30
    void SetDefaultValue(float defaultValue) { m_DefaultValue = defaultValue; }
    // Linux XP2 RVA 0x2277b40
    void SetOccupiedCityChange(float occupiedCityChange) { m_OccupiedCityChange = occupiedCityChange; }
    // Linux XP2 RVA 0x2325830
    void SetFeatureChange_Refs(Feature_YieldChangeReferenceCollection&& featureChange_Refs) { m_FeatureChange_Refs = std::move(featureChange_Refs); }
    // Linux XP2 RVA 0x2325860
    void SetImprovementChange_Refs(Improvement_BonusYieldChangeReferenceCollection&& improvementChange_Refs) { m_ImprovementChange_Refs = std::move(improvementChange_Refs); }
    // Linux XP2 RVA 0x2325890
    void SetResourceChange_Refs(Resource_YieldChangeReferenceCollection&& resourceChange_Refs) { m_ResourceChange_Refs = std::move(resourceChange_Refs); }
    // Linux XP2 RVA 0x2325b70
    void SetTerrainChange_Refs(Terrain_YieldChangeReferenceCollection&& terrainChange_Refs) { m_TerrainChange_Refs = std::move(terrainChange_Refs); }

    std::string m_IconString{};
    std::string m_Name{};
    std::string m_YieldType{};

    // Linux XP2 RVA 0x2bcd380
    [[nodiscard]] const char* GetIconString() const { return m_IconString.c_str(); }
    // Linux XP2 RVA 0x21e3ab0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x20e2bf0
    [[nodiscard]] const char* GetTypeName() const { return m_YieldType.c_str(); }
    // Linux XP2 RVA 0x1fe47c0
    [[nodiscard]] const char* GetYieldType() const { return m_YieldType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};

    // Linux XP2 RVA 0x1fe51e0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1ff73b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_YieldTypeHash; }
    // Linux XP2 RVA 0x24295a0
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

    // XP2 declaration 0x221f7d0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x221f7f0
    void SetName(const char * name);
    // XP2 declaration 0x221f810
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2277a70
    static void Construct();
    // XP2 declaration 0x2281e60
    // XP2 declaration 0x2281ec0
    void Destruct();
    // XP2 declaration 0x231f490
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}

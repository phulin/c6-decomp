#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Yield : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_YieldTypeHash{};
    float m_DefaultValue{};
    float m_OccupiedCityChange{};
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_YieldType{};
    Feature_YieldChangeReferenceCollection m_FeatureChange_Refs{};
    Improvement_BonusYieldChangeReferenceCollection m_ImprovementChange_Refs{};
    Resource_YieldChangeReferenceCollection m_ResourceChange_Refs{};
    Terrain_YieldChangeReferenceCollection m_TerrainChange_Refs{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] float GetDefaultValue() const;
    void SetDefaultValue(float defaultValue);
    void SetOccupiedCityChange(float occupiedCityChange);
    void SetFeatureChange_Refs(Feature_YieldChangeReferenceCollection&& featureChange_Refs);
    void SetImprovementChange_Refs(Improvement_BonusYieldChangeReferenceCollection&& improvementChange_Refs);
    void SetResourceChange_Refs(Resource_YieldChangeReferenceCollection&& resourceChange_Refs);
    void SetTerrainChange_Refs(Terrain_YieldChangeReferenceCollection&& terrainChange_Refs);

    [[nodiscard]] const char* GetIconString() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const char* GetYieldType() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const;

    void SetIconString(const char * iconString);
    void SetName(const char * name);
    void SetYieldType(const char * yieldType);
    Yield();
    ~Yield() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}

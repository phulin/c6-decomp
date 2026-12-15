#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrain : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_TerrainType{};
    const Improvement* m_ImprovementReference{};
    const Terrain* m_TerrainReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetImprovementReference(const Improvement* improvementReference);
    void SetTerrainReference(const Terrain* terrainReference);

    [[nodiscard]] const Terrain* GetTerrainReference() const;

    void SetImprovementType(const char * improvementType);
    void SetTerrainType(const char * terrainType);
    Improvement_ValidAdjacentTerrain();
    ~Improvement_ValidAdjacentTerrain() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

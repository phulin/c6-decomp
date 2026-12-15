#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Improvement_ValidTerrain : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_TerrainType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Improvement* m_ImprovementReference{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const Terrain* m_TerrainReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] const Improvement* GetImprovementReference() const;
    void SetImprovementReference(const Improvement* improvementReference);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    void SetTerrainReference(const Terrain* terrainReference);

    [[nodiscard]] const char* GetImprovementType() const;
    [[nodiscard]] const char* GetPrereqCivic() const;
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const char* GetPrereqTech() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] const char* GetTerrainType() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;

    void SetImprovementType(const char * improvementType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetTerrainType(const char * terrainType);
    Improvement_ValidTerrain();
    ~Improvement_ValidTerrain() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

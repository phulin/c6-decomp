#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrain : public IProperties {
public:
    const Terrain* m_TerrainReference{};

    // Linux XP2 RVA 0x2a3e460
    [[nodiscard]] const Terrain* GetTerrainReference() const { return m_TerrainReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrain
    // XP2 declaration 0x223c6e0
    Improvement_ValidAdjacentTerrain();
    // XP2 declaration 0x227d820
    // XP2 declaration 0x227d850
    virtual ~Improvement_ValidAdjacentTerrain();  // virtual slot 0
    // No separate body
    Improvement_ValidAdjacentTerrain(const GameCore::Definition::Improvement_ValidAdjacentTerrain &);
    // No separate body
    Improvement_ValidAdjacentTerrain(GameCore::Definition::Improvement_ValidAdjacentTerrain &&);
    // No separate body
    GameCore::Definition::Improvement_ValidAdjacentTerrain & operator=(const GameCore::Definition::Improvement_ValidAdjacentTerrain &);
    // No separate body
    GameCore::Definition::Improvement_ValidAdjacentTerrain & operator=(GameCore::Definition::Improvement_ValidAdjacentTerrain &&);
    // XP2 declaration 0x2297bf0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223c740
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dfcf0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200660
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetTerrainType() const;
    // XP2 declaration 0x2200680
    void SetTerrainType(const char * terrainType);
    // No separate body
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298d00
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2298d30
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231cb40
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x18
    String::Basic m_TerrainType;  // offset 0x20
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrainCollectionBuilder
namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrainCollectionBuilder {
public:
    // XP2 declaration 0x22006a0
    static GameCore::Definition::Improvement_ValidAdjacentTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200750
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298cc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298cf0
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidAdjacentTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d20
    static void AssignProperty(GameCore::Definition::Improvement_ValidAdjacentTerrain * improvement_ValidAdjacentTerrain, const GameCore::Definition::Terrain * terrainReference);
};
}
#endif // XP2 scaffold

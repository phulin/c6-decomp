#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidTerrain : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e170
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrain
    // XP2 declaration 0x223d100
    Improvement_ValidTerrain();
    // XP2 declaration 0x227d970
    // XP2 declaration 0x227d9b0
    virtual ~Improvement_ValidTerrain();  // virtual slot 0
    // No separate body
    Improvement_ValidTerrain(const GameCore::Definition::Improvement_ValidTerrain &);
    // No separate body
    Improvement_ValidTerrain(GameCore::Definition::Improvement_ValidTerrain &&);
    // No separate body
    GameCore::Definition::Improvement_ValidTerrain & operator=(const GameCore::Definition::Improvement_ValidTerrain &);
    // No separate body
    GameCore::Definition::Improvement_ValidTerrain & operator=(GameCore::Definition::Improvement_ValidTerrain &&);
    // XP2 declaration 0x2298f00
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d190
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e08f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a3e190  stock definition
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200c80
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e210  stock definition
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2200ca0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2a3e240  stock definition
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2200d00
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2a3e180  stock definition
    const char * GetTerrainType() const;
    // XP2 declaration 0x2200d60
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2194d00
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298f20
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a3e1a0  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298f50
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a3e1b0  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298f80
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // No separate body
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x2298fb0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231cb80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_ImprovementType;  // offset 0x18
    String::Basic m_TerrainType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x38
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x48
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x50
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x58
    const GameCore::Definition::Terrain * m_TerrainReference;  // offset 0x60
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainCollectionBuilder
namespace GameCore::Definition {
class Improvement_ValidTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2200d80
    static GameCore::Definition::Improvement_ValidTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200ea0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200eb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidTerrainImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ed0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f10
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f40
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidTerrainPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298f70
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298fa0
    static void AssignProperty(GameCore::Definition::Improvement_ValidTerrain * improvement_ValidTerrain, const GameCore::Definition::Terrain * terrainReference);
};
}
#endif // XP2 scaffold

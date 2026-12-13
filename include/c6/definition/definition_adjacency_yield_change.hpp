#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Adjacency_YieldChange : public IProperties {
public:
    std::int32_t m_TilesRequired{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2a41410
    [[nodiscard]] std::int32_t GetTilesRequired() const { return m_TilesRequired; }
    // Linux XP2 RVA 0x2a41310
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChange
    // XP2 declaration 0x221f9f0
    Adjacency_YieldChange();
    // XP2 declaration 0x2278030
    // XP2 declaration 0x22780d0
    virtual ~Adjacency_YieldChange();  // virtual slot 0
    // No separate body
    Adjacency_YieldChange(const GameCore::Definition::Adjacency_YieldChange &);
    // No separate body
    Adjacency_YieldChange(GameCore::Definition::Adjacency_YieldChange &&);
    // No separate body
    GameCore::Definition::Adjacency_YieldChange & operator=(const GameCore::Definition::Adjacency_YieldChange &);
    // No separate body
    GameCore::Definition::Adjacency_YieldChange & operator=(GameCore::Definition::Adjacency_YieldChange &&);
    // XP2 declaration 0x2281f40
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x221fba0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a6810
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAdjacentDistrict() const;
    // XP2 declaration 0x21e7550
    void SetAdjacentDistrict(const char * adjacentDistrict);
    // No separate body
    const char * GetAdjacentFeature() const;
    // XP2 declaration 0x21e75b0
    void SetAdjacentFeature(const char * adjacentFeature);
    // No separate body
    const char * GetAdjacentImprovement() const;
    // XP2 declaration 0x21e7610
    void SetAdjacentImprovement(const char * adjacentImprovement);
    // XP2 declaration 0x2a413c0  stock definition
    bool IsAdjacentNaturalWonder() const;
    // XP2 declaration 0x221fbb0
    void SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder);
    // XP2 declaration 0x2a41350  stock definition
    bool IsAdjacentResource() const;
    // XP2 declaration 0x221fbd0
    void SetIsAdjacentResource(bool adjacentResource);
    // XP2 declaration 0x2a41360  stock definition
    const char * GetAdjacentResourceClass() const;
    // XP2 declaration 0x21e7670
    void SetAdjacentResourceClass(const char * adjacentResourceClass);
    // XP2 declaration 0x2a41330  stock definition
    bool IsAdjacentRiver() const;
    // XP2 declaration 0x221fbf0
    void SetIsAdjacentRiver(bool adjacentRiver);
    // XP2 declaration 0x2a41340  stock definition
    bool IsAdjacentSeaResource() const;
    // XP2 declaration 0x221fc10
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    // No separate body
    const char * GetAdjacentTerrain() const;
    // XP2 declaration 0x21e7690
    void SetAdjacentTerrain(const char * adjacentTerrain);
    // XP2 declaration 0x2a41370  stock definition
    bool IsAdjacentWonder() const;
    // XP2 declaration 0x221fc30
    void SetIsAdjacentWonder(bool adjacentWonder);
    // XP2 declaration 0x2a41420
    const char * GetDescription() const;
    // XP2 declaration 0x21e76f0
    void SetDescription(const char * description);
    // XP2 declaration 0x2a414a0  stock definition
    const char * GetID() const;
    // XP2 declaration 0x21e7710
    void SetID(const char * iD);
    // No separate body
    const char * GetObsoleteCivic() const;
    // XP2 declaration 0x21e7730
    void SetObsoleteCivic(const char * obsoleteCivic);
    // No separate body
    const char * GetObsoleteTech() const;
    // XP2 declaration 0x21e7790
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x2a41380  stock definition
    bool IsOtherDistrictAdjacent() const;
    // XP2 declaration 0x221fc50
    void SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21e7800
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21e7870
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2a41320  stock definition
    bool IsSelf() const;
    // XP2 declaration 0x221fc70
    void SetIsSelf(bool self);
    // XP2 declaration 0x221fc90
    void SetTilesRequired(int32 tilesRequired);
    // XP2 declaration 0x221fca0
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21e78e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2a41400  stock definition
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2281f60
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2a413d0  stock definition
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2281ff0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2a413e0  stock definition
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2282080
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a41440  stock definition
    const GameCore::Definition::Civic * GetObsoleteCivicReference() const;
    // XP2 declaration 0x22820b0
    void SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference);
    // XP2 declaration 0x2a41460  stock definition
    const GameCore::Definition::Technology * GetObsoleteTechReference() const;
    // XP2 declaration 0x22820e0
    void SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference);
    // XP2 declaration 0x2a41430  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2282110
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a41450  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2282140
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2a413f0  stock definition
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x22821d0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x21d5e00  stock definition
    const GameCore::Definition::Yield * GetYieldTypeReference() const;
    // XP2 declaration 0x2282200
    void SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference);
    // XP2 declaration 0x231a970
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AdjacentResourceClass;  // offset 0x20
    String::Basic m_Description;  // offset 0x28
    String::Basic m_ID;  // offset 0x30
    String::Basic m_YieldType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentDistrict;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentFeature;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentImprovement;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdjacentTerrain;  // offset 0x70
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ObsoleteCivic;  // offset 0x80
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ObsoleteTech;  // offset 0x90
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0xa0
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0xb0
    bool m_AdjacentNaturalWonder : 1;  // offset 0xc0
    bool m_AdjacentResource : 1;  // offset 0xc0
    bool m_AdjacentRiver : 1;  // offset 0xc0
    bool m_AdjacentSeaResource : 1;  // offset 0xc0
    bool m_AdjacentWonder : 1;  // offset 0xc0
    bool m_OtherDistrictAdjacent : 1;  // offset 0xc0
    bool m_Self : 1;  // offset 0xc0
    const GameCore::Definition::District * m_DistrictReference;  // offset 0xc8
    const GameCore::Definition::Feature * m_FeatureReference;  // offset 0xd0
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0xd8
    const GameCore::Definition::Civic * m_ObsoleteCivicReference;  // offset 0xe0
    const GameCore::Definition::Technology * m_ObsoleteTechReference;  // offset 0xe8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0xf0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0xf8
    const GameCore::Definition::Terrain * m_TerrainReference;  // offset 0x100
    const GameCore::Definition::Yield * m_YieldTypeReference;  // offset 0x108
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e7900
    static GameCore::Definition::Adjacency_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e7ca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e7cb0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2281f10
    static const char * GetPropertySql();
    // XP2 declaration 0x2281f50
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::District * districtReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2281f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2281fd0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Feature * featureReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282000
    static const char * GetPropertySql();
    // XP2 declaration 0x2282060
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282090
    static const char * GetPropertySql();
    // XP2 declaration 0x22820a0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * obsoleteCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22820c0
    static const char * GetPropertySql();
    // XP2 declaration 0x22820d0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * obsoleteTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22820f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282100
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282120
    static const char * GetPropertySql();
    // XP2 declaration 0x2282130
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282150
    static const char * GetPropertySql();
    // XP2 declaration 0x22821b0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Terrain * terrainReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder
namespace GameCore::Definition {
class Adjacency_YieldChangeYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacency_YieldChangeYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22821e0
    static const char * GetPropertySql();
    // XP2 declaration 0x22821f0
    static void AssignProperty(GameCore::Definition::Adjacency_YieldChange * adjacency_YieldChange, const GameCore::Definition::Yield * yieldTypeReference);
};
}
#endif // XP2 scaffold

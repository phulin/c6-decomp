#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Adjacency_YieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21e7550
    void SetAdjacentDistrict(const char * adjacentDistrict);
    // XP2 declaration 0x21e75b0
    void SetAdjacentFeature(const char * adjacentFeature);
    // XP2 declaration 0x21e7610
    void SetAdjacentImprovement(const char * adjacentImprovement);
    // XP2 declaration 0x21e7670
    void SetAdjacentResourceClass(const char * adjacentResourceClass);
    // XP2 declaration 0x21e7690
    void SetAdjacentTerrain(const char * adjacentTerrain);
    // XP2 declaration 0x21e76f0
    void SetDescription(const char * description);
    // XP2 declaration 0x21e7710
    void SetID(const char * iD);
    // XP2 declaration 0x21e7730
    void SetObsoleteCivic(const char * obsoleteCivic);
    // XP2 declaration 0x21e7790
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x21e7800
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x21e7870
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21e78e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x221f9f0
    Adjacency_YieldChange();
    // XP2 declaration 0x221fba0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x221fbb0
    void SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder);
    // XP2 declaration 0x221fbd0
    void SetIsAdjacentResource(bool adjacentResource);
    // XP2 declaration 0x221fbf0
    void SetIsAdjacentRiver(bool adjacentRiver);
    // XP2 declaration 0x221fc10
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    // XP2 declaration 0x221fc30
    void SetIsAdjacentWonder(bool adjacentWonder);
    // XP2 declaration 0x221fc50
    void SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent);
    // XP2 declaration 0x221fc70
    void SetIsSelf(bool self);
    // XP2 declaration 0x221fc90
    void SetTilesRequired(int32_t tilesRequired);
    // XP2 declaration 0x221fca0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2278030
    // XP2 declaration 0x22780d0
    virtual ~Adjacency_YieldChange();
    // XP2 declaration 0x2281f40
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2281f60
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2281ff0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2282080
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x22820b0
    void SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference);
    // XP2 declaration 0x22820e0
    void SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference);
    // XP2 declaration 0x2282110
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2282140
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x22821d0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x2282200
    void SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference);
    // XP2 declaration 0x22a6810
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231a970
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    // XP2 declaration 0x2a41420
    const char * GetDescription() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_TilesRequired;  // 0x18
    int32_t m_YieldChange;  // 0x1c
    String::Basic m_AdjacentResourceClass;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_ID;  // 0x30
    String::Basic m_YieldType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentDistrict;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentFeature;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentImprovement;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdjacentTerrain;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoleteCivic;  // 0x80
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoleteTech;  // 0x90
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0xa0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0xb0
    bool m_AdjacentNaturalWonder;  // 0xc0
    bool m_AdjacentResource;  // 0xc0
    bool m_AdjacentRiver;  // 0xc0
    bool m_AdjacentSeaResource;  // 0xc0
    bool m_AdjacentWonder;  // 0xc0
    bool m_OtherDistrictAdjacent;  // 0xc0
    bool m_Self;  // 0xc0
    const GameCore::Definition::District * m_DistrictReference;  // 0xc8
    const GameCore::Definition::Feature * m_FeatureReference;  // 0xd0
    const GameCore::Definition::Improvement * m_ImprovementReference;  // 0xd8
    const GameCore::Definition::Civic * m_ObsoleteCivicReference;  // 0xe0
    const GameCore::Definition::Technology * m_ObsoleteTechReference;  // 0xe8
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0xf0
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0xf8
    const GameCore::Definition::Terrain * m_TerrainReference;  // 0x100
    const GameCore::Definition::Yield * m_YieldTypeReference;  // 0x108
};

} // namespace xp2::GameCore::Definition

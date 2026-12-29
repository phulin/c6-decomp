#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Terrain; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Adjacency_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_TilesRequired;
    int32 m_YieldChange;
    ::String::Basic m_AdjacentResourceClass;
    ::String::Basic m_Description;
    ::String::Basic m_ID;
    ::String::Basic m_YieldType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentDistrict;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentFeature;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentImprovement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdjacentTerrain;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoleteCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoleteTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    bool m_AdjacentNaturalWonder : 1;
    bool m_AdjacentResource : 1;
    bool m_AdjacentRiver : 1;
    bool m_AdjacentSeaResource : 1;
    bool m_AdjacentWonder : 1;
    bool m_OtherDistrictAdjacent : 1;
    bool m_Self : 1;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::Feature * m_FeatureReference;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Civic * m_ObsoleteCivicReference;
    const GameCore::Definition::Technology * m_ObsoleteTechReference;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Terrain * m_TerrainReference;
    const GameCore::Definition::Yield * m_YieldTypeReference;
public:
    // XP2 declaration 0x221f9f0
    Adjacency_YieldChange() = default;
    // XP2 declaration 0x2278030
    // XP2 declaration 0x22780d0
    Adjacency_YieldChange(const GameCore::Definition::Adjacency_YieldChange &);
    Adjacency_YieldChange(GameCore::Definition::Adjacency_YieldChange &&);
    GameCore::Definition::Adjacency_YieldChange & operator=(const GameCore::Definition::Adjacency_YieldChange &);
    GameCore::Definition::Adjacency_YieldChange & operator=(GameCore::Definition::Adjacency_YieldChange &&);
    // XP2 declaration 0x2281f40
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x221fba0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a6810
    void SetCollectionIndex(uint32 index);
    const char * GetAdjacentDistrict() const;
    // XP2 declaration 0x21e7550
    void SetAdjacentDistrict(const char * adjacentDistrict);
    const char * GetAdjacentFeature() const;
    // XP2 declaration 0x21e75b0
    void SetAdjacentFeature(const char * adjacentFeature);
    const char * GetAdjacentImprovement() const;
    // XP2 declaration 0x21e7610
    void SetAdjacentImprovement(const char * adjacentImprovement);
    // XP2 declaration 0x2a413c0
    bool IsAdjacentNaturalWonder() const;
    // XP2 declaration 0x221fbb0
    void SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder);
    // XP2 declaration 0x2a41350
    bool IsAdjacentResource() const;
    // XP2 declaration 0x221fbd0
    void SetIsAdjacentResource(bool adjacentResource);
    // XP2 declaration 0x2a41360
    const char * GetAdjacentResourceClass() const;
    // XP2 declaration 0x21e7670
    void SetAdjacentResourceClass(const char * adjacentResourceClass);
    // XP2 declaration 0x2a41330
    bool IsAdjacentRiver() const;
    // XP2 declaration 0x221fbf0
    void SetIsAdjacentRiver(bool adjacentRiver);
    // XP2 declaration 0x2a41340
    bool IsAdjacentSeaResource() const;
    // XP2 declaration 0x221fc10
    void SetIsAdjacentSeaResource(bool adjacentSeaResource);
    const char * GetAdjacentTerrain() const;
    // XP2 declaration 0x21e7690
    void SetAdjacentTerrain(const char * adjacentTerrain);
    // XP2 declaration 0x2a41370
    bool IsAdjacentWonder() const;
    // XP2 declaration 0x221fc30
    void SetIsAdjacentWonder(bool adjacentWonder);
    // XP2 declaration 0x2a41420
    const char * GetDescription() const;
    // XP2 declaration 0x21e76f0
    void SetDescription(const char * description);
    // XP2 declaration 0x2a414a0
    const char * GetID() const;
    // XP2 declaration 0x21e7710
    void SetID(const char * iD);
    const char * GetObsoleteCivic() const;
    // XP2 declaration 0x21e7730
    void SetObsoleteCivic(const char * obsoleteCivic);
    const char * GetObsoleteTech() const;
    // XP2 declaration 0x21e7790
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x2a41380
    bool IsOtherDistrictAdjacent() const;
    // XP2 declaration 0x221fc50
    void SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21e7800
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21e7870
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2a41320
    bool IsSelf() const;
    // XP2 declaration 0x221fc70
    void SetIsSelf(bool self);
    // XP2 declaration 0x2a41410
    int32 GetTilesRequired() const;
    // XP2 declaration 0x221fc90
    void SetTilesRequired(int32 tilesRequired);
    // XP2 declaration 0x2a41310
    int32 GetYieldChange() const;
    // XP2 declaration 0x221fca0
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x21e78e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2a41400
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2281f60
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2a413d0
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2281ff0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2a413e0
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2282080
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a41440
    const GameCore::Definition::Civic * GetObsoleteCivicReference() const;
    // XP2 declaration 0x22820b0
    void SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference);
    // XP2 declaration 0x2a41460
    const GameCore::Definition::Technology * GetObsoleteTechReference() const;
    // XP2 declaration 0x22820e0
    void SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference);
    // XP2 declaration 0x2a41430
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2282110
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a41450
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2282140
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2a413f0
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x22821d0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x21d5e00
    const GameCore::Definition::Yield * GetYieldTypeReference() const;
    // XP2 declaration 0x2282200
    void SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference);
    // XP2 declaration 0x231a970
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Adjacency_YieldChange; }

namespace GameCore::Definition {

class Adjacency_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21e7900
    static GameCore::Definition::Adjacency_YieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e7ca0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e7cb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

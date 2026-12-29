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

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

inline void GameCore::Definition::Adjacency_YieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentNaturalWonder(bool adjacentNaturalWonder) {
    this->m_AdjacentNaturalWonder = adjacentNaturalWonder;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentResource(bool adjacentResource) {
    this->m_AdjacentResource = adjacentResource;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentRiver(bool adjacentRiver) {
    this->m_AdjacentRiver = adjacentRiver;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    this->m_AdjacentSeaResource = adjacentSeaResource;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsAdjacentWonder(bool adjacentWonder) {
    this->m_AdjacentWonder = adjacentWonder;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsOtherDistrictAdjacent(bool otherDistrictAdjacent) {
    this->m_OtherDistrictAdjacent = otherDistrictAdjacent;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetIsSelf(bool self) {
    this->m_Self = self;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetTilesRequired(int32 tilesRequired) {
    this->m_TilesRequired = tilesRequired;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::Adjacency_YieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Adjacency_YieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Adjacency_YieldChange::GetYieldChange() const {
    return m_YieldChange;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsSelf() const {
    return m_Self;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentRiver() const {
    return m_AdjacentRiver;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentSeaResource() const {
    return m_AdjacentSeaResource;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentResource() const {
    return m_AdjacentResource;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentWonder() const {
    return m_AdjacentWonder;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsOtherDistrictAdjacent() const {
    return m_OtherDistrictAdjacent;
}
inline bool GameCore::Definition::Adjacency_YieldChange::IsAdjacentNaturalWonder() const {
    return m_AdjacentNaturalWonder;
}
inline int32 GameCore::Definition::Adjacency_YieldChange::GetTilesRequired() const {
    return m_TilesRequired;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Adjacency_YieldChange::GetYieldTypeReference() const { return m_YieldTypeReference; }
}

namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    m_DistrictReference = districtReference;
}
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetFeatureReference(const GameCore::Definition::Feature * featureReference) { m_FeatureReference = featureReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetTerrainReference(const GameCore::Definition::Terrain * terrainReference) { m_TerrainReference = terrainReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::SetYieldTypeReference(const GameCore::Definition::Yield * yieldTypeReference) { m_YieldTypeReference = yieldTypeReference; }
}
namespace GameCore::Definition {
inline void Adjacency_YieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Adjacency_YieldChange::GetAdjacentResourceClass() const { return m_AdjacentResourceClass.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Feature * Adjacency_YieldChange::GetFeatureReference() const { return m_FeatureReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Improvement * Adjacency_YieldChange::GetImprovementReference() const { return m_ImprovementReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Terrain * Adjacency_YieldChange::GetTerrainReference() const { return m_TerrainReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * Adjacency_YieldChange::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Adjacency_YieldChange::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Adjacency_YieldChange::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Adjacency_YieldChange::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Adjacency_YieldChange::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }
}
namespace GameCore::Definition {
inline const char * Adjacency_YieldChange::GetID() const { return m_ID.c_str(); }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a41420
inline const char * Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21e7cc0
void ResolveReferences_Adjacency_YieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21e7cd0
void ResolveReferences_Adjacency_YieldChangeFeatureReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21e7ce0
void ResolveReferences_Adjacency_YieldChangeImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x21e7cf0
void ResolveReferences_Adjacency_YieldChangeObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21e7d00
void ResolveReferences_Adjacency_YieldChangeObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21e7d10
void ResolveReferences_Adjacency_YieldChangePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21e7d20
void ResolveReferences_Adjacency_YieldChangePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21e7d30
void ResolveReferences_Adjacency_YieldChangeTerrainReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21e7d40
void ResolveReferences_Adjacency_YieldChangeYieldTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacency_YieldChangeCollection & adjacency_YieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition

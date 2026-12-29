#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Terrain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TerrainTypeHash;
    int32 m_AntiquityPriority;
    int32 m_Appeal;
    int32 m_DefenseModifier;
    int32 m_InfluenceCost;
    int32 m_MovementCost;
    int32 m_SightModifier;
    int32 m_SightThroughModifier;
    ::String::Basic m_Name;
    ::String::Basic m_TerrainType;
    bool m_Hills : 1;
    bool m_Impassable : 1;
    bool m_Mountain : 1;
    bool m_ShallowWater : 1;
    bool m_Water : 1;
    GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection m_ImprovementAdjacentTerrainCollection;
    GameCore::Definition::Improvement_ValidTerrainReferenceCollection m_ImprovementCollection;
    GameCore::Definition::StartBiasTerrainReferenceCollection m_StartBiasTerrainCollection;
    GameCore::Definition::TerrainClassReferenceCollection m_TerrainClasses;
    GameCore::Definition::ResourceReferenceCollection m_ValidResources;
public:
    // XP2 declaration 0x2271ee0
    Terrain() = default;
    // XP2 declaration 0x2280d00
    // XP2 declaration 0x2280d70
    Terrain(const GameCore::Definition::Terrain &);
    Terrain(GameCore::Definition::Terrain &&);
    GameCore::Definition::Terrain & operator=(const GameCore::Definition::Terrain &);
    GameCore::Definition::Terrain & operator=(GameCore::Definition::Terrain &&);
    // XP2 declaration 0x22821c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2271f70
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e3240
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230b4b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20f4080
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e3230
    const char * GetTypeName() const;
    // XP2 declaration 0x2961070
    int32 GetAntiquityPriority() const;
    // XP2 declaration 0x2271f80
    void SetAntiquityPriority(int32 antiquityPriority);
    // XP2 declaration 0x2bd3e10
    int32 GetAppeal() const;
    // XP2 declaration 0x2271f90
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x2bcad90
    int32 GetDefenseModifier() const;
    // XP2 declaration 0x2271fa0
    void SetDefenseModifier(int32 defenseModifier);
    // XP2 declaration 0x2422b50
    bool IsHills() const;
    // XP2 declaration 0x2271fb0
    void SetIsHills(bool hills);
    // XP2 declaration 0x2d19d50
    bool IsImpassable() const;
    // XP2 declaration 0x2271fc0
    void SetIsImpassable(bool impassable);
    int32 GetInfluenceCost() const;
    // XP2 declaration 0x2271fd0
    void SetInfluenceCost(int32 influenceCost);
    // XP2 declaration 0x2d61540
    bool IsMountain() const;
    // XP2 declaration 0x2271fe0
    void SetIsMountain(bool mountain);
    // XP2 declaration 0x2bcad60
    int32 GetMovementCost() const;
    // XP2 declaration 0x2271ff0
    void SetMovementCost(int32 movementCost);
    // XP2 declaration 0x295ba70
    const char * GetName() const;
    // XP2 declaration 0x2219be0
    void SetName(const char * name);
    // XP2 declaration 0x2bcadd0
    bool IsShallowWater() const;
    // XP2 declaration 0x2272000
    void SetIsShallowWater(bool shallowWater);
    // XP2 declaration 0x2c48130
    int32 GetSightModifier() const;
    // XP2 declaration 0x2272010
    void SetSightModifier(int32 sightModifier);
    // XP2 declaration 0x2c48140
    int32 GetSightThroughModifier() const;
    // XP2 declaration 0x2272020
    void SetSightThroughModifier(int32 sightThroughModifier);
    // XP2 declaration 0x24bf390
    const char * GetTerrainType() const;
    // XP2 declaration 0x2bf69d0
    uint32 GetTerrainTypeHash() const;
    // XP2 declaration 0x2219c00
    void SetTerrainType(const char * terrainType);
    // XP2 declaration 0x2bcadc0
    bool IsWater() const;
    // XP2 declaration 0x2272030
    void SetIsWater(bool water);
    const GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection & GetImprovementAdjacentTerrainCollection() const;
    // XP2 declaration 0x2322840
    void SetImprovementAdjacentTerrainCollection(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection);
    // XP2 declaration 0x2194cd0
    const GameCore::Definition::Improvement_ValidTerrainReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x2322b20
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidTerrainReferenceCollection && improvementCollection);
    const GameCore::Definition::StartBiasTerrainReferenceCollection & GetStartBiasTerrainCollection() const;
    // XP2 declaration 0x2322be0
    void SetStartBiasTerrainCollection(GameCore::Definition::StartBiasTerrainReferenceCollection && startBiasTerrainCollection);
    // XP2 declaration 0x2427270
    const GameCore::Definition::TerrainClassReferenceCollection & GetTerrainClasses() const;
    // XP2 declaration 0x2322ed0
    void SetTerrainClasses(GameCore::Definition::TerrainClassReferenceCollection && terrainClasses);
    const GameCore::Definition::ResourceReferenceCollection & GetValidResources() const;
    // XP2 declaration 0x23231f0
    void SetValidResources(GameCore::Definition::ResourceReferenceCollection && validResources);
    // XP2 declaration 0x231e980
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Terrain; }

namespace GameCore::Definition {

class TerrainCollectionBuilder {
public:
    // XP2 declaration 0x2219c40
    static GameCore::Definition::Terrain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219e70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219e80
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20e3240
inline uint32 Terrain::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2427270
inline const TerrainClassReferenceCollection & Terrain::GetTerrainClasses() const {
    return m_TerrainClasses;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void Terrain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Terrain::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Terrain::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Terrain::GetTypeHash() const {
    return m_TerrainTypeHash;
}
}
namespace GameCore::Definition {
inline const char * Terrain::GetTypeName() const {
    return m_TerrainType.c_str();
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetAntiquityPriority() const {
    return m_AntiquityPriority;
}
}
namespace GameCore::Definition {
inline void Terrain::SetAntiquityPriority(int32 antiquityPriority) {
    m_AntiquityPriority = antiquityPriority;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetAppeal() const {
    return m_Appeal;
}
}
namespace GameCore::Definition {
inline void Terrain::SetAppeal(int32 appeal) {
    m_Appeal = appeal;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetDefenseModifier() const {
    return m_DefenseModifier;
}
}
namespace GameCore::Definition {
inline void Terrain::SetDefenseModifier(int32 defenseModifier) {
    m_DefenseModifier = defenseModifier;
}
}
namespace GameCore::Definition {
inline bool Terrain::IsHills() const {
    return m_Hills;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsHills(bool hills) {
    m_Hills = hills;
}
}
namespace GameCore::Definition {
inline bool Terrain::IsImpassable() const {
    return m_Impassable;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsImpassable(bool impassable) {
    m_Impassable = impassable;
}
}
namespace GameCore::Definition {
inline void Terrain::SetInfluenceCost(int32 influenceCost) {
    m_InfluenceCost = influenceCost;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsMountain(bool mountain) {
    m_Mountain = mountain;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetMovementCost() const {
    return m_MovementCost;
}
}
namespace GameCore::Definition {
inline void Terrain::SetMovementCost(int32 movementCost) {
    m_MovementCost = movementCost;
}
}
namespace GameCore::Definition {
inline const char * Terrain::GetName() const {
    return m_Name.c_str();
}
}

namespace GameCore::Definition {
inline bool Terrain::IsShallowWater() const {
    return m_ShallowWater;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsShallowWater(bool shallowWater) {
    m_ShallowWater = shallowWater;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetSightModifier() const {
    return m_SightModifier;
}
}
namespace GameCore::Definition {
inline void Terrain::SetSightModifier(int32 sightModifier) {
    m_SightModifier = sightModifier;
}
}
namespace GameCore::Definition {
inline int32 Terrain::GetSightThroughModifier() const {
    return m_SightThroughModifier;
}
}
namespace GameCore::Definition {
inline void Terrain::SetSightThroughModifier(int32 sightThroughModifier) {
    m_SightThroughModifier = sightThroughModifier;
}
}
namespace GameCore::Definition {
inline const char * Terrain::GetTerrainType() const {
    return m_TerrainType.c_str();
}
}
namespace GameCore::Definition {
inline uint32 Terrain::GetTerrainTypeHash() const {
    return m_TerrainTypeHash;
}
}

namespace GameCore::Definition {
inline bool Terrain::IsWater() const {
    return m_Water;
}
}
namespace GameCore::Definition {
inline void Terrain::SetIsWater(bool water) {
    m_Water = water;
}
}
namespace GameCore::Definition {
inline void Terrain::SetImprovementAdjacentTerrainCollection(Improvement_ValidAdjacentTerrainReferenceCollection && improvementAdjacentTerrainCollection) {
    m_ImprovementAdjacentTerrainCollection = std::move(improvementAdjacentTerrainCollection);
}
}
namespace GameCore::Definition {
inline const Improvement_ValidTerrainReferenceCollection & Terrain::GetImprovementCollection() const {
    return m_ImprovementCollection;
}
}
namespace GameCore::Definition {
inline void Terrain::SetImprovementCollection(Improvement_ValidTerrainReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}
}
namespace GameCore::Definition {
inline void Terrain::SetStartBiasTerrainCollection(StartBiasTerrainReferenceCollection && startBiasTerrainCollection) {
    m_StartBiasTerrainCollection = std::move(startBiasTerrainCollection);
}
}
namespace GameCore::Definition {
inline void Terrain::SetTerrainClasses(TerrainClassReferenceCollection && terrainClasses) {
    m_TerrainClasses = std::move(terrainClasses);
}
}
namespace GameCore::Definition {
inline void Terrain::SetValidResources(ResourceReferenceCollection && validResources) {
    m_ValidResources = std::move(validResources);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2d61540
inline bool Terrain::IsMountain() const {
    return m_Mountain;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2211d70
void ResolveReferences_TerrainImprovementAdjacentTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & terrain, const GameCore::Definition::Improvement_ValidAdjacentTerrainCollection & improvement_ValidAdjacentTerrainDefinitions);
// XP2 declaration 0x2211d80
void ResolveReferences_TerrainImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & terrain, const GameCore::Definition::Improvement_ValidTerrainCollection & improvement_ValidTerrainDefinitions);
// XP2 declaration 0x2211d90
void ResolveReferences_TerrainStartBiasTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & terrain, const GameCore::Definition::StartBiasTerrainCollection & startBiasTerrainDefinitions);
// XP2 declaration 0x2211da0
void ResolveReferences_TerrainTerrainClasses(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & terrain, const GameCore::Definition::TerrainClassCollection & terrainClassDefinitions);
// XP2 declaration 0x2211db0
void ResolveReferences_TerrainValidResources(::Database::IDatabaseConnection1 * db, GameCore::Definition::TerrainCollection & terrain, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition

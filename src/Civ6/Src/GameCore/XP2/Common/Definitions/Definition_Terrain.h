#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

} // namespace GameCore::Definition

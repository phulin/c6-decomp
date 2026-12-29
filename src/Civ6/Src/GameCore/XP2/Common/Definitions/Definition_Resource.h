#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Resource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ResourceClassTypeHash;
    uint32 m_ResourceTypeHash;
    int32 m_Frequency;
    int32 m_Happiness;
    int32 m_RevealedEra;
    int32 m_SeaFrequency;
    ::String::Basic m_Name;
    ::String::Basic m_PeakEra;
    ::String::Basic m_ResourceClassType;
    ::String::Basic m_ResourceType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    bool m_AdjacentToLand : 1;
    bool m_Clumped : 1;
    bool m_LakeEligible : 1;
    bool m_NoRiver : 1;
    bool m_RequiresRiver : 1;
    GameCore::Definition::Resource_HarvestReferenceCollection m_Harvests;
    GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection m_ImprovementAdjacentResourceCollection;
    GameCore::Definition::Improvement_ValidResourceReferenceCollection m_ImprovementCollection;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    GameCore::Definition::ProjectReferenceCollection m_ResourceProjectCollection;
    GameCore::Definition::StartBiasResourceReferenceCollection m_StartBiasResourceCollection;
    GameCore::Definition::UnitReferenceCollection m_StrategicUnitCollection;
    GameCore::Definition::Resource_TradeRouteYieldReferenceCollection m_TradeRouteYieldChanges;
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;
    GameCore::Definition::Resource_YieldChangeReferenceCollection m_YieldChangeCollection;
public:
    // XP2 declaration 0x226b500
    Resource() = default;
    // XP2 declaration 0x227fb50
    // XP2 declaration 0x227fc10
    Resource(const GameCore::Definition::Resource &);
    Resource(GameCore::Definition::Resource &&);
    GameCore::Definition::Resource & operator=(const GameCore::Definition::Resource &);
    GameCore::Definition::Resource & operator=(GameCore::Definition::Resource &&);
    // XP2 declaration 0x2283780
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226b640
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fcd1c0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fccb0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe7d70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e33f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2d0cc20
    bool IsAdjacentToLand() const;
    // XP2 declaration 0x226b650
    void SetIsAdjacentToLand(bool adjacentToLand);
    bool IsClumped() const;
    // XP2 declaration 0x226b660
    void SetIsClumped(bool clumped);
    // XP2 declaration 0x2d85380
    int32 GetFrequency() const;
    // XP2 declaration 0x226b670
    void SetFrequency(int32 frequency);
    // XP2 declaration 0x2be57c0
    int32 GetHappiness() const;
    // XP2 declaration 0x226b680
    void SetHappiness(int32 happiness);
    // XP2 declaration 0x2d0cc00
    bool IsLakeEligible() const;
    // XP2 declaration 0x226b690
    void SetIsLakeEligible(bool lakeEligible);
    // XP2 declaration 0x264cae0
    const char * GetName() const;
    // XP2 declaration 0x2215160
    void SetName(const char * name);
    // XP2 declaration 0x2d0cbf0
    bool IsNoRiver() const;
    // XP2 declaration 0x226b6a0
    void SetIsNoRiver(bool noRiver);
    // XP2 declaration 0x2be57d0
    const char * GetPeakEra() const;
    // XP2 declaration 0x2215180
    void SetPeakEra(const char * peakEra);
    // XP2 declaration 0x2b74d70
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x22151a0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x242bf60
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2215200
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x2d0cc10
    bool IsRequiresRiver() const;
    // XP2 declaration 0x226b6b0
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x20f3600
    const char * GetResourceClassType() const;
    // XP2 declaration 0x20a0de0
    uint32 GetResourceClassTypeHash() const;
    // XP2 declaration 0x2215260
    void SetResourceClassType(const char * resourceClassType);
    // XP2 declaration 0x1fe6ad0
    const char * GetResourceType() const;
    // XP2 declaration 0x20dfa00
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x22152a0
    void SetResourceType(const char * resourceType);
    int32 GetRevealedEra() const;
    // XP2 declaration 0x226b6c0
    void SetRevealedEra(int32 revealedEra);
    // XP2 declaration 0x2d85390
    int32 GetSeaFrequency() const;
    // XP2 declaration 0x226b6d0
    void SetSeaFrequency(int32 seaFrequency);
    // XP2 declaration 0x21d5560
    const GameCore::Definition::Resource_HarvestReferenceCollection & GetHarvests() const;
    // XP2 declaration 0x231fb50
    void SetHarvests(GameCore::Definition::Resource_HarvestReferenceCollection && harvests);
    const GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection & GetImprovementAdjacentResourceCollection() const;
    // XP2 declaration 0x231fc10
    void SetImprovementAdjacentResourceCollection(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection);
    // XP2 declaration 0x2194c70
    const GameCore::Definition::Improvement_ValidResourceReferenceCollection & GetImprovementCollection() const;
    // XP2 declaration 0x231fc40
    void SetImprovementCollection(GameCore::Definition::Improvement_ValidResourceReferenceCollection && improvementCollection);
    // XP2 declaration 0x2b74860
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x231fc70
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x242bf90
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x231fca0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d68a0
    const GameCore::Definition::ProjectReferenceCollection & GetResourceProjectCollection() const;
    // XP2 declaration 0x231fcd0
    void SetResourceProjectCollection(GameCore::Definition::ProjectReferenceCollection && resourceProjectCollection);
    const GameCore::Definition::StartBiasResourceReferenceCollection & GetStartBiasResourceCollection() const;
    // XP2 declaration 0x231fd00
    void SetStartBiasResourceCollection(GameCore::Definition::StartBiasResourceReferenceCollection && startBiasResourceCollection);
    // XP2 declaration 0x20dff10
    const GameCore::Definition::UnitReferenceCollection & GetStrategicUnitCollection() const;
    // XP2 declaration 0x231fd30
    void SetStrategicUnitCollection(GameCore::Definition::UnitReferenceCollection && strategicUnitCollection);
    const GameCore::Definition::Resource_TradeRouteYieldReferenceCollection & GetTradeRouteYieldChanges() const;
    // XP2 declaration 0x2320020
    void SetTradeRouteYieldChanges(GameCore::Definition::Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges);
    // XP2 declaration 0x2d0cc80
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x23200e0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x21d6820
    const GameCore::Definition::Resource_YieldChangeReferenceCollection & GetYieldChangeCollection() const;
    // XP2 declaration 0x23203d0
    void SetYieldChangeCollection(GameCore::Definition::Resource_YieldChangeReferenceCollection && yieldChangeCollection);
    // XP2 declaration 0x231dd80
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource; }

namespace GameCore::Definition {

class ResourceCollectionBuilder {
public:
    // XP2 declaration 0x22152e0
    static GameCore::Definition::Resource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215530
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

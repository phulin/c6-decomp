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

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

// Linux XP2 RVA 0x1fcd1c0
inline uint32 Resource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20a0de0
inline uint32 Resource::GetResourceClassTypeHash() const {
    return m_ResourceClassTypeHash;
}

// Linux XP2 RVA 0x1fe7d70
inline uint32 Resource::GetTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x20dfa00
inline uint32 Resource::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

// Linux XP2 RVA 0x20dff10
inline const UnitReferenceCollection & Resource::GetStrategicUnitCollection() const {
    return m_StrategicUnitCollection;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
namespace GameCore::Definition {
inline void Resource::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Resource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Resource::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Resource::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetTypeName() const {
    return m_ResourceType.c_str();
}
}
namespace GameCore::Definition {
inline bool Resource::IsAdjacentToLand() const {
    return m_AdjacentToLand;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsAdjacentToLand(bool adjacentToLand) {
    m_AdjacentToLand = adjacentToLand;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsClumped(bool clumped) {
    m_Clumped = clumped;
}
}
namespace GameCore::Definition {
inline int32 Resource::GetFrequency() const {
    return m_Frequency;
}
}
namespace GameCore::Definition {
inline void Resource::SetFrequency(int32 frequency) {
    m_Frequency = frequency;
}
}
namespace GameCore::Definition {
inline int32 Resource::GetHappiness() const {
    return m_Happiness;
}
}
namespace GameCore::Definition {
inline void Resource::SetHappiness(int32 happiness) {
    m_Happiness = happiness;
}
}
namespace GameCore::Definition {
inline bool Resource::IsLakeEligible() const {
    return m_LakeEligible;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsLakeEligible(bool lakeEligible) {
    m_LakeEligible = lakeEligible;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetName() const {
    return m_Name.c_str();
}
}

namespace GameCore::Definition {
inline bool Resource::IsNoRiver() const {
    return m_NoRiver;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsNoRiver(bool noRiver) {
    m_NoRiver = noRiver;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetPeakEra() const {
    return m_PeakEra.c_str();
}
}

namespace GameCore::Definition {
inline const char * Resource::GetPrereqCivic() const {
    return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetPrereqTech() const {
    return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline bool Resource::IsRequiresRiver() const {
    return m_RequiresRiver;
}
}
namespace GameCore::Definition {
inline void Resource::SetIsRequiresRiver(bool requiresRiver) {
    m_RequiresRiver = requiresRiver;
}
}
namespace GameCore::Definition {
inline const char * Resource::GetResourceClassType() const {
    return m_ResourceClassType.c_str();
}
}

namespace GameCore::Definition {
inline const char * Resource::GetResourceType() const {
    return m_ResourceType.c_str();
}
}

namespace GameCore::Definition {
inline void Resource::SetRevealedEra(int32 revealedEra) {
    m_RevealedEra = revealedEra;
}
}
namespace GameCore::Definition {
inline int32 Resource::GetSeaFrequency() const {
    return m_SeaFrequency;
}
}
namespace GameCore::Definition {
inline void Resource::SetSeaFrequency(int32 seaFrequency) {
    m_SeaFrequency = seaFrequency;
}
}
namespace GameCore::Definition {
inline void Resource::SetHarvests(Resource_HarvestReferenceCollection && harvests) {
    m_Harvests = std::move(harvests);
}
}
namespace GameCore::Definition {
inline void Resource::SetImprovementAdjacentResourceCollection(Improvement_ValidAdjacentResourceReferenceCollection && improvementAdjacentResourceCollection) {
    m_ImprovementAdjacentResourceCollection = std::move(improvementAdjacentResourceCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetImprovementCollection(Improvement_ValidResourceReferenceCollection && improvementCollection) {
    m_ImprovementCollection = std::move(improvementCollection);
}
}
namespace GameCore::Definition {
inline const Civic * Resource::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}
}
namespace GameCore::Definition {
inline void Resource::SetPrereqCivicReference(const Civic * prereqCivicReference) {
    m_PrereqCivicReference = prereqCivicReference;
}
}
namespace GameCore::Definition {
inline const Technology * Resource::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}
}
namespace GameCore::Definition {
inline void Resource::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline const ProjectReferenceCollection & Resource::GetResourceProjectCollection() const {
    return m_ResourceProjectCollection;
}
}
namespace GameCore::Definition {
inline void Resource::SetResourceProjectCollection(ProjectReferenceCollection && resourceProjectCollection) {
    m_ResourceProjectCollection = std::move(resourceProjectCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetStartBiasResourceCollection(StartBiasResourceReferenceCollection && startBiasResourceCollection) {
    m_StartBiasResourceCollection = std::move(startBiasResourceCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetStrategicUnitCollection(UnitReferenceCollection && strategicUnitCollection) {
    m_StrategicUnitCollection = std::move(strategicUnitCollection);
}
}
namespace GameCore::Definition {
inline void Resource::SetTradeRouteYieldChanges(Resource_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    m_TradeRouteYieldChanges = std::move(tradeRouteYieldChanges);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Resource::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Resource::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Resource_YieldChangeReferenceCollection & Resource::GetYieldChangeCollection() const {
    return m_YieldChangeCollection;
}
}
namespace GameCore::Definition {
inline void Resource::SetYieldChangeCollection(Resource_YieldChangeReferenceCollection && yieldChangeCollection) {
    m_YieldChangeCollection = std::move(yieldChangeCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2194c70
inline const Improvement_ValidResourceReferenceCollection & Resource::GetImprovementCollection() const {
    return m_ImprovementCollection;
}

// Linux XP2 RVA 0x21d5560
inline const Resource_HarvestReferenceCollection & Resource::GetHarvests() const {
    return m_Harvests;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22118f0
void ResolveReferences_ResourceHarvests(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::Resource_HarvestCollection & resource_HarvestDefinitions);
// XP2 declaration 0x2211900
void ResolveReferences_ResourceImprovementAdjacentResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::Improvement_ValidAdjacentResourceCollection & improvement_ValidAdjacentResourceDefinitions);
// XP2 declaration 0x2211910
void ResolveReferences_ResourceImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::Improvement_ValidResourceCollection & improvement_ValidResourceDefinitions);
// XP2 declaration 0x2211920
void ResolveReferences_ResourcePrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2211930
void ResolveReferences_ResourcePrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2211940
void ResolveReferences_ResourceResourceProjectCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::ProjectCollection & projectDefinitions);
// XP2 declaration 0x2211950
void ResolveReferences_ResourceStartBiasResourceCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::StartBiasResourceCollection & startBiasResourceDefinitions);
// XP2 declaration 0x2211960
void ResolveReferences_ResourceStrategicUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::UnitCollection & unitDefinitions);
// XP2 declaration 0x2211970
void ResolveReferences_ResourceTradeRouteYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::Resource_TradeRouteYieldCollection & resource_TradeRouteYieldDefinitions);
// XP2 declaration 0x2211980
void ResolveReferences_ResourceValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x2211990
void ResolveReferences_ResourceYieldChangeCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::ResourceCollection & resource, const GameCore::Definition::Resource_YieldChangeCollection & resource_YieldChangeDefinitions);

} // namespace GameCore::Definition

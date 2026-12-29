#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Map final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MapSizeTypeHash;
    int32 m_Continents;
    int32 m_DefaultPlayers;
    int32 m_EstimatedNumCities;
    int32 m_FeatureGrainChange;
    int32 m_FogTilesPerBarbarianCamp;
    int32 m_GridHeight;
    int32 m_GridWidth;
    int32 m_NumCitiesPolicyCostMod;
    int32 m_NumCitiesTechCostMod;
    int32 m_NumCitiesUnhealthPercent;
    int32 m_NumNaturalWonders;
    int32 m_PlateValue;
    int32 m_ResearchPercent;
    int32 m_TargetNumCities;
    int32 m_TerrainGrainChange;
    int32 m_UnitNameModifier;
    ::String::Basic m_MapSizeType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Definition::Map_GreatPersonClassReferenceCollection m_GreatPersonClassesReference;
public:
    // XP2 declaration 0x223e600
    Map() = default;
    // XP2 declaration 0x227dda0
    // XP2 declaration 0x227dde0
    Map(const GameCore::Definition::Map &);
    Map(GameCore::Definition::Map &&);
    GameCore::Definition::Map & operator=(const GameCore::Definition::Map &);
    GameCore::Definition::Map & operator=(GameCore::Definition::Map &&);
    // XP2 declaration 0x22998b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223e690
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295bcd0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e40f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e4620
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ce00
    const char * GetTypeName() const;
    // XP2 declaration 0x2d199c0
    int32 GetContinents() const;
    // XP2 declaration 0x223e6a0
    void SetContinents(int32 continents);
    int32 GetDefaultPlayers() const;
    // XP2 declaration 0x223e6b0
    void SetDefaultPlayers(int32 defaultPlayers);
    const char * GetDescription() const;
    // XP2 declaration 0x2201e50
    void SetDescription(const char * description);
    int32 GetEstimatedNumCities() const;
    // XP2 declaration 0x223e6c0
    void SetEstimatedNumCities(int32 estimatedNumCities);
    int32 GetFeatureGrainChange() const;
    // XP2 declaration 0x223e6d0
    void SetFeatureGrainChange(int32 featureGrainChange);
    int32 GetFogTilesPerBarbarianCamp() const;
    // XP2 declaration 0x223e6e0
    void SetFogTilesPerBarbarianCamp(int32 fogTilesPerBarbarianCamp);
    // XP2 declaration 0x2974ba0
    int32 GetGridHeight() const;
    // XP2 declaration 0x223e6f0
    void SetGridHeight(int32 gridHeight);
    // XP2 declaration 0x2974b90
    int32 GetGridWidth() const;
    // XP2 declaration 0x223e700
    void SetGridWidth(int32 gridWidth);
    // XP2 declaration 0x2907330
    const char * GetMapSizeType() const;
    // XP2 declaration 0x2973e20
    uint32 GetMapSizeTypeHash() const;
    // XP2 declaration 0x2201eb0
    void SetMapSizeType(const char * mapSizeType);
    // XP2 declaration 0x295bce0
    const char * GetName() const;
    // XP2 declaration 0x2201ef0
    void SetName(const char * name);
    int32 GetNumCitiesPolicyCostMod() const;
    // XP2 declaration 0x223e710
    void SetNumCitiesPolicyCostMod(int32 numCitiesPolicyCostMod);
    int32 GetNumCitiesTechCostMod() const;
    // XP2 declaration 0x223e720
    void SetNumCitiesTechCostMod(int32 numCitiesTechCostMod);
    int32 GetNumCitiesUnhealthPercent() const;
    // XP2 declaration 0x223e730
    void SetNumCitiesUnhealthPercent(int32 numCitiesUnhealthPercent);
    int32 GetNumNaturalWonders() const;
    // XP2 declaration 0x223e740
    void SetNumNaturalWonders(int32 numNaturalWonders);
    int32 GetPlateValue() const;
    // XP2 declaration 0x223e750
    void SetPlateValue(int32 plateValue);
    int32 GetResearchPercent() const;
    // XP2 declaration 0x223e760
    void SetResearchPercent(int32 researchPercent);
    int32 GetTargetNumCities() const;
    // XP2 declaration 0x223e770
    void SetTargetNumCities(int32 targetNumCities);
    int32 GetTerrainGrainChange() const;
    // XP2 declaration 0x223e780
    void SetTerrainGrainChange(int32 terrainGrainChange);
    int32 GetUnitNameModifier() const;
    // XP2 declaration 0x223e790
    void SetUnitNameModifier(int32 unitNameModifier);
    // XP2 declaration 0x29d4120
    const GameCore::Definition::Map_GreatPersonClassReferenceCollection & GetGreatPersonClassesReference() const;
    // XP2 declaration 0x2299b90
    void SetGreatPersonClassesReference(GameCore::Definition::Map_GreatPersonClassReferenceCollection && greatPersonClassesReference);
    // XP2 declaration 0x231cdd0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Map; }

namespace GameCore::Definition {

class MapCollectionBuilder {
public:
    // XP2 declaration 0x2201f10
    static GameCore::Definition::Map * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22021c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22021d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

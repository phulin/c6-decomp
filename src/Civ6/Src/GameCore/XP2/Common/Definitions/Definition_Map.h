#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Map::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Map::SetContinents(int32 continents) {
    this->m_Continents = continents;
}
inline void GameCore::Definition::Map::SetDefaultPlayers(int32 defaultPlayers) {
    this->m_DefaultPlayers = defaultPlayers;
}
inline void GameCore::Definition::Map::SetEstimatedNumCities(int32 estimatedNumCities) {
    this->m_EstimatedNumCities = estimatedNumCities;
}
inline void GameCore::Definition::Map::SetFeatureGrainChange(int32 featureGrainChange) {
    this->m_FeatureGrainChange = featureGrainChange;
}
inline void GameCore::Definition::Map::SetFogTilesPerBarbarianCamp(int32 fogTilesPerBarbarianCamp) {
    this->m_FogTilesPerBarbarianCamp = fogTilesPerBarbarianCamp;
}
inline void GameCore::Definition::Map::SetGridHeight(int32 gridHeight) {
    this->m_GridHeight = gridHeight;
}
inline void GameCore::Definition::Map::SetGridWidth(int32 gridWidth) {
    this->m_GridWidth = gridWidth;
}
inline void GameCore::Definition::Map::SetNumCitiesPolicyCostMod(int32 numCitiesPolicyCostMod) {
    this->m_NumCitiesPolicyCostMod = numCitiesPolicyCostMod;
}
inline void GameCore::Definition::Map::SetNumCitiesTechCostMod(int32 numCitiesTechCostMod) {
    this->m_NumCitiesTechCostMod = numCitiesTechCostMod;
}
inline void GameCore::Definition::Map::SetNumCitiesUnhealthPercent(int32 numCitiesUnhealthPercent) {
    this->m_NumCitiesUnhealthPercent = numCitiesUnhealthPercent;
}
inline void GameCore::Definition::Map::SetNumNaturalWonders(int32 numNaturalWonders) {
    this->m_NumNaturalWonders = numNaturalWonders;
}
inline void GameCore::Definition::Map::SetPlateValue(int32 plateValue) {
    this->m_PlateValue = plateValue;
}
inline void GameCore::Definition::Map::SetResearchPercent(int32 researchPercent) {
    this->m_ResearchPercent = researchPercent;
}
inline void GameCore::Definition::Map::SetTargetNumCities(int32 targetNumCities) {
    this->m_TargetNumCities = targetNumCities;
}
inline void GameCore::Definition::Map::SetTerrainGrainChange(int32 terrainGrainChange) {
    this->m_TerrainGrainChange = terrainGrainChange;
}
inline void GameCore::Definition::Map::SetUnitNameModifier(int32 unitNameModifier) {
    this->m_UnitNameModifier = unitNameModifier;
}
inline int32 GameCore::Definition::Map::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Map::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Map::GetTypeHash() const {
    return m_MapSizeTypeHash;
}
inline uint32 GameCore::Definition::Map::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::Map::GetMapSizeTypeHash() const {
    return m_MapSizeTypeHash;
}
inline int32 GameCore::Definition::Map::GetGridWidth() const {
    return m_GridWidth;
}
inline int32 GameCore::Definition::Map::GetGridHeight() const {
    return m_GridHeight;
}
inline int32 GameCore::Definition::Map::GetContinents() const {
    return m_Continents;
}

namespace GameCore::Definition {
inline void Map::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Map::GetTypeName() const {
    return m_MapSizeType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Map::GetMapSizeType() const {
    return m_MapSizeType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Map::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const Map_GreatPersonClassReferenceCollection & Map::GetGreatPersonClassesReference() const {
    return m_GreatPersonClassesReference;
}
}
namespace GameCore::Definition {
inline void Map::SetGreatPersonClassesReference(Map_GreatPersonClassReferenceCollection && greatPersonClassesReference) {
    m_GreatPersonClassesReference = std::move(greatPersonClassesReference);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22021e0
void ResolveReferences_MapGreatPersonClassesReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MapCollection & map, const GameCore::Definition::Map_GreatPersonClassCollection & map_GreatPersonClassDefinitions);

} // namespace GameCore::Definition

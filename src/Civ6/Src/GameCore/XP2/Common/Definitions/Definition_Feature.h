#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Feature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    uint32 m_AddCivicHash;
    uint32 m_RemoveTechHash;
    int32 m_AntiquityPriority;
    int32 m_Appeal;
    int32 m_DangerValue;
    int32 m_DefenseModifier;
    int32 m_MaxDistanceLand;
    int32 m_MinDistanceLand;
    int32 m_MinDistanceNW;
    int32 m_MovementChange;
    int32 m_SightThroughModifier;
    int32 m_Tiles;
    ::String::Basic m_FeatureType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AddCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CustomPlacement;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Quote;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_QuoteAudio;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RemoveTech;
    bool m_AddsFreshWater : 1;
    bool m_Adjacent : 1;
    bool m_Coast : 1;
    bool m_DoubleAdjacentTerrainYield : 1;
    bool m_FollowRulesInWB : 1;
    bool m_Forest : 1;
    bool m_Impassable : 1;
    bool m_Lake : 1;
    bool m_NaturalWonder : 1;
    bool m_NoAdjacentFeatures : 1;
    bool m_NoCoast : 1;
    bool m_NoResource : 1;
    bool m_NoRiver : 1;
    bool m_NotCliff : 1;
    bool m_NotNearFeature : 1;
    bool m_Removable : 1;
    bool m_RequiresRiver : 1;
    bool m_Settlement : 1;
    const GameCore::Definition::Civic * m_AddCivicReference;
    GameCore::Definition::FeatureReferenceCollection m_AdjacentFeatures;
    GameCore::Definition::TerrainReferenceCollection m_AdjacentTerrains;
    GameCore::Definition::Feature_AdjacentYieldReferenceCollection m_AdjacentYields;
    GameCore::Definition::Feature_RemoveReferenceCollection m_FeatureRemoveCollection;
    GameCore::Definition::TerrainReferenceCollection m_NotAdjacentTerrains;
    GameCore::Definition::FeatureReferenceCollection m_NotNearFeatures;
    const GameCore::Definition::Technology * m_RemoveTechReference;
    GameCore::Definition::StartBiasFeatureReferenceCollection m_StartBiasFeatureCollection;
    GameCore::Definition::Feature_UnitMovementReferenceCollection m_UnitMovements;
    GameCore::Definition::TerrainReferenceCollection m_ValidTerrains;
    GameCore::Definition::Feature_YieldChangeReferenceCollection m_YieldChanges;
public:
    // XP2 declaration 0x2233700
    Feature() = default;
    // XP2 declaration 0x227bce0
    // XP2 declaration 0x227bdd0
    Feature(const GameCore::Definition::Feature &);
    Feature(GameCore::Definition::Feature &&);
    GameCore::Definition::Feature & operator=(const GameCore::Definition::Feature &);
    GameCore::Definition::Feature & operator=(GameCore::Definition::Feature &&);
    // XP2 declaration 0x2281fe0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22338a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fe8250
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cac00
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe7fb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e32b0
    const char * GetTypeName() const;
    const char * GetAddCivic() const;
    uint32 GetAddCivicHash() const;
    // XP2 declaration 0x21f8940
    void SetAddCivic(const char * addCivic);
    // XP2 declaration 0x2bcade0
    bool IsAddsFreshWater() const;
    // XP2 declaration 0x22338b0
    void SetIsAddsFreshWater(bool addsFreshWater);
    bool IsAdjacent() const;
    // XP2 declaration 0x22338d0
    void SetIsAdjacent(bool adjacent);
    // XP2 declaration 0x2961080
    int32 GetAntiquityPriority() const;
    // XP2 declaration 0x22338f0
    void SetAntiquityPriority(int32 antiquityPriority);
    // XP2 declaration 0x21d6770
    int32 GetAppeal() const;
    // XP2 declaration 0x2233900
    void SetAppeal(int32 appeal);
    // XP2 declaration 0x2d19be0
    bool IsCoast() const;
    // XP2 declaration 0x2233910
    void SetIsCoast(bool coast);
    // XP2 declaration 0x2d19cf0
    const char * GetCustomPlacement() const;
    // XP2 declaration 0x21f89c0
    void SetCustomPlacement(const char * customPlacement);
    // XP2 declaration 0x2143420
    int32 GetDangerValue() const;
    // XP2 declaration 0x2233930
    void SetDangerValue(int32 dangerValue);
    // XP2 declaration 0x2bcada0
    int32 GetDefenseModifier() const;
    // XP2 declaration 0x2233940
    void SetDefenseModifier(int32 defenseModifier);
    const char * GetDescription() const;
    // XP2 declaration 0x21f8a20
    void SetDescription(const char * description);
    // XP2 declaration 0x2bf6a00
    bool IsDoubleAdjacentTerrainYield() const;
    // XP2 declaration 0x2233950
    void SetIsDoubleAdjacentTerrainYield(bool doubleAdjacentTerrainYield);
    // XP2 declaration 0x1fe6aa0
    const char * GetFeatureType() const;
    // XP2 declaration 0x20a11a0
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f8a80
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2d19bc0
    bool IsFollowRulesInWB() const;
    // XP2 declaration 0x2233970
    void SetIsFollowRulesInWB(bool followRulesInWB);
    // XP2 declaration 0x2422b60
    bool IsForest() const;
    // XP2 declaration 0x2233990
    void SetIsForest(bool forest);
    // XP2 declaration 0x2d19d60
    bool IsImpassable() const;
    // XP2 declaration 0x22339b0
    void SetIsImpassable(bool impassable);
    // XP2 declaration 0x2d19920
    bool IsLake() const;
    // XP2 declaration 0x22339d0
    void SetIsLake(bool lake);
    // XP2 declaration 0x2d19c20
    int32 GetMaxDistanceLand() const;
    // XP2 declaration 0x22339f0
    void SetMaxDistanceLand(int32 maxDistanceLand);
    // XP2 declaration 0x2d19c30
    int32 GetMinDistanceLand() const;
    // XP2 declaration 0x2233a00
    void SetMinDistanceLand(int32 minDistanceLand);
    // XP2 declaration 0x2d19cc0
    int32 GetMinDistanceNW() const;
    // XP2 declaration 0x2233a10
    void SetMinDistanceNW(int32 minDistanceNW);
    // XP2 declaration 0x2bcad70
    int32 GetMovementChange() const;
    // XP2 declaration 0x2233a20
    void SetMovementChange(int32 movementChange);
    // XP2 declaration 0x285fc90
    const char * GetName() const;
    // XP2 declaration 0x21f8ac0
    void SetName(const char * name);
    // XP2 declaration 0x2194af0
    bool IsNaturalWonder() const;
    // XP2 declaration 0x2233a30
    void SetIsNaturalWonder(bool naturalWonder);
    // XP2 declaration 0x2d19c10
    bool IsNoAdjacentFeatures() const;
    // XP2 declaration 0x2233a50
    void SetIsNoAdjacentFeatures(bool noAdjacentFeatures);
    // XP2 declaration 0x2d19bd0
    bool IsNoCoast() const;
    // XP2 declaration 0x2233a70
    void SetIsNoCoast(bool noCoast);
    // XP2 declaration 0x2d0cc30
    bool IsNoResource() const;
    // XP2 declaration 0x2233a90
    void SetIsNoResource(bool noResource);
    // XP2 declaration 0x2d19bf0
    bool IsNoRiver() const;
    // XP2 declaration 0x2233ab0
    void SetIsNoRiver(bool noRiver);
    bool IsNotCliff() const;
    // XP2 declaration 0x2233ad0
    void SetIsNotCliff(bool notCliff);
    bool IsNotNearFeature() const;
    // XP2 declaration 0x2233af0
    void SetIsNotNearFeature(bool notNearFeature);
    const char * GetQuote() const;
    // XP2 declaration 0x21f8ae0
    void SetQuote(const char * quote);
    const char * GetQuoteAudio() const;
    // XP2 declaration 0x21f8b50
    void SetQuoteAudio(const char * quoteAudio);
    // XP2 declaration 0x1fe25e0
    bool IsRemovable() const;
    // XP2 declaration 0x2233b10
    void SetIsRemovable(bool removable);
    const char * GetRemoveTech() const;
    uint32 GetRemoveTechHash() const;
    // XP2 declaration 0x21f8bc0
    void SetRemoveTech(const char * removeTech);
    // XP2 declaration 0x2d19c00
    bool IsRequiresRiver() const;
    // XP2 declaration 0x2233b30
    void SetIsRequiresRiver(bool requiresRiver);
    // XP2 declaration 0x28bdf10
    bool IsSettlement() const;
    // XP2 declaration 0x2233b50
    void SetIsSettlement(bool settlement);
    // XP2 declaration 0x2c48150
    int32 GetSightThroughModifier() const;
    // XP2 declaration 0x2233b70
    void SetSightThroughModifier(int32 sightThroughModifier);
    // XP2 declaration 0x2d19910
    int32 GetTiles() const;
    // XP2 declaration 0x2233b80
    void SetTiles(int32 tiles);
    // XP2 declaration 0x2bd3d20
    const GameCore::Definition::Civic * GetAddCivicReference() const;
    // XP2 declaration 0x22929d0
    void SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference);
    // XP2 declaration 0x2d19c70
    const GameCore::Definition::FeatureReferenceCollection & GetAdjacentFeatures() const;
    // XP2 declaration 0x2292a00
    void SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures);
    // XP2 declaration 0x2d19c40
    const GameCore::Definition::TerrainReferenceCollection & GetAdjacentTerrains() const;
    // XP2 declaration 0x2292a30
    void SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains);
    // XP2 declaration 0x2bf6a90
    const GameCore::Definition::Feature_AdjacentYieldReferenceCollection & GetAdjacentYields() const;
    // XP2 declaration 0x2292d20
    void SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields);
    // XP2 declaration 0x21d6780
    const GameCore::Definition::Feature_RemoveReferenceCollection & GetFeatureRemoveCollection() const;
    // XP2 declaration 0x22930a0
    void SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection);
    // XP2 declaration 0x2d19c80
    const GameCore::Definition::TerrainReferenceCollection & GetNotAdjacentTerrains() const;
    // XP2 declaration 0x2293160
    void SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains);
    // XP2 declaration 0x2d19ca0
    const GameCore::Definition::FeatureReferenceCollection & GetNotNearFeatures() const;
    // XP2 declaration 0x2293190
    void SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures);
    // XP2 declaration 0x26d1570
    const GameCore::Definition::Technology * GetRemoveTechReference() const;
    // XP2 declaration 0x22931c0
    void SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference);
    const GameCore::Definition::StartBiasFeatureReferenceCollection & GetStartBiasFeatureCollection() const;
    // XP2 declaration 0x22931f0
    void SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection);
    // XP2 declaration 0x294ad50
    const GameCore::Definition::Feature_UnitMovementReferenceCollection & GetUnitMovements() const;
    // XP2 declaration 0x22934e0
    void SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements);
    // XP2 declaration 0x2d19cb0
    const GameCore::Definition::TerrainReferenceCollection & GetValidTerrains() const;
    // XP2 declaration 0x22935a0
    void SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains);
    // XP2 declaration 0x21d6720
    const GameCore::Definition::Feature_YieldChangeReferenceCollection & GetYieldChanges() const;
    // XP2 declaration 0x2293890
    void SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges);
    // XP2 declaration 0x231bf00
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature; }

namespace GameCore::Definition {

class FeatureCollectionBuilder {
public:
    // XP2 declaration 0x21f8c40
    static GameCore::Definition::Feature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9150
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2194af0
inline bool Feature::IsNaturalWonder() const {
    return m_NaturalWonder;
}

// Linux XP2 RVA 0x1fe8250
inline uint32 Feature::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20a11a0
inline uint32 Feature::GetFeatureTypeHash() const {
    return m_FeatureTypeHash;
}

// Linux XP2 RVA 0x1fe25e0
inline bool Feature::IsRemovable() const {
    return m_Removable;
}

// Linux XP2 RVA 0x21d6780
inline const Feature_RemoveReferenceCollection & Feature::GetFeatureRemoveCollection() const {
    return m_FeatureRemoveCollection;
}

// Linux XP2 RVA 0x1fe7fb0
inline uint32 Feature::GetTypeHash() const {
    return m_FeatureTypeHash;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
namespace GameCore::Definition {
inline void Feature::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Feature::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Feature::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Feature::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetTypeName() const {
    return m_FeatureType.c_str();
}
}
namespace GameCore::Definition {
inline bool Feature::IsAddsFreshWater() const {
    return m_AddsFreshWater;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsAddsFreshWater(bool addsFreshWater) {
    m_AddsFreshWater = addsFreshWater;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsAdjacent(bool adjacent) {
    m_Adjacent = adjacent;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetAntiquityPriority() const {
    return m_AntiquityPriority;
}
}
namespace GameCore::Definition {
inline void Feature::SetAntiquityPriority(int32 antiquityPriority) {
    m_AntiquityPriority = antiquityPriority;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetAppeal() const {
    return m_Appeal;
}
}
namespace GameCore::Definition {
inline void Feature::SetAppeal(int32 appeal) {
    m_Appeal = appeal;
}
}
namespace GameCore::Definition {
inline bool Feature::IsCoast() const {
    return m_Coast;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsCoast(bool coast) {
    m_Coast = coast;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetCustomPlacement() const {
    return m_CustomPlacement.IsValid() ? m_CustomPlacement.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetDangerValue() const {
    return m_DangerValue;
}
}
namespace GameCore::Definition {
inline void Feature::SetDangerValue(int32 dangerValue) {
    m_DangerValue = dangerValue;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetDefenseModifier() const {
    return m_DefenseModifier;
}
}
namespace GameCore::Definition {
inline void Feature::SetDefenseModifier(int32 defenseModifier) {
    m_DefenseModifier = defenseModifier;
}
}
namespace GameCore::Definition {
inline bool Feature::IsDoubleAdjacentTerrainYield() const {
    return m_DoubleAdjacentTerrainYield;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsDoubleAdjacentTerrainYield(bool doubleAdjacentTerrainYield) {
    m_DoubleAdjacentTerrainYield = doubleAdjacentTerrainYield;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetFeatureType() const {
    return m_FeatureType.c_str();
}
}

namespace GameCore::Definition {
inline bool Feature::IsFollowRulesInWB() const {
    return m_FollowRulesInWB;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsFollowRulesInWB(bool followRulesInWB) {
    m_FollowRulesInWB = followRulesInWB;
}
}
namespace GameCore::Definition {
inline bool Feature::IsForest() const {
    return m_Forest;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsForest(bool forest) {
    m_Forest = forest;
}
}
namespace GameCore::Definition {
inline bool Feature::IsImpassable() const {
    return m_Impassable;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsImpassable(bool impassable) {
    m_Impassable = impassable;
}
}
namespace GameCore::Definition {
inline bool Feature::IsLake() const {
    return m_Lake;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsLake(bool lake) {
    m_Lake = lake;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMaxDistanceLand() const {
    return m_MaxDistanceLand;
}
}
namespace GameCore::Definition {
inline void Feature::SetMaxDistanceLand(int32 maxDistanceLand) {
    m_MaxDistanceLand = maxDistanceLand;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMinDistanceLand() const {
    return m_MinDistanceLand;
}
}
namespace GameCore::Definition {
inline void Feature::SetMinDistanceLand(int32 minDistanceLand) {
    m_MinDistanceLand = minDistanceLand;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMinDistanceNW() const {
    return m_MinDistanceNW;
}
}
namespace GameCore::Definition {
inline void Feature::SetMinDistanceNW(int32 minDistanceNW) {
    m_MinDistanceNW = minDistanceNW;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetMovementChange() const {
    return m_MovementChange;
}
}
namespace GameCore::Definition {
inline void Feature::SetMovementChange(int32 movementChange) {
    m_MovementChange = movementChange;
}
}
namespace GameCore::Definition {
inline const char * Feature::GetName() const {
    return m_Name.c_str();
}
}

namespace GameCore::Definition {
inline void Feature::SetIsNaturalWonder(bool naturalWonder) {
    m_NaturalWonder = naturalWonder;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoAdjacentFeatures() const {
    return m_NoAdjacentFeatures;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoAdjacentFeatures(bool noAdjacentFeatures) {
    m_NoAdjacentFeatures = noAdjacentFeatures;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoCoast() const {
    return m_NoCoast;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoCoast(bool noCoast) {
    m_NoCoast = noCoast;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoResource() const {
    return m_NoResource;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoResource(bool noResource) {
    m_NoResource = noResource;
}
}
namespace GameCore::Definition {
inline bool Feature::IsNoRiver() const {
    return m_NoRiver;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNoRiver(bool noRiver) {
    m_NoRiver = noRiver;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNotCliff(bool notCliff) {
    m_NotCliff = notCliff;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsNotNearFeature(bool notNearFeature) {
    m_NotNearFeature = notNearFeature;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsRemovable(bool removable) {
    m_Removable = removable;
}
}
namespace GameCore::Definition {
inline bool Feature::IsRequiresRiver() const {
    return m_RequiresRiver;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsRequiresRiver(bool requiresRiver) {
    m_RequiresRiver = requiresRiver;
}
}
namespace GameCore::Definition {
inline bool Feature::IsSettlement() const {
    return m_Settlement;
}
}
namespace GameCore::Definition {
inline void Feature::SetIsSettlement(bool settlement) {
    m_Settlement = settlement;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetSightThroughModifier() const {
    return m_SightThroughModifier;
}
}
namespace GameCore::Definition {
inline void Feature::SetSightThroughModifier(int32 sightThroughModifier) {
    m_SightThroughModifier = sightThroughModifier;
}
}
namespace GameCore::Definition {
inline int32 Feature::GetTiles() const {
    return m_Tiles;
}
}
namespace GameCore::Definition {
inline void Feature::SetTiles(int32 tiles) {
    m_Tiles = tiles;
}
}
namespace GameCore::Definition {
inline const Civic * Feature::GetAddCivicReference() const {
    return m_AddCivicReference;
}
}
namespace GameCore::Definition {
inline void Feature::SetAddCivicReference(const Civic * addCivicReference) {
    m_AddCivicReference = addCivicReference;
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Feature::GetAdjacentFeatures() const {
    return m_AdjacentFeatures;
}
}
namespace GameCore::Definition {
inline void Feature::SetAdjacentFeatures(FeatureReferenceCollection && adjacentFeatures) {
    m_AdjacentFeatures = std::move(adjacentFeatures);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Feature::GetAdjacentTerrains() const {
    return m_AdjacentTerrains;
}
}
namespace GameCore::Definition {
inline void Feature::SetAdjacentTerrains(TerrainReferenceCollection && adjacentTerrains) {
    m_AdjacentTerrains = std::move(adjacentTerrains);
}
}
namespace GameCore::Definition {
inline const Feature_AdjacentYieldReferenceCollection & Feature::GetAdjacentYields() const {
    return m_AdjacentYields;
}
}
namespace GameCore::Definition {
inline void Feature::SetAdjacentYields(Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    m_AdjacentYields = std::move(adjacentYields);
}
}
namespace GameCore::Definition {
inline void Feature::SetFeatureRemoveCollection(Feature_RemoveReferenceCollection && featureRemoveCollection) {
    m_FeatureRemoveCollection = std::move(featureRemoveCollection);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Feature::GetNotAdjacentTerrains() const {
    return m_NotAdjacentTerrains;
}
}
namespace GameCore::Definition {
inline void Feature::SetNotAdjacentTerrains(TerrainReferenceCollection && notAdjacentTerrains) {
    m_NotAdjacentTerrains = std::move(notAdjacentTerrains);
}
}
namespace GameCore::Definition {
inline const FeatureReferenceCollection & Feature::GetNotNearFeatures() const {
    return m_NotNearFeatures;
}
}
namespace GameCore::Definition {
inline void Feature::SetNotNearFeatures(FeatureReferenceCollection && notNearFeatures) {
    m_NotNearFeatures = std::move(notNearFeatures);
}
}
namespace GameCore::Definition {
inline void Feature::SetRemoveTechReference(const Technology * removeTechReference) {
    m_RemoveTechReference = removeTechReference;
}
}
namespace GameCore::Definition {
inline void Feature::SetStartBiasFeatureCollection(StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    m_StartBiasFeatureCollection = std::move(startBiasFeatureCollection);
}
}
namespace GameCore::Definition {
inline const Feature_UnitMovementReferenceCollection & Feature::GetUnitMovements() const {
    return m_UnitMovements;
}
}
namespace GameCore::Definition {
inline void Feature::SetUnitMovements(Feature_UnitMovementReferenceCollection && unitMovements) {
    m_UnitMovements = std::move(unitMovements);
}
}
namespace GameCore::Definition {
inline const TerrainReferenceCollection & Feature::GetValidTerrains() const {
    return m_ValidTerrains;
}
}
namespace GameCore::Definition {
inline void Feature::SetValidTerrains(TerrainReferenceCollection && validTerrains) {
    m_ValidTerrains = std::move(validTerrains);
}
}
namespace GameCore::Definition {
inline const Feature_YieldChangeReferenceCollection & Feature::GetYieldChanges() const {
    return m_YieldChanges;
}
}
namespace GameCore::Definition {
inline void Feature::SetYieldChanges(Feature_YieldChangeReferenceCollection && yieldChanges) {
    m_YieldChanges = std::move(yieldChanges);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d1570
inline const Technology * Feature::GetRemoveTechReference() const {
    return m_RemoveTechReference;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f9160
void ResolveReferences_FeatureAddCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21f9170
void ResolveReferences_FeatureAdjacentFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21f9180
void ResolveReferences_FeatureAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21f9190
void ResolveReferences_FeatureAdjacentYields(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::Feature_AdjacentYieldCollection & feature_AdjacentYieldDefinitions);
// XP2 declaration 0x21f91a0
void ResolveReferences_FeatureFeatureRemoveCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::Feature_RemoveCollection & feature_RemoveDefinitions);
// XP2 declaration 0x21f91b0
void ResolveReferences_FeatureNotAdjacentTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21f91c0
void ResolveReferences_FeatureNotNearFeatures(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21f91d0
void ResolveReferences_FeatureRemoveTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21f91e0
void ResolveReferences_FeatureStartBiasFeatureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::StartBiasFeatureCollection & startBiasFeatureDefinitions);
// XP2 declaration 0x21f91f0
void ResolveReferences_FeatureUnitMovements(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::Feature_UnitMovementCollection & feature_UnitMovementDefinitions);
// XP2 declaration 0x21f9200
void ResolveReferences_FeatureValidTerrains(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::TerrainCollection & terrainDefinitions);
// XP2 declaration 0x21f9210
void ResolveReferences_FeatureYieldChanges(::Database::IDatabaseConnection1 * db, GameCore::Definition::FeatureCollection & feature, const GameCore::Definition::Feature_YieldChangeCollection & feature_YieldChangeDefinitions);

} // namespace GameCore::Definition

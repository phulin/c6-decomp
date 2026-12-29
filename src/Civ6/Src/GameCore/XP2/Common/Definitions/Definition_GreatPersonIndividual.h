#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Feature; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class GreatWorkObjectType; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GreatPersonIndividual final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GenderHash;
    uint32 m_GreatPersonIndividualTypeHash;
    uint32 m_ActionEffectTextOverrideHash;
    uint32 m_ActionNameTextOverrideHash;
    uint32 m_ActionRequiresCityGreatWorkObjectTypeHash;
    uint32 m_ActionRequiresCompletedDistrictTypeHash;
    uint32 m_ActionRequiresMilitaryUnitDomainHash;
    uint32 m_ActionRequiresMissingBuildingTypeHash;
    uint32 m_ActionRequiresOnOrAdjacentFeatureTypeHash;
    uint32 m_ActionRequiresUnitMilitaryFormationHash;
    uint32 m_BirthEffectTextOverrideHash;
    uint32 m_BirthNameTextOverrideHash;
    int32 m_ActionCharges;
    GameCore::Optional<int> m_ActionRequiresEnemyMilitaryUnitWithinXTiles;
    GameCore::Optional<int> m_ActionRequiresGoldCost;
    GameCore::Optional<int> m_ActionRequiresLandMilitaryUnitWithinXTiles;
    GameCore::Optional<int> m_AreaHighlightRadius;
    ::String::Basic m_EraType;
    ::String::Basic m_Gender;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_GreatPersonIndividualType;
    ::String::Basic m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionEffectTextOverride;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionNameTextOverride;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresCityGreatWorkObjectType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresCompletedDistrictType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresMilitaryUnitDomain;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresMissingBuildingType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresNearbyUnitWithTagA;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresNearbyUnitWithTagB;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresOnOrAdjacentFeatureType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ActionRequiresUnitMilitaryFormation;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BirthEffectTextOverride;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BirthNameTextOverride;
    bool m_ActionEffectTileHighlighting : 1;
    bool m_ActionRequiresAdjacentBarbarianUnit : 1;
    bool m_ActionRequiresAdjacentMountain : 1;
    bool m_ActionRequiresAdjacentOwnedTile : 1;
    bool m_ActionRequiresCityStateTerritory : 1;
    bool m_ActionRequiresEnemyTerritory : 1;
    bool m_ActionRequiresIncompleteSpaceRaceProject : 1;
    bool m_ActionRequiresIncompleteWonder : 1;
    bool m_ActionRequiresNoMilitaryUnit : 1;
    bool m_ActionRequiresNonHostileTerritory : 1;
    bool m_ActionRequiresOnOrAdjacentNaturalWonder : 1;
    bool m_ActionRequiresOwnedTile : 1;
    bool m_ActionRequiresPlayerRelicSlot : 1;
    bool m_ActionRequiresSuzerainTerritory : 1;
    bool m_ActionRequiresUnitCanGainExperience : 1;
    bool m_ActionRequiresUnownedTile : 1;
    bool m_ActionRequiresVisibleLuxury : 1;
    const GameCore::Definition::GreatWorkObjectType * m_ActionRequiresCityGreatWorkObjectTypeReference;
    const GameCore::Definition::District * m_ActionRequiresCompletedDistrictReference;
    const GameCore::Definition::Building * m_ActionRequiresMissingBuildingTypeReference;
    const GameCore::Definition::Feature * m_ActionRequiresOnOrAdjacentFeatureTypeReference;
    const GameCore::Definition::Era * m_EraReference;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
    GameCore::Definition::GreatWorkReferenceCollection m_GreatWorkCollection;
public:
    // XP2 declaration 0x2237c20
    GreatPersonIndividual() = default;
    // Linux XP2 RVA 0x227cc60 (implicit ~GreatPersonIndividual)
    // Linux XP2 RVA 0x227cd50 (deleting ~GreatPersonIndividual)

    GreatPersonIndividual(const GameCore::Definition::GreatPersonIndividual &);
    GreatPersonIndividual(GameCore::Definition::GreatPersonIndividual &&);
    GameCore::Definition::GreatPersonIndividual & operator=(const GameCore::Definition::GreatPersonIndividual &);
    GameCore::Definition::GreatPersonIndividual & operator=(GameCore::Definition::GreatPersonIndividual &&);
    // XP2 declaration 0x228cce0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2237eb0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20591d0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d8020
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d8540
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c730
    const char * GetTypeName() const;
    // XP2 declaration 0x29d3d80
    int32 GetActionCharges() const;
    // XP2 declaration 0x2237ec0
    void SetActionCharges(int32 actionCharges);
    // XP2 declaration 0x29d4080
    const char * GetActionEffectTextOverride() const;
    uint32 GetActionEffectTextOverrideHash() const;
    // XP2 declaration 0x21fc5d0
    void SetActionEffectTextOverride(const char * actionEffectTextOverride);
    bool IsActionEffectTileHighlighting() const;
    // XP2 declaration 0x2237ed0
    void SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting);
    // XP2 declaration 0x29d3d40
    const char * GetActionNameTextOverride() const;
    uint32 GetActionNameTextOverrideHash() const;
    // XP2 declaration 0x21fc650
    void SetActionNameTextOverride(const char * actionNameTextOverride);
    // XP2 declaration 0x29d3df0
    bool IsActionRequiresAdjacentBarbarianUnit() const;
    // XP2 declaration 0x2237ef0
    void SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit);
    // XP2 declaration 0x29d3e00
    bool IsActionRequiresAdjacentMountain() const;
    // XP2 declaration 0x2237f10
    void SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain);
    // XP2 declaration 0x29d3e10
    bool IsActionRequiresAdjacentOwnedTile() const;
    // XP2 declaration 0x2237f30
    void SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile);
    // XP2 declaration 0x29d3e20
    const char * GetActionRequiresCityGreatWorkObjectType() const;
    uint32 GetActionRequiresCityGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fc6d0
    void SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType);
    // XP2 declaration 0x29d3dd0
    bool IsActionRequiresCityStateTerritory() const;
    // XP2 declaration 0x2237f50
    void SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory);
    // XP2 declaration 0x29d3e80
    const char * GetActionRequiresCompletedDistrictType() const;
    uint32 GetActionRequiresCompletedDistrictTypeHash() const;
    // XP2 declaration 0x21fc750
    void SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType);
    // XP2 declaration 0x2c1bb00
    GameCore::Optional<int> GetActionRequiresEnemyMilitaryUnitWithinXTiles() const;
    // XP2 declaration 0x2237f70
    void SetActionRequiresEnemyMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresEnemyMilitaryUnitWithinXTiles);
    // XP2 declaration 0x29d3db0
    bool IsActionRequiresEnemyTerritory() const;
    // XP2 declaration 0x2237f80
    void SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory);
    // XP2 declaration 0x29d4060
    GameCore::Optional<int> GetActionRequiresGoldCost() const;
    // XP2 declaration 0x2237fa0
    void SetActionRequiresGoldCost(const GameCore::Optional<int> & actionRequiresGoldCost);
    // XP2 declaration 0x29d3eb0
    bool IsActionRequiresIncompleteSpaceRaceProject() const;
    // XP2 declaration 0x2237fb0
    void SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject);
    // XP2 declaration 0x29d3ec0
    bool IsActionRequiresIncompleteWonder() const;
    // XP2 declaration 0x2237fd0
    void SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder);
    // XP2 declaration 0x29d3f70
    GameCore::Optional<int> GetActionRequiresLandMilitaryUnitWithinXTiles() const;
    // XP2 declaration 0x2237ff0
    void SetActionRequiresLandMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresLandMilitaryUnitWithinXTiles);
    // XP2 declaration 0x242fa20
    const char * GetActionRequiresMilitaryUnitDomain() const;
    // XP2 declaration 0x242fa50
    uint32 GetActionRequiresMilitaryUnitDomainHash() const;
    // XP2 declaration 0x21fc7d0
    void SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain);
    // XP2 declaration 0x29d4020
    const char * GetActionRequiresMissingBuildingType() const;
    uint32 GetActionRequiresMissingBuildingTypeHash() const;
    // XP2 declaration 0x21fc850
    void SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType);
    // XP2 declaration 0x29d3fa0
    const char * GetActionRequiresNearbyUnitWithTagA() const;
    // XP2 declaration 0x21fc8d0
    void SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA);
    // XP2 declaration 0x29d3fd0
    const char * GetActionRequiresNearbyUnitWithTagB() const;
    // XP2 declaration 0x21fc940
    void SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB);
    // XP2 declaration 0x29d3ed0
    bool IsActionRequiresNoMilitaryUnit() const;
    // XP2 declaration 0x2238000
    void SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit);
    // XP2 declaration 0x29d3dc0
    bool IsActionRequiresNonHostileTerritory() const;
    // XP2 declaration 0x2238020
    void SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory);
    // XP2 declaration 0x29d3ee0
    const char * GetActionRequiresOnOrAdjacentFeatureType() const;
    uint32 GetActionRequiresOnOrAdjacentFeatureTypeHash() const;
    // XP2 declaration 0x21fc9b0
    void SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType);
    // XP2 declaration 0x29d3f20
    bool IsActionRequiresOnOrAdjacentNaturalWonder() const;
    // XP2 declaration 0x2238040
    void SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder);
    // XP2 declaration 0x29d3da0
    bool IsActionRequiresOwnedTile() const;
    // XP2 declaration 0x2238060
    void SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile);
    // XP2 declaration 0x29d4010
    bool IsActionRequiresPlayerRelicSlot() const;
    // XP2 declaration 0x2238080
    void SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot);
    // XP2 declaration 0x29d3de0
    bool IsActionRequiresSuzerainTerritory() const;
    // XP2 declaration 0x22380a0
    void SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory);
    // XP2 declaration 0x2c1baf0
    bool IsActionRequiresUnitCanGainExperience() const;
    // XP2 declaration 0x22380c0
    void SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience);
    // XP2 declaration 0x29d3f30
    const char * GetActionRequiresUnitMilitaryFormation() const;
    // XP2 declaration 0x29d3f60
    uint32 GetActionRequiresUnitMilitaryFormationHash() const;
    // XP2 declaration 0x21fca30
    void SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation);
    // XP2 declaration 0x29d3d90
    bool IsActionRequiresUnownedTile() const;
    // XP2 declaration 0x22380e0
    void SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile);
    // XP2 declaration 0x29d4000
    bool IsActionRequiresVisibleLuxury() const;
    // XP2 declaration 0x2238100
    void SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury);
    // XP2 declaration 0x2803540
    GameCore::Optional<int> GetAreaHighlightRadius() const;
    // XP2 declaration 0x2238120
    void SetAreaHighlightRadius(const GameCore::Optional<int> & areaHighlightRadius);
    // XP2 declaration 0x29d40e0
    const char * GetBirthEffectTextOverride() const;
    uint32 GetBirthEffectTextOverrideHash() const;
    // XP2 declaration 0x21fcab0
    void SetBirthEffectTextOverride(const char * birthEffectTextOverride);
    // XP2 declaration 0x29d40b0
    const char * GetBirthNameTextOverride() const;
    uint32 GetBirthNameTextOverrideHash() const;
    // XP2 declaration 0x21fcb30
    void SetBirthNameTextOverride(const char * birthNameTextOverride);
    const char * GetEraType() const;
    // XP2 declaration 0x21fcbb0
    void SetEraType(const char * eraType);
    const char * GetGender() const;
    uint32 GetGenderHash() const;
    // XP2 declaration 0x21fcbd0
    void SetGender(const char * gender);
    // XP2 declaration 0x29074b0
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21fcc10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x242fa00
    const char * GetGreatPersonIndividualType() const;
    // XP2 declaration 0x297abc0
    uint32 GetGreatPersonIndividualTypeHash() const;
    // XP2 declaration 0x21fcc30
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x295c6a0
    const char * GetName() const;
    // XP2 declaration 0x21fcc70
    void SetName(const char * name);
    // XP2 declaration 0x29d3e50
    const GameCore::Definition::GreatWorkObjectType * GetActionRequiresCityGreatWorkObjectTypeReference() const;
    // XP2 declaration 0x2295fa0
    void SetActionRequiresCityGreatWorkObjectTypeReference(const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
    // XP2 declaration 0x242fa10
    const GameCore::Definition::District * GetActionRequiresCompletedDistrictReference() const;
    // XP2 declaration 0x2295fd0
    void SetActionRequiresCompletedDistrictReference(const GameCore::Definition::District * actionRequiresCompletedDistrictReference);
    // XP2 declaration 0x29d4050
    const GameCore::Definition::Building * GetActionRequiresMissingBuildingTypeReference() const;
    // XP2 declaration 0x2296000
    void SetActionRequiresMissingBuildingTypeReference(const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference);
    // XP2 declaration 0x29d3f10
    const GameCore::Definition::Feature * GetActionRequiresOnOrAdjacentFeatureTypeReference() const;
    // XP2 declaration 0x2296030
    void SetActionRequiresOnOrAdjacentFeatureTypeReference(const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference);
    // XP2 declaration 0x29d41a0
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2296060
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x29d3c90
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x2296090
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x203b8b0
    const GameCore::Definition::GreatWorkReferenceCollection & GetGreatWorkCollection() const;
    // XP2 declaration 0x2296380
    void SetGreatWorkCollection(GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
    // XP2 declaration 0x231c700
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonIndividual; }

namespace GameCore::Definition {

class GreatPersonIndividualCollectionBuilder {
public:
    // XP2 declaration 0x21fcc90
    static GameCore::Definition::GreatPersonIndividual * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fd3b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fd3c0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20591d0
inline uint32 GreatPersonIndividual::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x203b8b0
inline const GreatWorkReferenceCollection & GreatPersonIndividual::GetGreatWorkCollection() const {
    return m_GreatWorkCollection;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::GreatPersonIndividual::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatPersonIndividual::SetActionCharges(int32 actionCharges) {
    this->m_ActionCharges = actionCharges;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting) {
    this->m_ActionEffectTileHighlighting = actionEffectTileHighlighting;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit) {
    this->m_ActionRequiresAdjacentBarbarianUnit = actionRequiresAdjacentBarbarianUnit;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain) {
    this->m_ActionRequiresAdjacentMountain = actionRequiresAdjacentMountain;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile) {
    this->m_ActionRequiresAdjacentOwnedTile = actionRequiresAdjacentOwnedTile;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory) {
    this->m_ActionRequiresCityStateTerritory = actionRequiresCityStateTerritory;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory) {
    this->m_ActionRequiresEnemyTerritory = actionRequiresEnemyTerritory;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject) {
    this->m_ActionRequiresIncompleteSpaceRaceProject = actionRequiresIncompleteSpaceRaceProject;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder) {
    this->m_ActionRequiresIncompleteWonder = actionRequiresIncompleteWonder;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit) {
    this->m_ActionRequiresNoMilitaryUnit = actionRequiresNoMilitaryUnit;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory) {
    this->m_ActionRequiresNonHostileTerritory = actionRequiresNonHostileTerritory;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder) {
    this->m_ActionRequiresOnOrAdjacentNaturalWonder = actionRequiresOnOrAdjacentNaturalWonder;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile) {
    this->m_ActionRequiresOwnedTile = actionRequiresOwnedTile;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot) {
    this->m_ActionRequiresPlayerRelicSlot = actionRequiresPlayerRelicSlot;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory) {
    this->m_ActionRequiresSuzerainTerritory = actionRequiresSuzerainTerritory;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience) {
    this->m_ActionRequiresUnitCanGainExperience = actionRequiresUnitCanGainExperience;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile) {
    this->m_ActionRequiresUnownedTile = actionRequiresUnownedTile;
}
inline void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury) {
    this->m_ActionRequiresVisibleLuxury = actionRequiresVisibleLuxury;
}
inline int32 GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatPersonIndividual::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatPersonIndividual::GetTypeHash() const {
    return m_GreatPersonIndividualTypeHash;
}
inline uint32 GameCore::Definition::GreatPersonIndividual::GetGreatPersonIndividualTypeHash() const {
    return m_GreatPersonIndividualTypeHash;
}
inline int32 GameCore::Definition::GreatPersonIndividual::GetActionCharges() const {
    return m_ActionCharges;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresOwnedTile() const {
    return m_ActionRequiresOwnedTile;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresEnemyTerritory() const {
    return m_ActionRequiresEnemyTerritory;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresNonHostileTerritory() const {
    return m_ActionRequiresNonHostileTerritory;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresCityStateTerritory() const {
    return m_ActionRequiresCityStateTerritory;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresSuzerainTerritory() const {
    return m_ActionRequiresSuzerainTerritory;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentBarbarianUnit() const {
    return m_ActionRequiresAdjacentBarbarianUnit;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentMountain() const {
    return m_ActionRequiresAdjacentMountain;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentOwnedTile() const {
    return m_ActionRequiresAdjacentOwnedTile;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresIncompleteSpaceRaceProject() const {
    return m_ActionRequiresIncompleteSpaceRaceProject;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresNoMilitaryUnit() const {
    return m_ActionRequiresNoMilitaryUnit;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresOnOrAdjacentNaturalWonder() const {
    return m_ActionRequiresOnOrAdjacentNaturalWonder;
}
inline uint32 GameCore::Definition::GreatPersonIndividual::GetActionRequiresUnitMilitaryFormationHash() const {
    return m_ActionRequiresUnitMilitaryFormationHash;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresVisibleLuxury() const {
    return m_ActionRequiresVisibleLuxury;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresPlayerRelicSlot() const {
    return m_ActionRequiresPlayerRelicSlot;
}
inline bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresUnitCanGainExperience() const {
    return m_ActionRequiresUnitCanGainExperience;
}

namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectTypeReference(const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference) { m_ActionRequiresCityGreatWorkObjectTypeReference = actionRequiresCityGreatWorkObjectTypeReference; }
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresCompletedDistrictReference(const GameCore::Definition::District * actionRequiresCompletedDistrictReference) { m_ActionRequiresCompletedDistrictReference = actionRequiresCompletedDistrictReference; }
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresMissingBuildingTypeReference(const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference) { m_ActionRequiresMissingBuildingTypeReference = actionRequiresMissingBuildingTypeReference; }
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureTypeReference(const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference) { m_ActionRequiresOnOrAdjacentFeatureTypeReference = actionRequiresOnOrAdjacentFeatureTypeReference; }
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetTypeName() const { return m_GreatPersonIndividualType.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetGreatPersonClassType() const {
    return m_GreatPersonClassType.c_str();
}
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionNameTextOverride() const { return m_ActionNameTextOverride.IsValid() ? m_ActionNameTextOverride.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool GreatPersonIndividual::IsActionRequiresUnownedTile() const { return m_ActionRequiresUnownedTile; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectType() const { return m_ActionRequiresCityGreatWorkObjectType.IsValid() ? m_ActionRequiresCityGreatWorkObjectType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatWorkObjectType * GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference() const { return m_ActionRequiresCityGreatWorkObjectTypeReference; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresCompletedDistrictType() const { return m_ActionRequiresCompletedDistrictType.IsValid() ? m_ActionRequiresCompletedDistrictType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool GreatPersonIndividual::IsActionRequiresIncompleteWonder() const { return m_ActionRequiresIncompleteWonder; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureType() const { return m_ActionRequiresOnOrAdjacentFeatureType.IsValid() ? m_ActionRequiresOnOrAdjacentFeatureType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Feature * GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureTypeReference() const { return m_ActionRequiresOnOrAdjacentFeatureTypeReference; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresUnitMilitaryFormation() const { return m_ActionRequiresUnitMilitaryFormation.IsValid() ? m_ActionRequiresUnitMilitaryFormation.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagA() const { return m_ActionRequiresNearbyUnitWithTagA.IsValid() ? m_ActionRequiresNearbyUnitWithTagA.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagB() const { return m_ActionRequiresNearbyUnitWithTagB.IsValid() ? m_ActionRequiresNearbyUnitWithTagB.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionRequiresMissingBuildingType() const { return m_ActionRequiresMissingBuildingType.IsValid() ? m_ActionRequiresMissingBuildingType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * GreatPersonIndividual::GetActionRequiresMissingBuildingTypeReference() const { return m_ActionRequiresMissingBuildingTypeReference; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetActionEffectTextOverride() const { return m_ActionEffectTextOverride.IsValid() ? m_ActionEffectTextOverride.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetBirthNameTextOverride() const {
    return m_BirthNameTextOverride.IsValid() ? m_BirthNameTextOverride.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * GreatPersonIndividual::GetBirthEffectTextOverride() const {
    return m_BirthEffectTextOverride.IsValid() ? m_BirthEffectTextOverride.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> GreatPersonIndividual::GetActionRequiresEnemyMilitaryUnitWithinXTiles() const {
    return m_ActionRequiresEnemyMilitaryUnitWithinXTiles;
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresEnemyMilitaryUnitWithinXTiles) {
    m_ActionRequiresEnemyMilitaryUnitWithinXTiles = actionRequiresEnemyMilitaryUnitWithinXTiles;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> GreatPersonIndividual::GetActionRequiresGoldCost() const {
    return m_ActionRequiresGoldCost;
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresGoldCost(const GameCore::Optional<int> & actionRequiresGoldCost) {
    m_ActionRequiresGoldCost = actionRequiresGoldCost;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> GreatPersonIndividual::GetActionRequiresLandMilitaryUnitWithinXTiles() const {
    return m_ActionRequiresLandMilitaryUnitWithinXTiles;
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresLandMilitaryUnitWithinXTiles) {
    m_ActionRequiresLandMilitaryUnitWithinXTiles = actionRequiresLandMilitaryUnitWithinXTiles;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> GreatPersonIndividual::GetAreaHighlightRadius() const {
    return m_AreaHighlightRadius;
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetAreaHighlightRadius(const GameCore::Optional<int> & areaHighlightRadius) {
    m_AreaHighlightRadius = areaHighlightRadius;
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetGreatWorkCollection(GreatWorkReferenceCollection && greatWorkCollection) {
    m_GreatWorkCollection = std::move(greatWorkCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x242fa10
inline const GameCore::Definition::District * GreatPersonIndividual::GetActionRequiresCompletedDistrictReference() const { return m_ActionRequiresCompletedDistrictReference; }

// Linux XP2 RVA 0x242fa50
inline uint32 GreatPersonIndividual::GetActionRequiresMilitaryUnitDomainHash() const {
    return m_ActionRequiresMilitaryUnitDomainHash;
}

// Linux XP2 RVA 0x29d3c90
inline const GreatPersonClass * GreatPersonIndividual::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x29d41a0
inline const Era * GreatPersonIndividual::GetEraReference() const { return m_EraReference; }

// Linux XP2 RVA 0x242fa20
inline const char * GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain.IsValid() ? m_ActionRequiresMilitaryUnitDomain.Get().c_str() : nullptr; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fd3d0
void ResolveReferences_GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::GreatWorkObjectTypeCollection & greatWorkObjectTypeDefinitions);
// XP2 declaration 0x21fd3e0
void ResolveReferences_GreatPersonIndividualActionRequiresCompletedDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21fd3f0
void ResolveReferences_GreatPersonIndividualActionRequiresMissingBuildingTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21fd400
void ResolveReferences_GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x21fd410
void ResolveReferences_GreatPersonIndividualEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x21fd420
void ResolveReferences_GreatPersonIndividualGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::GreatPersonClassCollection & greatPersonClassDefinitions);
// XP2 declaration 0x21fd430
void ResolveReferences_GreatPersonIndividualGreatWorkCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatPersonIndividualCollection & greatPersonIndividual, const GameCore::Definition::GreatWorkCollection & greatWorkDefinitions);

} // namespace GameCore::Definition

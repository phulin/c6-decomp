#pragma once
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatPersonIndividual.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void GreatPersonIndividual::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetGender(const char * gender) {
    if (gender) {
        m_Gender = gender;
        m_GenderHash = GameCore::Utilities::MakeHash(gender);
    } else {
        m_Gender.Empty();
        m_GenderHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) m_GreatPersonClassType = greatPersonClassType;
    else m_GreatPersonClassType.Empty();
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) {
        m_GreatPersonIndividualType = greatPersonIndividualType;
        m_GreatPersonIndividualTypeHash = GameCore::Utilities::MakeHash(greatPersonIndividualType);
    } else {
        m_GreatPersonIndividualType.Empty();
        m_GreatPersonIndividualTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GreatPersonIndividual::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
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

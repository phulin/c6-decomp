#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x20591d0
uint32 GameCore::Definition::GreatPersonIndividual::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2237eb0
void GameCore::Definition::GreatPersonIndividual::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2237ec0
void GameCore::Definition::GreatPersonIndividual::SetActionCharges(int32 actionCharges) {
    this->m_ActionCharges = actionCharges;
}

// Linux XP2 RVA 0x2237ed0
void GameCore::Definition::GreatPersonIndividual::SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting) {
    this->m_ActionEffectTileHighlighting = actionEffectTileHighlighting;
}

// Linux XP2 RVA 0x2237ef0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit) {
    this->m_ActionRequiresAdjacentBarbarianUnit = actionRequiresAdjacentBarbarianUnit;
}

// Linux XP2 RVA 0x2237f10
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain) {
    this->m_ActionRequiresAdjacentMountain = actionRequiresAdjacentMountain;
}

// Linux XP2 RVA 0x2237f30
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile) {
    this->m_ActionRequiresAdjacentOwnedTile = actionRequiresAdjacentOwnedTile;
}

// Linux XP2 RVA 0x2237f50
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory) {
    this->m_ActionRequiresCityStateTerritory = actionRequiresCityStateTerritory;
}

// Linux XP2 RVA 0x2237f80
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory) {
    this->m_ActionRequiresEnemyTerritory = actionRequiresEnemyTerritory;
}

// Linux XP2 RVA 0x2237fb0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject) {
    this->m_ActionRequiresIncompleteSpaceRaceProject = actionRequiresIncompleteSpaceRaceProject;
}

// Linux XP2 RVA 0x2237fd0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder) {
    this->m_ActionRequiresIncompleteWonder = actionRequiresIncompleteWonder;
}

// Linux XP2 RVA 0x2238000
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit) {
    this->m_ActionRequiresNoMilitaryUnit = actionRequiresNoMilitaryUnit;
}

// Linux XP2 RVA 0x2238020
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory) {
    this->m_ActionRequiresNonHostileTerritory = actionRequiresNonHostileTerritory;
}

// Linux XP2 RVA 0x2238040
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder) {
    this->m_ActionRequiresOnOrAdjacentNaturalWonder = actionRequiresOnOrAdjacentNaturalWonder;
}

// Linux XP2 RVA 0x2238060
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile) {
    this->m_ActionRequiresOwnedTile = actionRequiresOwnedTile;
}

// Linux XP2 RVA 0x2238080
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot) {
    this->m_ActionRequiresPlayerRelicSlot = actionRequiresPlayerRelicSlot;
}

// Linux XP2 RVA 0x22380a0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory) {
    this->m_ActionRequiresSuzerainTerritory = actionRequiresSuzerainTerritory;
}

// Linux XP2 RVA 0x22380c0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience) {
    this->m_ActionRequiresUnitCanGainExperience = actionRequiresUnitCanGainExperience;
}

// Linux XP2 RVA 0x22380e0
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile) {
    this->m_ActionRequiresUnownedTile = actionRequiresUnownedTile;
}

// Linux XP2 RVA 0x2238100
void GameCore::Definition::GreatPersonIndividual::SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury) {
    this->m_ActionRequiresVisibleLuxury = actionRequiresVisibleLuxury;
}

// Linux XP2 RVA 0x228cce0
int32 GameCore::Definition::GreatPersonIndividual::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22d8020
void GameCore::Definition::GreatPersonIndividual::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22d8540
uint32 GameCore::Definition::GreatPersonIndividual::GetTypeHash() const {
    return m_GreatPersonIndividualTypeHash;
}

// Linux XP2 RVA 0x242fa50
uint32 GameCore::Definition::GreatPersonIndividual::GetActionRequiresMilitaryUnitDomainHash() const {
    return m_ActionRequiresMilitaryUnitDomainHash;
}

// Linux XP2 RVA 0x297abc0
uint32 GameCore::Definition::GreatPersonIndividual::GetGreatPersonIndividualTypeHash() const {
    return m_GreatPersonIndividualTypeHash;
}

// Linux XP2 RVA 0x29d3d80
int32 GameCore::Definition::GreatPersonIndividual::GetActionCharges() const {
    return m_ActionCharges;
}

// Linux XP2 RVA 0x29d3da0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresOwnedTile() const {
    return m_ActionRequiresOwnedTile;
}

// Linux XP2 RVA 0x29d3db0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresEnemyTerritory() const {
    return m_ActionRequiresEnemyTerritory;
}

// Linux XP2 RVA 0x29d3dc0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresNonHostileTerritory() const {
    return m_ActionRequiresNonHostileTerritory;
}

// Linux XP2 RVA 0x29d3dd0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresCityStateTerritory() const {
    return m_ActionRequiresCityStateTerritory;
}

// Linux XP2 RVA 0x29d3de0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresSuzerainTerritory() const {
    return m_ActionRequiresSuzerainTerritory;
}

// Linux XP2 RVA 0x29d3df0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentBarbarianUnit() const {
    return m_ActionRequiresAdjacentBarbarianUnit;
}

// Linux XP2 RVA 0x29d3e00
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentMountain() const {
    return m_ActionRequiresAdjacentMountain;
}

// Linux XP2 RVA 0x29d3e10
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresAdjacentOwnedTile() const {
    return m_ActionRequiresAdjacentOwnedTile;
}

// Linux XP2 RVA 0x29d3eb0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresIncompleteSpaceRaceProject() const {
    return m_ActionRequiresIncompleteSpaceRaceProject;
}

// Linux XP2 RVA 0x29d3ed0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresNoMilitaryUnit() const {
    return m_ActionRequiresNoMilitaryUnit;
}

// Linux XP2 RVA 0x29d3f20
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresOnOrAdjacentNaturalWonder() const {
    return m_ActionRequiresOnOrAdjacentNaturalWonder;
}

// Linux XP2 RVA 0x29d3f60
uint32 GameCore::Definition::GreatPersonIndividual::GetActionRequiresUnitMilitaryFormationHash() const {
    return m_ActionRequiresUnitMilitaryFormationHash;
}

// Linux XP2 RVA 0x29d4000
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresVisibleLuxury() const {
    return m_ActionRequiresVisibleLuxury;
}

// Linux XP2 RVA 0x29d4010
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresPlayerRelicSlot() const {
    return m_ActionRequiresPlayerRelicSlot;
}

// Linux XP2 RVA 0x2c1baf0
bool GameCore::Definition::GreatPersonIndividual::IsActionRequiresUnitCanGainExperience() const {
    return m_ActionRequiresUnitCanGainExperience;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char * actionEffectTextOverride) {
    if (actionEffectTextOverride) m_ActionEffectTextOverride = actionEffectTextOverride;
    else m_ActionEffectTextOverride.Clear();
    m_ActionEffectTextOverrideHash = actionEffectTextOverride ? GameCore::Utilities::MakeHash(actionEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char * actionNameTextOverride) {
    if (actionNameTextOverride) m_ActionNameTextOverride = actionNameTextOverride;
    else m_ActionNameTextOverride.Clear();
    m_ActionNameTextOverrideHash = actionNameTextOverride ? GameCore::Utilities::MakeHash(actionNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
    else m_ActionRequiresCityGreatWorkObjectType.Clear();
    m_ActionRequiresCityGreatWorkObjectTypeHash = actionRequiresCityGreatWorkObjectType ? GameCore::Utilities::MakeHash(actionRequiresCityGreatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
    else m_ActionRequiresCompletedDistrictType.Clear();
    m_ActionRequiresCompletedDistrictTypeHash = actionRequiresCompletedDistrictType ? GameCore::Utilities::MakeHash(actionRequiresCompletedDistrictType) : 0;
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
    else m_ActionRequiresMilitaryUnitDomain.Clear();
    m_ActionRequiresMilitaryUnitDomainHash = actionRequiresMilitaryUnitDomain ? GameCore::Utilities::MakeHash(actionRequiresMilitaryUnitDomain) : 0;
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
    else m_ActionRequiresMissingBuildingType.Clear();
    m_ActionRequiresMissingBuildingTypeHash = actionRequiresMissingBuildingType ? GameCore::Utilities::MakeHash(actionRequiresMissingBuildingType) : 0;
}

// Linux XP2 RVA 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA) {
    if (actionRequiresNearbyUnitWithTagA) m_ActionRequiresNearbyUnitWithTagA = actionRequiresNearbyUnitWithTagA;
    else m_ActionRequiresNearbyUnitWithTagA.Clear();
}

// Linux XP2 RVA 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB) {
    if (actionRequiresNearbyUnitWithTagB) m_ActionRequiresNearbyUnitWithTagB = actionRequiresNearbyUnitWithTagB;
    else m_ActionRequiresNearbyUnitWithTagB.Clear();
}

// Linux XP2 RVA 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType) {
    if (actionRequiresOnOrAdjacentFeatureType) m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
    else m_ActionRequiresOnOrAdjacentFeatureType.Clear();
    m_ActionRequiresOnOrAdjacentFeatureTypeHash = actionRequiresOnOrAdjacentFeatureType ? GameCore::Utilities::MakeHash(actionRequiresOnOrAdjacentFeatureType) : 0;
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
    else m_ActionRequiresUnitMilitaryFormation.Clear();
    m_ActionRequiresUnitMilitaryFormationHash = actionRequiresUnitMilitaryFormation ? GameCore::Utilities::MakeHash(actionRequiresUnitMilitaryFormation) : 0;
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char * birthEffectTextOverride) {
    if (birthEffectTextOverride) m_BirthEffectTextOverride = birthEffectTextOverride;
    else m_BirthEffectTextOverride.Clear();
    m_BirthEffectTextOverrideHash = birthEffectTextOverride ? GameCore::Utilities::MakeHash(birthEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char * birthNameTextOverride) {
    if (birthNameTextOverride) m_BirthNameTextOverride = birthNameTextOverride;
    else m_BirthNameTextOverride.Clear();
    m_BirthNameTextOverrideHash = birthNameTextOverride ? GameCore::Utilities::MakeHash(birthNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcbb0
void GreatPersonIndividual::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Empty();
}

// Linux XP2 RVA 0x21fcbd0
void GreatPersonIndividual::SetGender(const char * gender) {
    if (gender) {
        m_Gender = gender;
        m_GenderHash = GameCore::Utilities::MakeHash(gender);
    } else {
        m_Gender.Empty();
        m_GenderHash = 0;
    }
}

// Linux XP2 RVA 0x21fcc10
void GreatPersonIndividual::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) m_GreatPersonClassType = greatPersonClassType;
    else m_GreatPersonClassType.Empty();
}

// Linux XP2 RVA 0x21fcc30
void GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) {
        m_GreatPersonIndividualType = greatPersonIndividualType;
        m_GreatPersonIndividualTypeHash = GameCore::Utilities::MakeHash(greatPersonIndividualType);
    } else {
        m_GreatPersonIndividualType.Empty();
        m_GreatPersonIndividualTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fcc70
void GreatPersonIndividual::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2295fa0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectTypeReference(const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference) { m_ActionRequiresCityGreatWorkObjectTypeReference = actionRequiresCityGreatWorkObjectTypeReference; }

// Linux XP2 RVA 0x2295fd0
void GreatPersonIndividual::SetActionRequiresCompletedDistrictReference(const GameCore::Definition::District * actionRequiresCompletedDistrictReference) { m_ActionRequiresCompletedDistrictReference = actionRequiresCompletedDistrictReference; }

// Linux XP2 RVA 0x2296000
void GreatPersonIndividual::SetActionRequiresMissingBuildingTypeReference(const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference) { m_ActionRequiresMissingBuildingTypeReference = actionRequiresMissingBuildingTypeReference; }

// Linux XP2 RVA 0x2296030
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureTypeReference(const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference) { m_ActionRequiresOnOrAdjacentFeatureTypeReference = actionRequiresOnOrAdjacentFeatureTypeReference; }

// Linux XP2 RVA 0x2296060
void GreatPersonIndividual::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }

// Linux XP2 RVA 0x2296090
void GreatPersonIndividual::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

// Linux XP2 RVA 0x231c700
void GreatPersonIndividual::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c730
const char * GreatPersonIndividual::GetTypeName() const { return m_GreatPersonIndividualType.c_str(); }

// Linux XP2 RVA 0x242fa00
const char * GreatPersonIndividual::GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.c_str(); }

// Linux XP2 RVA 0x242fa10
const GameCore::Definition::District * GreatPersonIndividual::GetActionRequiresCompletedDistrictReference() const { return m_ActionRequiresCompletedDistrictReference; }

// Linux XP2 RVA 0x242fa20
const char * GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain.IsValid() ? m_ActionRequiresMilitaryUnitDomain.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29074b0
const char * GreatPersonIndividual::GetGreatPersonClassType() const {
    return m_GreatPersonClassType.c_str();
}

// Linux XP2 RVA 0x295c6a0
const char * GreatPersonIndividual::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x29d3c90
const GameCore::Definition::GreatPersonClass * GreatPersonIndividual::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x29d3d40
const char * GreatPersonIndividual::GetActionNameTextOverride() const { return m_ActionNameTextOverride.IsValid() ? m_ActionNameTextOverride.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d3d90
bool GreatPersonIndividual::IsActionRequiresUnownedTile() const { return m_ActionRequiresUnownedTile; }

// Linux XP2 RVA 0x29d3e20
const char * GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectType() const { return m_ActionRequiresCityGreatWorkObjectType.IsValid() ? m_ActionRequiresCityGreatWorkObjectType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d3e50
const GameCore::Definition::GreatWorkObjectType * GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference() const { return m_ActionRequiresCityGreatWorkObjectTypeReference; }

// Linux XP2 RVA 0x29d3e80
const char * GreatPersonIndividual::GetActionRequiresCompletedDistrictType() const { return m_ActionRequiresCompletedDistrictType.IsValid() ? m_ActionRequiresCompletedDistrictType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d3ec0
bool GreatPersonIndividual::IsActionRequiresIncompleteWonder() const { return m_ActionRequiresIncompleteWonder; }

// Linux XP2 RVA 0x29d3ee0
const char * GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureType() const { return m_ActionRequiresOnOrAdjacentFeatureType.IsValid() ? m_ActionRequiresOnOrAdjacentFeatureType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d3f10
const GameCore::Definition::Feature * GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureTypeReference() const { return m_ActionRequiresOnOrAdjacentFeatureTypeReference; }

// Linux XP2 RVA 0x29d3f30
const char * GreatPersonIndividual::GetActionRequiresUnitMilitaryFormation() const { return m_ActionRequiresUnitMilitaryFormation.IsValid() ? m_ActionRequiresUnitMilitaryFormation.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d3fa0
const char * GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagA() const { return m_ActionRequiresNearbyUnitWithTagA.IsValid() ? m_ActionRequiresNearbyUnitWithTagA.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d3fd0
const char * GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagB() const { return m_ActionRequiresNearbyUnitWithTagB.IsValid() ? m_ActionRequiresNearbyUnitWithTagB.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d4020
const char * GreatPersonIndividual::GetActionRequiresMissingBuildingType() const { return m_ActionRequiresMissingBuildingType.IsValid() ? m_ActionRequiresMissingBuildingType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d4050
const GameCore::Definition::Building * GreatPersonIndividual::GetActionRequiresMissingBuildingTypeReference() const { return m_ActionRequiresMissingBuildingTypeReference; }

// Linux XP2 RVA 0x29d4080
const char * GreatPersonIndividual::GetActionEffectTextOverride() const { return m_ActionEffectTextOverride.IsValid() ? m_ActionEffectTextOverride.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29d40b0
const char * GreatPersonIndividual::GetBirthNameTextOverride() const {
    return m_BirthNameTextOverride.IsValid() ? m_BirthNameTextOverride.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x29d40e0
const char * GreatPersonIndividual::GetBirthEffectTextOverride() const {
    return m_BirthEffectTextOverride.IsValid() ? m_BirthEffectTextOverride.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x29d41a0
const GameCore::Definition::Era * GreatPersonIndividual::GetEraReference() const { return m_EraReference; }

// Linux XP2 RVA 0x2237c20
GreatPersonIndividual::GreatPersonIndividual() = default;

// Linux XP2 RVA 0x227cc60
// Linux XP2 RVA 0x227cd50
GreatPersonIndividual::~GreatPersonIndividual() = default;

// Linux XP2 RVA 0x2c1bb00
GameCore::Optional<int> GreatPersonIndividual::GetActionRequiresEnemyMilitaryUnitWithinXTiles() const {
    return m_ActionRequiresEnemyMilitaryUnitWithinXTiles;
}

// Linux XP2 RVA 0x2237f70
void GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresEnemyMilitaryUnitWithinXTiles) {
    m_ActionRequiresEnemyMilitaryUnitWithinXTiles = actionRequiresEnemyMilitaryUnitWithinXTiles;
}

// Linux XP2 RVA 0x29d4060
GameCore::Optional<int> GreatPersonIndividual::GetActionRequiresGoldCost() const {
    return m_ActionRequiresGoldCost;
}

// Linux XP2 RVA 0x2237fa0
void GreatPersonIndividual::SetActionRequiresGoldCost(const GameCore::Optional<int> & actionRequiresGoldCost) {
    m_ActionRequiresGoldCost = actionRequiresGoldCost;
}

// Linux XP2 RVA 0x29d3f70
GameCore::Optional<int> GreatPersonIndividual::GetActionRequiresLandMilitaryUnitWithinXTiles() const {
    return m_ActionRequiresLandMilitaryUnitWithinXTiles;
}

// Linux XP2 RVA 0x2237ff0
void GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresLandMilitaryUnitWithinXTiles) {
    m_ActionRequiresLandMilitaryUnitWithinXTiles = actionRequiresLandMilitaryUnitWithinXTiles;
}

// Linux XP2 RVA 0x2803540
GameCore::Optional<int> GreatPersonIndividual::GetAreaHighlightRadius() const {
    return m_AreaHighlightRadius;
}

// Linux XP2 RVA 0x2238120
void GreatPersonIndividual::SetAreaHighlightRadius(const GameCore::Optional<int> & areaHighlightRadius) {
    m_AreaHighlightRadius = areaHighlightRadius;
}

// Linux XP2 RVA 0x203b8b0
const GreatWorkReferenceCollection & GreatPersonIndividual::GetGreatWorkCollection() const {
    return m_GreatWorkCollection;
}

// Linux XP2 RVA 0x2296380
void GreatPersonIndividual::SetGreatWorkCollection(GreatWorkReferenceCollection && greatWorkCollection) {
    m_GreatWorkCollection = std::move(greatWorkCollection);
}

} // namespace GameCore::Definition

#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char* actionEffectTextOverride) {
    if (actionEffectTextOverride) m_ActionEffectTextOverride = actionEffectTextOverride;
    else m_ActionEffectTextOverride.reset();
    m_ActionEffectTextOverrideHash = actionEffectTextOverride ? GameCore::Utilities::MakeHash(actionEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char* actionNameTextOverride) {
    if (actionNameTextOverride) m_ActionNameTextOverride = actionNameTextOverride;
    else m_ActionNameTextOverride.reset();
    m_ActionNameTextOverrideHash = actionNameTextOverride ? GameCore::Utilities::MakeHash(actionNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char* actionRequiresCityGreatWorkObjectType) {
    if (actionRequiresCityGreatWorkObjectType) m_ActionRequiresCityGreatWorkObjectType = actionRequiresCityGreatWorkObjectType;
    else m_ActionRequiresCityGreatWorkObjectType.reset();
    m_ActionRequiresCityGreatWorkObjectTypeHash = actionRequiresCityGreatWorkObjectType ? GameCore::Utilities::MakeHash(actionRequiresCityGreatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char* actionRequiresCompletedDistrictType) {
    if (actionRequiresCompletedDistrictType) m_ActionRequiresCompletedDistrictType = actionRequiresCompletedDistrictType;
    else m_ActionRequiresCompletedDistrictType.reset();
    m_ActionRequiresCompletedDistrictTypeHash = actionRequiresCompletedDistrictType ? GameCore::Utilities::MakeHash(actionRequiresCompletedDistrictType) : 0;
}

// Linux XP2 RVA 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char* actionRequiresMilitaryUnitDomain) {
    if (actionRequiresMilitaryUnitDomain) m_ActionRequiresMilitaryUnitDomain = actionRequiresMilitaryUnitDomain;
    else m_ActionRequiresMilitaryUnitDomain.reset();
    m_ActionRequiresMilitaryUnitDomainHash = actionRequiresMilitaryUnitDomain ? GameCore::Utilities::MakeHash(actionRequiresMilitaryUnitDomain) : 0;
}

// Linux XP2 RVA 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char* actionRequiresMissingBuildingType) {
    if (actionRequiresMissingBuildingType) m_ActionRequiresMissingBuildingType = actionRequiresMissingBuildingType;
    else m_ActionRequiresMissingBuildingType.reset();
    m_ActionRequiresMissingBuildingTypeHash = actionRequiresMissingBuildingType ? GameCore::Utilities::MakeHash(actionRequiresMissingBuildingType) : 0;
}

// Linux XP2 RVA 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char* actionRequiresNearbyUnitWithTagA) {
    if (actionRequiresNearbyUnitWithTagA) m_ActionRequiresNearbyUnitWithTagA = actionRequiresNearbyUnitWithTagA;
    else m_ActionRequiresNearbyUnitWithTagA.reset();
}

// Linux XP2 RVA 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char* actionRequiresNearbyUnitWithTagB) {
    if (actionRequiresNearbyUnitWithTagB) m_ActionRequiresNearbyUnitWithTagB = actionRequiresNearbyUnitWithTagB;
    else m_ActionRequiresNearbyUnitWithTagB.reset();
}

// Linux XP2 RVA 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char* actionRequiresOnOrAdjacentFeatureType) {
    if (actionRequiresOnOrAdjacentFeatureType) m_ActionRequiresOnOrAdjacentFeatureType = actionRequiresOnOrAdjacentFeatureType;
    else m_ActionRequiresOnOrAdjacentFeatureType.reset();
    m_ActionRequiresOnOrAdjacentFeatureTypeHash = actionRequiresOnOrAdjacentFeatureType ? GameCore::Utilities::MakeHash(actionRequiresOnOrAdjacentFeatureType) : 0;
}

// Linux XP2 RVA 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char* actionRequiresUnitMilitaryFormation) {
    if (actionRequiresUnitMilitaryFormation) m_ActionRequiresUnitMilitaryFormation = actionRequiresUnitMilitaryFormation;
    else m_ActionRequiresUnitMilitaryFormation.reset();
    m_ActionRequiresUnitMilitaryFormationHash = actionRequiresUnitMilitaryFormation ? GameCore::Utilities::MakeHash(actionRequiresUnitMilitaryFormation) : 0;
}

// Linux XP2 RVA 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char* birthEffectTextOverride) {
    if (birthEffectTextOverride) m_BirthEffectTextOverride = birthEffectTextOverride;
    else m_BirthEffectTextOverride.reset();
    m_BirthEffectTextOverrideHash = birthEffectTextOverride ? GameCore::Utilities::MakeHash(birthEffectTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char* birthNameTextOverride) {
    if (birthNameTextOverride) m_BirthNameTextOverride = birthNameTextOverride;
    else m_BirthNameTextOverride.reset();
    m_BirthNameTextOverrideHash = birthNameTextOverride ? GameCore::Utilities::MakeHash(birthNameTextOverride) : 0;
}

// Linux XP2 RVA 0x21fcbb0
void GreatPersonIndividual::SetEraType(const char* eraType) {
    m_EraType = eraType ? eraType : "";
}

// Linux XP2 RVA 0x21fcbd0
void GreatPersonIndividual::SetGender(const char* gender) {
    m_Gender = gender ? gender : "";
    m_GenderHash = gender ? GameCore::Utilities::MakeHash(gender) : 0;
}

// Linux XP2 RVA 0x21fcc10
void GreatPersonIndividual::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x21fcc30
void GreatPersonIndividual::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    m_GreatPersonIndividualType = greatPersonIndividualType ? greatPersonIndividualType : "";
    m_GreatPersonIndividualTypeHash = greatPersonIndividualType ? GameCore::Utilities::MakeHash(greatPersonIndividualType) : 0;
}

// Linux XP2 RVA 0x21fcc70
void GreatPersonIndividual::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2237c20
GreatPersonIndividual::GreatPersonIndividual() = default;

// Linux XP2 RVA 0x227cc60
// Linux XP2 RVA 0x227cd50
GreatPersonIndividual::~GreatPersonIndividual() = default;

// Linux XP2 RVA 0x231c700
void GreatPersonIndividual::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29074b0
const char* GreatPersonIndividual::GetGreatPersonClassType() const {
    return m_GreatPersonClassType.c_str();
}

// Linux XP2 RVA 0x29d40b0
const char* GreatPersonIndividual::GetBirthNameTextOverride() const {
    return m_BirthNameTextOverride ? m_BirthNameTextOverride->c_str() : nullptr;
}

// Linux XP2 RVA 0x29d40e0
const char* GreatPersonIndividual::GetBirthEffectTextOverride() const {
    return m_BirthEffectTextOverride ? m_BirthEffectTextOverride->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228cce0
    [[nodiscard]] std::int32_t GreatPersonIndividual::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2237eb0
    void GreatPersonIndividual::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d8020
    void GreatPersonIndividual::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2237ec0
    void GreatPersonIndividual::SetActionCharges(std::int32_t actionCharges) { m_ActionCharges = actionCharges; }

    // Linux XP2 RVA 0x2237ed0
    void GreatPersonIndividual::SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting) { m_ActionEffectTileHighlighting = actionEffectTileHighlighting; }

    // Linux XP2 RVA 0x2237ef0
    void GreatPersonIndividual::SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit) { m_ActionRequiresAdjacentBarbarianUnit = actionRequiresAdjacentBarbarianUnit; }

    // Linux XP2 RVA 0x2237f10
    void GreatPersonIndividual::SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain) { m_ActionRequiresAdjacentMountain = actionRequiresAdjacentMountain; }

    // Linux XP2 RVA 0x2237f30
    void GreatPersonIndividual::SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile) { m_ActionRequiresAdjacentOwnedTile = actionRequiresAdjacentOwnedTile; }

    // Linux XP2 RVA 0x2237f50
    void GreatPersonIndividual::SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory) { m_ActionRequiresCityStateTerritory = actionRequiresCityStateTerritory; }

    // Linux XP2 RVA 0x2237f70
    void GreatPersonIndividual::SetActionRequiresEnemyMilitaryUnitWithinXTiles(const std::optional<std::int32_t>& actionRequiresEnemyMilitaryUnitWithinXTiles) { m_ActionRequiresEnemyMilitaryUnitWithinXTiles = actionRequiresEnemyMilitaryUnitWithinXTiles; }

    // Linux XP2 RVA 0x2237f80
    void GreatPersonIndividual::SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory) { m_ActionRequiresEnemyTerritory = actionRequiresEnemyTerritory; }

    // Linux XP2 RVA 0x2237fa0
    void GreatPersonIndividual::SetActionRequiresGoldCost(const std::optional<std::int32_t>& actionRequiresGoldCost) { m_ActionRequiresGoldCost = actionRequiresGoldCost; }

    // Linux XP2 RVA 0x2237fb0
    void GreatPersonIndividual::SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject) { m_ActionRequiresIncompleteSpaceRaceProject = actionRequiresIncompleteSpaceRaceProject; }

    // Linux XP2 RVA 0x2237fd0
    void GreatPersonIndividual::SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder) { m_ActionRequiresIncompleteWonder = actionRequiresIncompleteWonder; }

    // Linux XP2 RVA 0x2237ff0
    void GreatPersonIndividual::SetActionRequiresLandMilitaryUnitWithinXTiles(const std::optional<std::int32_t>& actionRequiresLandMilitaryUnitWithinXTiles) { m_ActionRequiresLandMilitaryUnitWithinXTiles = actionRequiresLandMilitaryUnitWithinXTiles; }

    // Linux XP2 RVA 0x2238000
    void GreatPersonIndividual::SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit) { m_ActionRequiresNoMilitaryUnit = actionRequiresNoMilitaryUnit; }

    // Linux XP2 RVA 0x2238020
    void GreatPersonIndividual::SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory) { m_ActionRequiresNonHostileTerritory = actionRequiresNonHostileTerritory; }

    // Linux XP2 RVA 0x2238040
    void GreatPersonIndividual::SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder) { m_ActionRequiresOnOrAdjacentNaturalWonder = actionRequiresOnOrAdjacentNaturalWonder; }

    // Linux XP2 RVA 0x2238060
    void GreatPersonIndividual::SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile) { m_ActionRequiresOwnedTile = actionRequiresOwnedTile; }

    // Linux XP2 RVA 0x2238080
    void GreatPersonIndividual::SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot) { m_ActionRequiresPlayerRelicSlot = actionRequiresPlayerRelicSlot; }

    // Linux XP2 RVA 0x22380a0
    void GreatPersonIndividual::SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory) { m_ActionRequiresSuzerainTerritory = actionRequiresSuzerainTerritory; }

    // Linux XP2 RVA 0x22380c0
    void GreatPersonIndividual::SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience) { m_ActionRequiresUnitCanGainExperience = actionRequiresUnitCanGainExperience; }

    // Linux XP2 RVA 0x22380e0
    void GreatPersonIndividual::SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile) { m_ActionRequiresUnownedTile = actionRequiresUnownedTile; }

    // Linux XP2 RVA 0x2238100
    void GreatPersonIndividual::SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury) { m_ActionRequiresVisibleLuxury = actionRequiresVisibleLuxury; }

    // Linux XP2 RVA 0x2803540
    [[nodiscard]] std::optional<std::int32_t> GreatPersonIndividual::GetAreaHighlightRadius() const { return m_AreaHighlightRadius; }

    // Linux XP2 RVA 0x2238120
    void GreatPersonIndividual::SetAreaHighlightRadius(const std::optional<std::int32_t>& areaHighlightRadius) { m_AreaHighlightRadius = areaHighlightRadius; }

    // Linux XP2 RVA 0x2295fa0
    void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectTypeReference(const GreatWorkObjectType* actionRequiresCityGreatWorkObjectTypeReference) { m_ActionRequiresCityGreatWorkObjectTypeReference = actionRequiresCityGreatWorkObjectTypeReference; }

    // Linux XP2 RVA 0x2295fd0
    void GreatPersonIndividual::SetActionRequiresCompletedDistrictReference(const District* actionRequiresCompletedDistrictReference) { m_ActionRequiresCompletedDistrictReference = actionRequiresCompletedDistrictReference; }

    // Linux XP2 RVA 0x2296000
    void GreatPersonIndividual::SetActionRequiresMissingBuildingTypeReference(const Building* actionRequiresMissingBuildingTypeReference) { m_ActionRequiresMissingBuildingTypeReference = actionRequiresMissingBuildingTypeReference; }

    // Linux XP2 RVA 0x2296030
    void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureTypeReference(const Feature* actionRequiresOnOrAdjacentFeatureTypeReference) { m_ActionRequiresOnOrAdjacentFeatureTypeReference = actionRequiresOnOrAdjacentFeatureTypeReference; }

    // Linux XP2 RVA 0x2296060
    void GreatPersonIndividual::SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }

    // Linux XP2 RVA 0x2296090
    void GreatPersonIndividual::SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    // Linux XP2 RVA 0x2296380
    void GreatPersonIndividual::SetGreatWorkCollection(GreatWorkReferenceCollection&& greatWorkCollection) { m_GreatWorkCollection = std::move(greatWorkCollection); }

    // Linux XP2 RVA 0x29d4080
    [[nodiscard]] const char* GreatPersonIndividual::GetActionEffectTextOverride() const { return m_ActionEffectTextOverride ? m_ActionEffectTextOverride->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d3d40
    [[nodiscard]] const char* GreatPersonIndividual::GetActionNameTextOverride() const { return m_ActionNameTextOverride ? m_ActionNameTextOverride->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d3e20
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectType() const { return m_ActionRequiresCityGreatWorkObjectType ? m_ActionRequiresCityGreatWorkObjectType->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d3e50
    [[nodiscard]] const GreatWorkObjectType* GreatPersonIndividual::GetActionRequiresCityGreatWorkObjectTypeReference() const { return m_ActionRequiresCityGreatWorkObjectTypeReference; }

    // Linux XP2 RVA 0x242fa10
    [[nodiscard]] const District* GreatPersonIndividual::GetActionRequiresCompletedDistrictReference() const { return m_ActionRequiresCompletedDistrictReference; }

    // Linux XP2 RVA 0x29d3e80
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresCompletedDistrictType() const { return m_ActionRequiresCompletedDistrictType ? m_ActionRequiresCompletedDistrictType->c_str() : nullptr; }

    // Linux XP2 RVA 0x2c1bb00
    [[nodiscard]] std::optional<std::int32_t> GreatPersonIndividual::GetActionRequiresEnemyMilitaryUnitWithinXTiles() const { return m_ActionRequiresEnemyMilitaryUnitWithinXTiles; }

    // Linux XP2 RVA 0x29d4060
    [[nodiscard]] std::optional<std::int32_t> GreatPersonIndividual::GetActionRequiresGoldCost() const { return m_ActionRequiresGoldCost; }

    // Linux XP2 RVA 0x29d3f70
    [[nodiscard]] std::optional<std::int32_t> GreatPersonIndividual::GetActionRequiresLandMilitaryUnitWithinXTiles() const { return m_ActionRequiresLandMilitaryUnitWithinXTiles; }

    // Linux XP2 RVA 0x242fa20
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain ? m_ActionRequiresMilitaryUnitDomain->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d4020
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresMissingBuildingType() const { return m_ActionRequiresMissingBuildingType ? m_ActionRequiresMissingBuildingType->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d4050
    [[nodiscard]] const Building* GreatPersonIndividual::GetActionRequiresMissingBuildingTypeReference() const { return m_ActionRequiresMissingBuildingTypeReference; }

    // Linux XP2 RVA 0x29d3fa0
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagA() const { return m_ActionRequiresNearbyUnitWithTagA ? m_ActionRequiresNearbyUnitWithTagA->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d3fd0
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresNearbyUnitWithTagB() const { return m_ActionRequiresNearbyUnitWithTagB ? m_ActionRequiresNearbyUnitWithTagB->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d3ee0
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureType() const { return m_ActionRequiresOnOrAdjacentFeatureType ? m_ActionRequiresOnOrAdjacentFeatureType->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d3f10
    [[nodiscard]] const Feature* GreatPersonIndividual::GetActionRequiresOnOrAdjacentFeatureTypeReference() const { return m_ActionRequiresOnOrAdjacentFeatureTypeReference; }

    // Linux XP2 RVA 0x29d3f30
    [[nodiscard]] const char* GreatPersonIndividual::GetActionRequiresUnitMilitaryFormation() const { return m_ActionRequiresUnitMilitaryFormation ? m_ActionRequiresUnitMilitaryFormation->c_str() : nullptr; }

    // Linux XP2 RVA 0x29d41a0
    [[nodiscard]] const Era* GreatPersonIndividual::GetEraReference() const { return m_EraReference; }

    // Linux XP2 RVA 0x29d3c90
    [[nodiscard]] const GreatPersonClass* GreatPersonIndividual::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    // Linux XP2 RVA 0x242fa00
    [[nodiscard]] const char* GreatPersonIndividual::GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.c_str(); }

    // Linux XP2 RVA 0x203b8b0
    [[nodiscard]] const DefinitionReferenceCollection<GreatWork>& GreatPersonIndividual::GetGreatWorkCollection() const { return m_GreatWorkCollection; }

    // Linux XP2 RVA 0x295c6a0
    [[nodiscard]] const char* GreatPersonIndividual::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x29d3df0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresAdjacentBarbarianUnit() const { return m_ActionRequiresAdjacentBarbarianUnit; }

    // Linux XP2 RVA 0x29d3e00
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresAdjacentMountain() const { return m_ActionRequiresAdjacentMountain; }

    // Linux XP2 RVA 0x29d3e10
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresAdjacentOwnedTile() const { return m_ActionRequiresAdjacentOwnedTile; }

    // Linux XP2 RVA 0x29d3dd0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresCityStateTerritory() const { return m_ActionRequiresCityStateTerritory; }

    // Linux XP2 RVA 0x29d3db0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresEnemyTerritory() const { return m_ActionRequiresEnemyTerritory; }

    // Linux XP2 RVA 0x29d3eb0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresIncompleteSpaceRaceProject() const { return m_ActionRequiresIncompleteSpaceRaceProject; }

    // Linux XP2 RVA 0x29d3ec0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresIncompleteWonder() const { return m_ActionRequiresIncompleteWonder; }

    // Linux XP2 RVA 0x29d3ed0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresNoMilitaryUnit() const { return m_ActionRequiresNoMilitaryUnit; }

    // Linux XP2 RVA 0x29d3dc0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresNonHostileTerritory() const { return m_ActionRequiresNonHostileTerritory; }

    // Linux XP2 RVA 0x29d3f20
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresOnOrAdjacentNaturalWonder() const { return m_ActionRequiresOnOrAdjacentNaturalWonder; }

    // Linux XP2 RVA 0x29d3da0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresOwnedTile() const { return m_ActionRequiresOwnedTile; }

    // Linux XP2 RVA 0x29d4010
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresPlayerRelicSlot() const { return m_ActionRequiresPlayerRelicSlot; }

    // Linux XP2 RVA 0x29d3de0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresSuzerainTerritory() const { return m_ActionRequiresSuzerainTerritory; }

    // Linux XP2 RVA 0x2c1baf0
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresUnitCanGainExperience() const { return m_ActionRequiresUnitCanGainExperience; }

    // Linux XP2 RVA 0x29d3d90
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresUnownedTile() const { return m_ActionRequiresUnownedTile; }

    // Linux XP2 RVA 0x29d4000
    [[nodiscard]] bool GreatPersonIndividual::IsActionRequiresVisibleLuxury() const { return m_ActionRequiresVisibleLuxury; }

    // Linux XP2 RVA 0x29d3d80
    [[nodiscard]] std::int32_t GreatPersonIndividual::GetActionCharges() const { return m_ActionCharges; }

    // Linux XP2 RVA 0x242fa50
    [[nodiscard]] std::uint32_t GreatPersonIndividual::GetActionRequiresMilitaryUnitDomainHash() const { return m_ActionRequiresMilitaryUnitDomainHash; }

    // Linux XP2 RVA 0x29d3f60
    [[nodiscard]] std::uint32_t GreatPersonIndividual::GetActionRequiresUnitMilitaryFormationHash() const { return m_ActionRequiresUnitMilitaryFormationHash; }

    // Linux XP2 RVA 0x20591d0
    [[nodiscard]] std::uint32_t GreatPersonIndividual::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x297abc0
    [[nodiscard]] std::uint32_t GreatPersonIndividual::GetGreatPersonIndividualTypeHash() const { return m_GreatPersonIndividualTypeHash; }

    // Linux XP2 RVA 0x22d8540
    [[nodiscard]] std::uint32_t GreatPersonIndividual::GetTypeHash() const { return m_GreatPersonIndividualTypeHash; }

    // Linux XP2 RVA 0x231c730
    [[nodiscard]] const char* GreatPersonIndividual::GetTypeName() const { return m_GreatPersonIndividualType.c_str(); }

}

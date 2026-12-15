#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ff060
void Improvement::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ff0d0
void Improvement::SetDomain(const char* domain) {
    m_Domain = domain ? domain : "";
    m_DomainHash = domain ? GameCore::Utilities::MakeHash(domain) : 0;
}

// Linux XP2 RVA 0x21ff110
void Improvement::SetIcon(const char* icon) {
    m_Icon = icon ? icon : "";
}

// Linux XP2 RVA 0x21ff130
void Improvement::SetImprovementOnRemove(const char* improvementOnRemove) {
    if (improvementOnRemove) m_ImprovementOnRemove = improvementOnRemove;
    else m_ImprovementOnRemove.reset();
    m_ImprovementOnRemoveHash = improvementOnRemove ? GameCore::Utilities::MakeHash(improvementOnRemove) : 0;
}

// Linux XP2 RVA 0x21ff1b0
void Improvement::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21ff1f0
void Improvement::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21ff210
void Improvement::SetPlunderType(const char* plunderType) {
    m_PlunderType = plunderType ? plunderType : "";
    m_PlunderTypeHash = plunderType ? GameCore::Utilities::MakeHash(plunderType) : 0;
}

// Linux XP2 RVA 0x21ff250
void Improvement::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21ff2c0
void Improvement::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ff330
void Improvement::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char* yieldFromAppeal) {
    if (yieldFromAppeal) m_YieldFromAppeal = yieldFromAppeal;
    else m_YieldFromAppeal.reset();
    m_YieldFromAppealHash = yieldFromAppeal ? GameCore::Utilities::MakeHash(yieldFromAppeal) : 0;
}

// Linux XP2 RVA 0x223a0a0
Improvement::Improvement() = default;

// Linux XP2 RVA 0x227d350
// Linux XP2 RVA 0x227d480
Improvement::~Improvement() = default;

// Linux XP2 RVA 0x231ca30
void Improvement::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2282070
    [[nodiscard]] std::int32_t Improvement::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223a2e0
    void Improvement::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22dd8a0
    void Improvement::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223a2f0
    void Improvement::SetIsAdjacentSeaResource(bool adjacentSeaResource) { m_AdjacentSeaResource = adjacentSeaResource; }

    // Linux XP2 RVA 0x223a310
    void Improvement::SetIsAdjacentToLand(bool adjacentToLand) { m_AdjacentToLand = adjacentToLand; }

    // Linux XP2 RVA 0x223a330
    void Improvement::SetAirSlots(std::int32_t airSlots) { m_AirSlots = airSlots; }

    // Linux XP2 RVA 0x223a340
    void Improvement::SetAppeal(std::int32_t appeal) { m_Appeal = appeal; }

    // Linux XP2 RVA 0x223a350
    void Improvement::SetIsBarbarianCamp(bool barbarianCamp) { m_BarbarianCamp = barbarianCamp; }

    // Linux XP2 RVA 0x223a370
    void Improvement::SetIsBuildable(bool buildable) { m_Buildable = buildable; }

    // Linux XP2 RVA 0x223a390
    void Improvement::SetIsBuildInLine(bool buildInLine) { m_BuildInLine = buildInLine; }

    // Linux XP2 RVA 0x223a3b0
    void Improvement::SetIsBuildOnFrontier(bool buildOnFrontier) { m_BuildOnFrontier = buildOnFrontier; }

    // Linux XP2 RVA 0x223a3d0
    void Improvement::SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) { m_CanBuildOutsideTerritory = canBuildOutsideTerritory; }

    // Linux XP2 RVA 0x223a3f0
    void Improvement::SetIsCapturable(bool capturable) { m_Capturable = capturable; }

    // Linux XP2 RVA 0x223a410
    void Improvement::SetIsCoast(bool coast) { m_Coast = coast; }

    // Linux XP2 RVA 0x223a430
    void Improvement::SetDefenseModifier(std::int32_t defenseModifier) { m_DefenseModifier = defenseModifier; }

    // Linux XP2 RVA 0x223a440
    void Improvement::SetDispersalGold(std::int32_t dispersalGold) { m_DispersalGold = dispersalGold; }

    // Linux XP2 RVA 0x223a450
    void Improvement::SetIsEnforceTerrain(bool enforceTerrain) { m_EnforceTerrain = enforceTerrain; }

    // Linux XP2 RVA 0x223a470
    void Improvement::SetIsGoody(bool goody) { m_Goody = goody; }

    // Linux XP2 RVA 0x223a490
    void Improvement::SetIsGoodyNotify(bool goodyNotify) { m_GoodyNotify = goodyNotify; }

    // Linux XP2 RVA 0x223a4b0
    void Improvement::SetGoodyRange(const std::optional<std::int32_t>& goodyRange) { m_GoodyRange = goodyRange; }

    // Linux XP2 RVA 0x223a4c0
    void Improvement::SetGrantFortification(std::int32_t grantFortification) { m_GrantFortification = grantFortification; }

    // Linux XP2 RVA 0x223a4d0
    void Improvement::SetHousing(std::int32_t housing) { m_Housing = housing; }

    // Linux XP2 RVA 0x223a4e0
    void Improvement::SetMinimumAppeal(const std::optional<std::int32_t>& minimumAppeal) { m_MinimumAppeal = minimumAppeal; }

    // Linux XP2 RVA 0x223a4f0
    void Improvement::SetMovementChange(std::int32_t movementChange) { m_MovementChange = movementChange; }

    // Linux XP2 RVA 0x223a500
    void Improvement::SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) { m_NoAdjacentSpecialtyDistrict = noAdjacentSpecialtyDistrict; }

    // Linux XP2 RVA 0x223a520
    void Improvement::SetIsOnePerCity(bool onePerCity) { m_OnePerCity = onePerCity; }

    // Linux XP2 RVA 0x223a540
    void Improvement::SetIsOnlyOpenBorders(bool onlyOpenBorders) { m_OnlyOpenBorders = onlyOpenBorders; }

    // Linux XP2 RVA 0x223a560
    void Improvement::SetPlunderAmount(std::int32_t plunderAmount) { m_PlunderAmount = plunderAmount; }

    // Linux XP2 RVA 0x223a570
    void Improvement::SetReligiousUnitHealRate(std::int32_t religiousUnitHealRate) { m_ReligiousUnitHealRate = religiousUnitHealRate; }

    // Linux XP2 RVA 0x223a580
    void Improvement::SetIsRemovable(bool removable) { m_Removable = removable; }

    // Linux XP2 RVA 0x223a5a0
    void Improvement::SetIsRemoveOnEntry(bool removeOnEntry) { m_RemoveOnEntry = removeOnEntry; }

    // Linux XP2 RVA 0x223a5c0
    void Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) { m_RequiresAdjacentBonusOrLuxury = requiresAdjacentBonusOrLuxury; }

    // Linux XP2 RVA 0x223a5e0
    void Improvement::SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) { m_RequiresAdjacentLuxury = requiresAdjacentLuxury; }

    // Linux XP2 RVA 0x223a600
    void Improvement::SetRequiresRiver(std::int32_t requiresRiver) { m_RequiresRiver = requiresRiver; }

    // Linux XP2 RVA 0x223a610
    void Improvement::SetIsSameAdjacentValid(bool sameAdjacentValid) { m_SameAdjacentValid = sameAdjacentValid; }

    // Linux XP2 RVA 0x223a630
    void Improvement::SetTilesPerGoody(const std::optional<std::int32_t>& tilesPerGoody) { m_TilesPerGoody = tilesPerGoody; }

    // Linux XP2 RVA 0x223a640
    void Improvement::SetTilesRequired(std::int32_t tilesRequired) { m_TilesRequired = tilesRequired; }

    // Linux XP2 RVA 0x223a650
    void Improvement::SetValidAdjacentTerrainAmount(std::int32_t validAdjacentTerrainAmount) { m_ValidAdjacentTerrainAmount = validAdjacentTerrainAmount; }

    // Linux XP2 RVA 0x281fc20
    [[nodiscard]] std::int32_t Improvement::GetWeaponSlots() const { return m_WeaponSlots; }

    // Linux XP2 RVA 0x223a660
    void Improvement::SetWeaponSlots(std::int32_t weaponSlots) { m_WeaponSlots = weaponSlots; }

    // Linux XP2 RVA 0x223a670
    void Improvement::SetIsWorkable(bool workable) { m_Workable = workable; }

    // Linux XP2 RVA 0x223a690
    void Improvement::SetYieldFromAppealPercent(std::int32_t yieldFromAppealPercent) { m_YieldFromAppealPercent = yieldFromAppealPercent; }

    // Linux XP2 RVA 0x2296f70
    void Improvement::SetAdjacencyYieldChanges(Improvement_AdjacencyReferenceCollection&& adjacencyYieldChanges) { m_AdjacencyYieldChanges = std::move(adjacencyYieldChanges); }

    // Linux XP2 RVA 0x22972f0
    void Improvement::SetBonusYieldChanges(Improvement_BonusYieldChangeReferenceCollection&& bonusYieldChanges) { m_BonusYieldChanges = std::move(bonusYieldChanges); }

    // Linux XP2 RVA 0x2297670
    void Improvement::SetInvalidAdjacentFeature(Improvement_InvalidAdjacentFeatureReferenceCollection&& invalidAdjacentFeature) { m_InvalidAdjacentFeature = std::move(invalidAdjacentFeature); }

    // Linux XP2 RVA 0x2297730
    void Improvement::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2297760
    void Improvement::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x21d5e30
    [[nodiscard]] const Improvement_TourismReferenceCollection& Improvement::GetTourismCollection() const { return m_TourismCollection; }

    // Linux XP2 RVA 0x2297790
    void Improvement::SetTourismCollection(Improvement_TourismReferenceCollection&& tourismCollection) { m_TourismCollection = std::move(tourismCollection); }

    // Linux XP2 RVA 0x22977c0
    void Improvement::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x2297ab0
    void Improvement::SetValidAdjacentResources(Improvement_ValidAdjacentResourceReferenceCollection&& validAdjacentResources) { m_ValidAdjacentResources = std::move(validAdjacentResources); }

    // Linux XP2 RVA 0x2297e30
    void Improvement::SetValidAdjacentTerrains(Improvement_ValidAdjacentTerrainReferenceCollection&& validAdjacentTerrains) { m_ValidAdjacentTerrains = std::move(validAdjacentTerrains); }

    // Linux XP2 RVA 0x22981b0
    void Improvement::SetValidBuildUnits(Improvement_ValidBuildUnitReferenceCollection&& validBuildUnits) { m_ValidBuildUnits = std::move(validBuildUnits); }

    // Linux XP2 RVA 0x2298270
    void Improvement::SetValidFeatures(FeatureReferenceCollection&& validFeatures) { m_ValidFeatures = std::move(validFeatures); }

    // Linux XP2 RVA 0x2298560
    void Improvement::SetValidResources(Improvement_ValidResourceReferenceCollection&& validResources) { m_ValidResources = std::move(validResources); }

    // Linux XP2 RVA 0x2298620
    void Improvement::SetValidTerrains(TerrainReferenceCollection&& validTerrains) { m_ValidTerrains = std::move(validTerrains); }

    // Linux XP2 RVA 0x2298910
    void Improvement::SetYieldChanges(Improvement_YieldChangeReferenceCollection&& yieldChanges) { m_YieldChanges = std::move(yieldChanges); }

    // Linux XP2 RVA 0x22989d0
    void Improvement::SetYieldFromAppealReference(const Yield* yieldFromAppealReference) { m_YieldFromAppealReference = yieldFromAppealReference; }

    // Linux XP2 RVA 0x2a3e1e0
    [[nodiscard]] bool Improvement::IsAdjacentSeaResource() const { return m_AdjacentSeaResource; }

    // Linux XP2 RVA 0x21d5dc0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_Adjacency>& Improvement::GetAdjacencyYieldChanges() const { return m_AdjacencyYieldChanges; }

    // Linux XP2 RVA 0x2a414c0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_BonusYieldChange>& Improvement::GetBonusYieldChanges() const { return m_BonusYieldChanges; }

    // Linux XP2 RVA 0x20f3fc0
    [[nodiscard]] const char* Improvement::GetImprovementType() const { return m_ImprovementType.c_str(); }

    // Linux XP2 RVA 0x2a3e0a0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_InvalidAdjacentFeature>& Improvement::GetInvalidAdjacentFeature() const { return m_InvalidAdjacentFeature; }

    // Linux XP2 RVA 0x2a3e020
    [[nodiscard]] std::optional<std::int32_t> Improvement::GetMinimumAppeal() const { return m_MinimumAppeal; }

    // Linux XP2 RVA 0x242fe60
    [[nodiscard]] const char* Improvement::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2a81220
    [[nodiscard]] const char* Improvement::GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe2630
    [[nodiscard]] const Civic* Improvement::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x26d1580
    [[nodiscard]] const char* Improvement::GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe2620
    [[nodiscard]] const Technology* Improvement::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x29f24d0
    [[nodiscard]] const Trait* Improvement::GetTraitReference() const { return m_TraitReference; }

    // Linux XP2 RVA 0x20e2c30
    [[nodiscard]] const char* Improvement::GetTypeName() const { return m_ImprovementType.c_str(); }

    // Linux XP2 RVA 0x2a3e1c0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidAdjacentResource>& Improvement::GetValidAdjacentResources() const { return m_ValidAdjacentResources; }

    // Linux XP2 RVA 0x2a3e080
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidAdjacentTerrain>& Improvement::GetValidAdjacentTerrains() const { return m_ValidAdjacentTerrains; }

    // Linux XP2 RVA 0x21d5ea0
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidBuildUnit>& Improvement::GetValidBuildUnits() const { return m_ValidBuildUnits; }

    // Linux XP2 RVA 0x21d5fa0
    [[nodiscard]] const DefinitionReferenceCollection<Feature>& Improvement::GetValidFeatures() const { return m_ValidFeatures; }

    // Linux XP2 RVA 0x21d5f40
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_ValidResource>& Improvement::GetValidResources() const { return m_ValidResources; }

    // Linux XP2 RVA 0x2a3e0d0
    [[nodiscard]] const DefinitionReferenceCollection<Terrain>& Improvement::GetValidTerrains() const { return m_ValidTerrains; }

    // Linux XP2 RVA 0x21d5d70
    [[nodiscard]] const DefinitionReferenceCollection<Improvement_YieldChange>& Improvement::GetYieldChanges() const { return m_YieldChanges; }

    // Linux XP2 RVA 0x21d5e10
    [[nodiscard]] const Yield* Improvement::GetYieldFromAppealReference() const { return m_YieldFromAppealReference; }

    // Linux XP2 RVA 0x2a3e070
    [[nodiscard]] bool Improvement::IsAdjacentToLand() const { return m_AdjacentToLand; }

    // Linux XP2 RVA 0x2a3dff0
    [[nodiscard]] bool Improvement::IsBuildInLine() const { return m_BuildInLine; }

    // Linux XP2 RVA 0x2a3dfe0
    [[nodiscard]] bool Improvement::IsBuildOnFrontier() const { return m_BuildOnFrontier; }

    // Linux XP2 RVA 0x2a3e110
    [[nodiscard]] bool Improvement::IsBuildable() const { return m_Buildable; }

    // Linux XP2 RVA 0x26d4490
    [[nodiscard]] bool Improvement::IsCanBuildOutsideTerritory() const { return m_CanBuildOutsideTerritory; }

    // Linux XP2 RVA 0x2882f10
    [[nodiscard]] bool Improvement::IsCapturable() const { return m_Capturable; }

    // Linux XP2 RVA 0x2a3e040
    [[nodiscard]] bool Improvement::IsCoast() const { return m_Coast; }

    // Linux XP2 RVA 0x2a3e0c0
    [[nodiscard]] bool Improvement::IsEnforceTerrain() const { return m_EnforceTerrain; }

    // Linux XP2 RVA 0x2bcae50
    [[nodiscard]] bool Improvement::IsGoodyNotify() const { return m_GoodyNotify; }

    // Linux XP2 RVA 0x2a3e050
    [[nodiscard]] bool Improvement::IsNoAdjacentSpecialtyDistrict() const { return m_NoAdjacentSpecialtyDistrict; }

    // Linux XP2 RVA 0x2882f00
    [[nodiscard]] bool Improvement::IsOnePerCity() const { return m_OnePerCity; }

    // Linux XP2 RVA 0x2a3dfd0
    [[nodiscard]] bool Improvement::IsOnlyOpenBorders() const { return m_OnlyOpenBorders; }

    // Linux XP2 RVA 0x2a3e1f0
    [[nodiscard]] bool Improvement::IsRequiresAdjacentBonusOrLuxury() const { return m_RequiresAdjacentBonusOrLuxury; }

    // Linux XP2 RVA 0x2a3e200
    [[nodiscard]] bool Improvement::IsRequiresAdjacentLuxury() const { return m_RequiresAdjacentLuxury; }

    // Linux XP2 RVA 0x2a3dfc0
    [[nodiscard]] bool Improvement::IsSameAdjacentValid() const { return m_SameAdjacentValid; }

    // Linux XP2 RVA 0x2870f90
    [[nodiscard]] bool Improvement::IsWorkable() const { return m_Workable; }

    // Linux XP2 RVA 0x1fccd10
    [[nodiscard]] std::uint32_t Improvement::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x21d5e80
    [[nodiscard]] std::int32_t Improvement::GetDefenseModifier() const { return m_DefenseModifier; }

    // Linux XP2 RVA 0x2a3e060
    [[nodiscard]] std::uint32_t Improvement::GetDomainHash() const { return m_DomainHash; }

    // Linux XP2 RVA 0x21d5e90
    [[nodiscard]] std::int32_t Improvement::GetGrantFortification() const { return m_GrantFortification; }

    // Linux XP2 RVA 0x1fe5b50
    [[nodiscard]] std::uint32_t Improvement::GetImprovementTypeHash() const { return m_ImprovementTypeHash; }

    // Linux XP2 RVA 0x2bcad80
    [[nodiscard]] std::int32_t Improvement::GetMovementChange() const { return m_MovementChange; }

    // Linux XP2 RVA 0x20e09a0
    [[nodiscard]] std::int32_t Improvement::GetPlunderAmount() const { return m_PlunderAmount; }

    // Linux XP2 RVA 0x28e0b50
    [[nodiscard]] std::uint32_t Improvement::GetPlunderTypeHash() const { return m_PlunderTypeHash; }

    // Linux XP2 RVA 0x2bf5620
    [[nodiscard]] std::int32_t Improvement::GetReligiousUnitHealRate() const { return m_ReligiousUnitHealRate; }

    // Linux XP2 RVA 0x2a3e010
    [[nodiscard]] std::int32_t Improvement::GetRequiresRiver() const { return m_RequiresRiver; }

    // Linux XP2 RVA 0x1ffbfc0
    [[nodiscard]] std::uint32_t Improvement::GetTypeHash() const { return m_ImprovementTypeHash; }

    // Linux XP2 RVA 0x2a3e470
    [[nodiscard]] std::int32_t Improvement::GetValidAdjacentTerrainAmount() const { return m_ValidAdjacentTerrainAmount; }

    // Linux XP2 RVA 0x2bf6a60
    [[nodiscard]] std::uint32_t Improvement::GetYieldFromAppealHash() const { return m_YieldFromAppealHash; }

    // Linux XP2 RVA 0x21d5e20
    [[nodiscard]] std::int32_t Improvement::GetYieldFromAppealPercent() const { return m_YieldFromAppealPercent; }

}

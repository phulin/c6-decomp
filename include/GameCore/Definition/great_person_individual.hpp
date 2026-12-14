#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatPersonIndividual : public IProperties {
public:
    std::uint32_t m_ActionEffectTextOverrideHash{};
    std::uint32_t m_ActionNameTextOverrideHash{};
    std::uint32_t m_ActionRequiresCityGreatWorkObjectTypeHash{};
    std::uint32_t m_ActionRequiresCompletedDistrictTypeHash{};
    std::uint32_t m_ActionRequiresMissingBuildingTypeHash{};
    std::uint32_t m_ActionRequiresOnOrAdjacentFeatureTypeHash{};
    std::optional<std::string> m_BirthEffectTextOverride{};
    std::uint32_t m_BirthEffectTextOverrideHash{};
    std::optional<std::string> m_BirthNameTextOverride{};
    std::uint32_t m_BirthNameTextOverrideHash{};
    std::string m_EraType{};
    std::string m_Gender{};
    std::uint32_t m_GenderHash{};
    std::string m_GreatPersonClassType{};

    std::int32_t m_DatabaseRowId{};
    std::optional<std::int32_t> m_AreaHighlightRadius{};
    bool m_ActionEffectTileHighlighting{};

    // Linux XP2 RVA 0x228cce0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2237eb0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d8020
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2237ec0
    void SetActionCharges(std::int32_t actionCharges) { m_ActionCharges = actionCharges; }
    // Linux XP2 RVA 0x2237ed0
    void SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting) { m_ActionEffectTileHighlighting = actionEffectTileHighlighting; }
    // Linux XP2 RVA 0x2237ef0
    void SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit) { m_ActionRequiresAdjacentBarbarianUnit = actionRequiresAdjacentBarbarianUnit; }
    // Linux XP2 RVA 0x2237f10
    void SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain) { m_ActionRequiresAdjacentMountain = actionRequiresAdjacentMountain; }
    // Linux XP2 RVA 0x2237f30
    void SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile) { m_ActionRequiresAdjacentOwnedTile = actionRequiresAdjacentOwnedTile; }
    // Linux XP2 RVA 0x2237f50
    void SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory) { m_ActionRequiresCityStateTerritory = actionRequiresCityStateTerritory; }
    // Linux XP2 RVA 0x2237f70
    void SetActionRequiresEnemyMilitaryUnitWithinXTiles(const std::optional<std::int32_t>& actionRequiresEnemyMilitaryUnitWithinXTiles) { m_ActionRequiresEnemyMilitaryUnitWithinXTiles = actionRequiresEnemyMilitaryUnitWithinXTiles; }
    // Linux XP2 RVA 0x2237f80
    void SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory) { m_ActionRequiresEnemyTerritory = actionRequiresEnemyTerritory; }
    // Linux XP2 RVA 0x2237fa0
    void SetActionRequiresGoldCost(const std::optional<std::int32_t>& actionRequiresGoldCost) { m_ActionRequiresGoldCost = actionRequiresGoldCost; }
    // Linux XP2 RVA 0x2237fb0
    void SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject) { m_ActionRequiresIncompleteSpaceRaceProject = actionRequiresIncompleteSpaceRaceProject; }
    // Linux XP2 RVA 0x2237fd0
    void SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder) { m_ActionRequiresIncompleteWonder = actionRequiresIncompleteWonder; }
    // Linux XP2 RVA 0x2237ff0
    void SetActionRequiresLandMilitaryUnitWithinXTiles(const std::optional<std::int32_t>& actionRequiresLandMilitaryUnitWithinXTiles) { m_ActionRequiresLandMilitaryUnitWithinXTiles = actionRequiresLandMilitaryUnitWithinXTiles; }
    // Linux XP2 RVA 0x2238000
    void SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit) { m_ActionRequiresNoMilitaryUnit = actionRequiresNoMilitaryUnit; }
    // Linux XP2 RVA 0x2238020
    void SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory) { m_ActionRequiresNonHostileTerritory = actionRequiresNonHostileTerritory; }
    // Linux XP2 RVA 0x2238040
    void SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder) { m_ActionRequiresOnOrAdjacentNaturalWonder = actionRequiresOnOrAdjacentNaturalWonder; }
    // Linux XP2 RVA 0x2238060
    void SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile) { m_ActionRequiresOwnedTile = actionRequiresOwnedTile; }
    // Linux XP2 RVA 0x2238080
    void SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot) { m_ActionRequiresPlayerRelicSlot = actionRequiresPlayerRelicSlot; }
    // Linux XP2 RVA 0x22380a0
    void SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory) { m_ActionRequiresSuzerainTerritory = actionRequiresSuzerainTerritory; }
    // Linux XP2 RVA 0x22380c0
    void SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience) { m_ActionRequiresUnitCanGainExperience = actionRequiresUnitCanGainExperience; }
    // Linux XP2 RVA 0x22380e0
    void SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile) { m_ActionRequiresUnownedTile = actionRequiresUnownedTile; }
    // Linux XP2 RVA 0x2238100
    void SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury) { m_ActionRequiresVisibleLuxury = actionRequiresVisibleLuxury; }
    // Linux XP2 RVA 0x2803540
    [[nodiscard]] std::optional<std::int32_t> GetAreaHighlightRadius() const { return m_AreaHighlightRadius; }
    // Linux XP2 RVA 0x2238120
    void SetAreaHighlightRadius(const std::optional<std::int32_t>& areaHighlightRadius) { m_AreaHighlightRadius = areaHighlightRadius; }
    // Linux XP2 RVA 0x2295fa0
    void SetActionRequiresCityGreatWorkObjectTypeReference(const GreatWorkObjectType* actionRequiresCityGreatWorkObjectTypeReference) { m_ActionRequiresCityGreatWorkObjectTypeReference = actionRequiresCityGreatWorkObjectTypeReference; }
    // Linux XP2 RVA 0x2295fd0
    void SetActionRequiresCompletedDistrictReference(const District* actionRequiresCompletedDistrictReference) { m_ActionRequiresCompletedDistrictReference = actionRequiresCompletedDistrictReference; }
    // Linux XP2 RVA 0x2296000
    void SetActionRequiresMissingBuildingTypeReference(const Building* actionRequiresMissingBuildingTypeReference) { m_ActionRequiresMissingBuildingTypeReference = actionRequiresMissingBuildingTypeReference; }
    // Linux XP2 RVA 0x2296030
    void SetActionRequiresOnOrAdjacentFeatureTypeReference(const Feature* actionRequiresOnOrAdjacentFeatureTypeReference) { m_ActionRequiresOnOrAdjacentFeatureTypeReference = actionRequiresOnOrAdjacentFeatureTypeReference; }
    // Linux XP2 RVA 0x2296060
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x2296090
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
    // Linux XP2 RVA 0x2296380
    void SetGreatWorkCollection(GreatWorkReferenceCollection&& greatWorkCollection) { m_GreatWorkCollection = std::move(greatWorkCollection); }

    std::optional<std::int32_t> m_ActionRequiresEnemyMilitaryUnitWithinXTiles{};
    std::optional<std::int32_t> m_ActionRequiresGoldCost{};
    std::optional<std::int32_t> m_ActionRequiresLandMilitaryUnitWithinXTiles{};
    std::string m_GreatPersonIndividualType{};
    std::string m_Name{};
    std::optional<std::string> m_ActionEffectTextOverride{};
    std::optional<std::string> m_ActionNameTextOverride{};
    std::optional<std::string> m_ActionRequiresCityGreatWorkObjectType{};
    std::optional<std::string> m_ActionRequiresCompletedDistrictType{};
    std::optional<std::string> m_ActionRequiresMilitaryUnitDomain{};
    std::optional<std::string> m_ActionRequiresMissingBuildingType{};
    std::optional<std::string> m_ActionRequiresNearbyUnitWithTagA{};
    std::optional<std::string> m_ActionRequiresNearbyUnitWithTagB{};
    std::optional<std::string> m_ActionRequiresOnOrAdjacentFeatureType{};
    std::optional<std::string> m_ActionRequiresUnitMilitaryFormation{};
    bool m_ActionRequiresEnemyTerritory{};
    bool m_ActionRequiresCityStateTerritory{};
    bool m_ActionRequiresAdjacentBarbarianUnit{};
    bool m_ActionRequiresAdjacentMountain{};
    bool m_ActionRequiresAdjacentOwnedTile{};
    bool m_ActionRequiresIncompleteSpaceRaceProject{};
    bool m_ActionRequiresIncompleteWonder{};
    bool m_ActionRequiresUnownedTile{};
    bool m_ActionRequiresOwnedTile{};
    bool m_ActionRequiresNonHostileTerritory{};
    bool m_ActionRequiresSuzerainTerritory{};
    bool m_ActionRequiresNoMilitaryUnit{};
    bool m_ActionRequiresOnOrAdjacentNaturalWonder{};
    bool m_ActionRequiresPlayerRelicSlot{};
    bool m_ActionRequiresUnitCanGainExperience{};
    bool m_ActionRequiresVisibleLuxury{};
    const GreatWorkObjectType* m_ActionRequiresCityGreatWorkObjectTypeReference{};
    const District* m_ActionRequiresCompletedDistrictReference{};
    const Building* m_ActionRequiresMissingBuildingTypeReference{};
    const Feature* m_ActionRequiresOnOrAdjacentFeatureTypeReference{};
    const Era* m_EraReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};
    DefinitionReferenceCollection<GreatWork> m_GreatWorkCollection{};

    // Linux XP2 RVA 0x29d4080
    [[nodiscard]] const char* GetActionEffectTextOverride() const { return m_ActionEffectTextOverride ? m_ActionEffectTextOverride->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d3d40
    [[nodiscard]] const char* GetActionNameTextOverride() const { return m_ActionNameTextOverride ? m_ActionNameTextOverride->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d3e20
    [[nodiscard]] const char* GetActionRequiresCityGreatWorkObjectType() const { return m_ActionRequiresCityGreatWorkObjectType ? m_ActionRequiresCityGreatWorkObjectType->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d3e50
    [[nodiscard]] const GreatWorkObjectType* GetActionRequiresCityGreatWorkObjectTypeReference() const { return m_ActionRequiresCityGreatWorkObjectTypeReference; }
    // Linux XP2 RVA 0x242fa10
    [[nodiscard]] const District* GetActionRequiresCompletedDistrictReference() const { return m_ActionRequiresCompletedDistrictReference; }
    // Linux XP2 RVA 0x29d3e80
    [[nodiscard]] const char* GetActionRequiresCompletedDistrictType() const { return m_ActionRequiresCompletedDistrictType ? m_ActionRequiresCompletedDistrictType->c_str() : nullptr; }
    // Linux XP2 RVA 0x2c1bb00
    [[nodiscard]] std::optional<std::int32_t> GetActionRequiresEnemyMilitaryUnitWithinXTiles() const { return m_ActionRequiresEnemyMilitaryUnitWithinXTiles; }
    // Linux XP2 RVA 0x29d4060
    [[nodiscard]] std::optional<std::int32_t> GetActionRequiresGoldCost() const { return m_ActionRequiresGoldCost; }
    // Linux XP2 RVA 0x29d3f70
    [[nodiscard]] std::optional<std::int32_t> GetActionRequiresLandMilitaryUnitWithinXTiles() const { return m_ActionRequiresLandMilitaryUnitWithinXTiles; }
    // Linux XP2 RVA 0x242fa20
    [[nodiscard]] const char* GetActionRequiresMilitaryUnitDomain() const { return m_ActionRequiresMilitaryUnitDomain ? m_ActionRequiresMilitaryUnitDomain->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d4020
    [[nodiscard]] const char* GetActionRequiresMissingBuildingType() const { return m_ActionRequiresMissingBuildingType ? m_ActionRequiresMissingBuildingType->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d4050
    [[nodiscard]] const Building* GetActionRequiresMissingBuildingTypeReference() const { return m_ActionRequiresMissingBuildingTypeReference; }
    // Linux XP2 RVA 0x29d3fa0
    [[nodiscard]] const char* GetActionRequiresNearbyUnitWithTagA() const { return m_ActionRequiresNearbyUnitWithTagA ? m_ActionRequiresNearbyUnitWithTagA->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d3fd0
    [[nodiscard]] const char* GetActionRequiresNearbyUnitWithTagB() const { return m_ActionRequiresNearbyUnitWithTagB ? m_ActionRequiresNearbyUnitWithTagB->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d3ee0
    [[nodiscard]] const char* GetActionRequiresOnOrAdjacentFeatureType() const { return m_ActionRequiresOnOrAdjacentFeatureType ? m_ActionRequiresOnOrAdjacentFeatureType->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d3f10
    [[nodiscard]] const Feature* GetActionRequiresOnOrAdjacentFeatureTypeReference() const { return m_ActionRequiresOnOrAdjacentFeatureTypeReference; }
    // Linux XP2 RVA 0x29d3f30
    [[nodiscard]] const char* GetActionRequiresUnitMilitaryFormation() const { return m_ActionRequiresUnitMilitaryFormation ? m_ActionRequiresUnitMilitaryFormation->c_str() : nullptr; }
    // Linux XP2 RVA 0x29d41a0
    [[nodiscard]] const Era* GetEraReference() const { return m_EraReference; }
    // Linux XP2 RVA 0x29d3c90
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
    // Linux XP2 RVA 0x242fa00
    [[nodiscard]] const char* GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.c_str(); }
    // Linux XP2 RVA 0x203b8b0
    [[nodiscard]] const DefinitionReferenceCollection<GreatWork>& GetGreatWorkCollection() const { return m_GreatWorkCollection; }
    // Linux XP2 RVA 0x295c6a0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29d3df0
    [[nodiscard]] bool IsActionRequiresAdjacentBarbarianUnit() const { return m_ActionRequiresAdjacentBarbarianUnit; }
    // Linux XP2 RVA 0x29d3e00
    [[nodiscard]] bool IsActionRequiresAdjacentMountain() const { return m_ActionRequiresAdjacentMountain; }
    // Linux XP2 RVA 0x29d3e10
    [[nodiscard]] bool IsActionRequiresAdjacentOwnedTile() const { return m_ActionRequiresAdjacentOwnedTile; }
    // Linux XP2 RVA 0x29d3dd0
    [[nodiscard]] bool IsActionRequiresCityStateTerritory() const { return m_ActionRequiresCityStateTerritory; }
    // Linux XP2 RVA 0x29d3db0
    [[nodiscard]] bool IsActionRequiresEnemyTerritory() const { return m_ActionRequiresEnemyTerritory; }
    // Linux XP2 RVA 0x29d3eb0
    [[nodiscard]] bool IsActionRequiresIncompleteSpaceRaceProject() const { return m_ActionRequiresIncompleteSpaceRaceProject; }
    // Linux XP2 RVA 0x29d3ec0
    [[nodiscard]] bool IsActionRequiresIncompleteWonder() const { return m_ActionRequiresIncompleteWonder; }
    // Linux XP2 RVA 0x29d3ed0
    [[nodiscard]] bool IsActionRequiresNoMilitaryUnit() const { return m_ActionRequiresNoMilitaryUnit; }
    // Linux XP2 RVA 0x29d3dc0
    [[nodiscard]] bool IsActionRequiresNonHostileTerritory() const { return m_ActionRequiresNonHostileTerritory; }
    // Linux XP2 RVA 0x29d3f20
    [[nodiscard]] bool IsActionRequiresOnOrAdjacentNaturalWonder() const { return m_ActionRequiresOnOrAdjacentNaturalWonder; }
    // Linux XP2 RVA 0x29d3da0
    [[nodiscard]] bool IsActionRequiresOwnedTile() const { return m_ActionRequiresOwnedTile; }
    // Linux XP2 RVA 0x29d4010
    [[nodiscard]] bool IsActionRequiresPlayerRelicSlot() const { return m_ActionRequiresPlayerRelicSlot; }
    // Linux XP2 RVA 0x29d3de0
    [[nodiscard]] bool IsActionRequiresSuzerainTerritory() const { return m_ActionRequiresSuzerainTerritory; }
    // Linux XP2 RVA 0x2c1baf0
    [[nodiscard]] bool IsActionRequiresUnitCanGainExperience() const { return m_ActionRequiresUnitCanGainExperience; }
    // Linux XP2 RVA 0x29d3d90
    [[nodiscard]] bool IsActionRequiresUnownedTile() const { return m_ActionRequiresUnownedTile; }
    // Linux XP2 RVA 0x29d4000
    [[nodiscard]] bool IsActionRequiresVisibleLuxury() const { return m_ActionRequiresVisibleLuxury; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatPersonIndividualTypeHash{};
    std::uint32_t m_ActionRequiresMilitaryUnitDomainHash{};
    std::uint32_t m_ActionRequiresUnitMilitaryFormationHash{};
    std::int32_t m_ActionCharges{};

    // Linux XP2 RVA 0x29d3d80
    [[nodiscard]] std::int32_t GetActionCharges() const { return m_ActionCharges; }
    // Linux XP2 RVA 0x242fa50
    [[nodiscard]] std::uint32_t GetActionRequiresMilitaryUnitDomainHash() const { return m_ActionRequiresMilitaryUnitDomainHash; }
    // Linux XP2 RVA 0x29d3f60
    [[nodiscard]] std::uint32_t GetActionRequiresUnitMilitaryFormationHash() const { return m_ActionRequiresUnitMilitaryFormationHash; }
    // Linux XP2 RVA 0x20591d0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x297abc0
    [[nodiscard]] std::uint32_t GetGreatPersonIndividualTypeHash() const { return m_GreatPersonIndividualTypeHash; }
    // Linux XP2 RVA 0x22d8540
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatPersonIndividualTypeHash; }

    void SetActionEffectTextOverride(const char * actionEffectTextOverride);
    void SetActionNameTextOverride(const char * actionNameTextOverride);
    void SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType);
    void SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType);
    void SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain);
    void SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType);
    void SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA);
    void SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB);
    void SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType);
    void SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation);
    void SetBirthEffectTextOverride(const char * birthEffectTextOverride);
    void SetBirthNameTextOverride(const char * birthNameTextOverride);
    void SetEraType(const char * eraType);
    void SetGender(const char * gender);
    void SetGreatPersonClassType(const char * greatPersonClassType);
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    void SetName(const char * name);
    // XP2 declaration 0x2237c20
    static void Construct();
    // XP2 declaration 0x227cc60
    // XP2 declaration 0x227cd50
    void Destruct();
    // XP2 declaration 0x231c700
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // Linux XP2 RVA 0x231c730
    [[nodiscard]] const char* GetTypeName() const { return m_GreatPersonIndividualType.c_str(); }
    const char * GetGreatPersonClassType() const;
    const char * GetBirthNameTextOverride() const;
    const char * GetBirthEffectTextOverride() const;
};
}

#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatPersonIndividual : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GenderHash{};
    std::uint32_t m_GreatPersonIndividualTypeHash{};
    std::uint32_t m_ActionEffectTextOverrideHash{};
    std::uint32_t m_ActionNameTextOverrideHash{};
    std::uint32_t m_ActionRequiresCityGreatWorkObjectTypeHash{};
    std::uint32_t m_ActionRequiresCompletedDistrictTypeHash{};
    std::uint32_t m_ActionRequiresMilitaryUnitDomainHash{};
    std::uint32_t m_ActionRequiresMissingBuildingTypeHash{};
    std::uint32_t m_ActionRequiresOnOrAdjacentFeatureTypeHash{};
    std::uint32_t m_ActionRequiresUnitMilitaryFormationHash{};
    std::uint32_t m_BirthEffectTextOverrideHash{};
    std::uint32_t m_BirthNameTextOverrideHash{};
    std::int32_t m_ActionCharges{};
    std::optional<std::int32_t> m_ActionRequiresEnemyMilitaryUnitWithinXTiles{};
    std::optional<std::int32_t> m_ActionRequiresGoldCost{};
    std::optional<std::int32_t> m_ActionRequiresLandMilitaryUnitWithinXTiles{};
    std::optional<std::int32_t> m_AreaHighlightRadius{};
    std::string m_EraType{};
    std::string m_Gender{};
    std::string m_GreatPersonClassType{};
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
    std::optional<std::string> m_BirthEffectTextOverride{};
    std::optional<std::string> m_BirthNameTextOverride{};
    bool m_ActionEffectTileHighlighting{};
    bool m_ActionRequiresAdjacentBarbarianUnit{};
    bool m_ActionRequiresAdjacentMountain{};
    bool m_ActionRequiresAdjacentOwnedTile{};
    bool m_ActionRequiresCityStateTerritory{};
    bool m_ActionRequiresEnemyTerritory{};
    bool m_ActionRequiresIncompleteSpaceRaceProject{};
    bool m_ActionRequiresIncompleteWonder{};
    bool m_ActionRequiresNoMilitaryUnit{};
    bool m_ActionRequiresNonHostileTerritory{};
    bool m_ActionRequiresOnOrAdjacentNaturalWonder{};
    bool m_ActionRequiresOwnedTile{};
    bool m_ActionRequiresPlayerRelicSlot{};
    bool m_ActionRequiresSuzerainTerritory{};
    bool m_ActionRequiresUnitCanGainExperience{};
    bool m_ActionRequiresUnownedTile{};
    bool m_ActionRequiresVisibleLuxury{};
    const GreatWorkObjectType* m_ActionRequiresCityGreatWorkObjectTypeReference{};
    const District* m_ActionRequiresCompletedDistrictReference{};
    const Building* m_ActionRequiresMissingBuildingTypeReference{};
    const Feature* m_ActionRequiresOnOrAdjacentFeatureTypeReference{};
    const Era* m_EraReference{};
    const GreatPersonClass* m_GreatPersonClassReference{};
    DefinitionReferenceCollection<GreatWork> m_GreatWorkCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetActionCharges(std::int32_t actionCharges);
    void SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting);
    void SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit);
    void SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain);
    void SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile);
    void SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory);
    void SetActionRequiresEnemyMilitaryUnitWithinXTiles(const std::optional<std::int32_t>& actionRequiresEnemyMilitaryUnitWithinXTiles);
    void SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory);
    void SetActionRequiresGoldCost(const std::optional<std::int32_t>& actionRequiresGoldCost);
    void SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject);
    void SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder);
    void SetActionRequiresLandMilitaryUnitWithinXTiles(const std::optional<std::int32_t>& actionRequiresLandMilitaryUnitWithinXTiles);
    void SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit);
    void SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory);
    void SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder);
    void SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile);
    void SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot);
    void SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory);
    void SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience);
    void SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile);
    void SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury);
    [[nodiscard]] std::optional<std::int32_t> GetAreaHighlightRadius() const;
    void SetAreaHighlightRadius(const std::optional<std::int32_t>& areaHighlightRadius);
    void SetActionRequiresCityGreatWorkObjectTypeReference(const GreatWorkObjectType* actionRequiresCityGreatWorkObjectTypeReference);
    void SetActionRequiresCompletedDistrictReference(const District* actionRequiresCompletedDistrictReference);
    void SetActionRequiresMissingBuildingTypeReference(const Building* actionRequiresMissingBuildingTypeReference);
    void SetActionRequiresOnOrAdjacentFeatureTypeReference(const Feature* actionRequiresOnOrAdjacentFeatureTypeReference);
    void SetEraReference(const Era* eraReference);
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference);
    void SetGreatWorkCollection(GreatWorkReferenceCollection&& greatWorkCollection);

    [[nodiscard]] const char* GetActionEffectTextOverride() const;
    [[nodiscard]] const char* GetActionNameTextOverride() const;
    [[nodiscard]] const char* GetActionRequiresCityGreatWorkObjectType() const;
    [[nodiscard]] const GreatWorkObjectType* GetActionRequiresCityGreatWorkObjectTypeReference() const;
    [[nodiscard]] const District* GetActionRequiresCompletedDistrictReference() const;
    [[nodiscard]] const char* GetActionRequiresCompletedDistrictType() const;
    [[nodiscard]] std::optional<std::int32_t> GetActionRequiresEnemyMilitaryUnitWithinXTiles() const;
    [[nodiscard]] std::optional<std::int32_t> GetActionRequiresGoldCost() const;
    [[nodiscard]] std::optional<std::int32_t> GetActionRequiresLandMilitaryUnitWithinXTiles() const;
    [[nodiscard]] const char* GetActionRequiresMilitaryUnitDomain() const;
    [[nodiscard]] const char* GetActionRequiresMissingBuildingType() const;
    [[nodiscard]] const Building* GetActionRequiresMissingBuildingTypeReference() const;
    [[nodiscard]] const char* GetActionRequiresNearbyUnitWithTagA() const;
    [[nodiscard]] const char* GetActionRequiresNearbyUnitWithTagB() const;
    [[nodiscard]] const char* GetActionRequiresOnOrAdjacentFeatureType() const;
    [[nodiscard]] const Feature* GetActionRequiresOnOrAdjacentFeatureTypeReference() const;
    [[nodiscard]] const char* GetActionRequiresUnitMilitaryFormation() const;
    [[nodiscard]] const Era* GetEraReference() const;
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const;
    [[nodiscard]] const char* GetGreatPersonIndividualType() const;
    [[nodiscard]] const DefinitionReferenceCollection<GreatWork>& GetGreatWorkCollection() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] bool IsActionRequiresAdjacentBarbarianUnit() const;
    [[nodiscard]] bool IsActionRequiresAdjacentMountain() const;
    [[nodiscard]] bool IsActionRequiresAdjacentOwnedTile() const;
    [[nodiscard]] bool IsActionRequiresCityStateTerritory() const;
    [[nodiscard]] bool IsActionRequiresEnemyTerritory() const;
    [[nodiscard]] bool IsActionRequiresIncompleteSpaceRaceProject() const;
    [[nodiscard]] bool IsActionRequiresIncompleteWonder() const;
    [[nodiscard]] bool IsActionRequiresNoMilitaryUnit() const;
    [[nodiscard]] bool IsActionRequiresNonHostileTerritory() const;
    [[nodiscard]] bool IsActionRequiresOnOrAdjacentNaturalWonder() const;
    [[nodiscard]] bool IsActionRequiresOwnedTile() const;
    [[nodiscard]] bool IsActionRequiresPlayerRelicSlot() const;
    [[nodiscard]] bool IsActionRequiresSuzerainTerritory() const;
    [[nodiscard]] bool IsActionRequiresUnitCanGainExperience() const;
    [[nodiscard]] bool IsActionRequiresUnownedTile() const;
    [[nodiscard]] bool IsActionRequiresVisibleLuxury() const;

    [[nodiscard]] std::int32_t GetActionCharges() const;
    [[nodiscard]] std::uint32_t GetActionRequiresMilitaryUnitDomainHash() const;
    [[nodiscard]] std::uint32_t GetActionRequiresUnitMilitaryFormationHash() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetGreatPersonIndividualTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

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
    GreatPersonIndividual();
    ~GreatPersonIndividual() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    [[nodiscard]] const char* GetTypeName() const;
    const char * GetGreatPersonClassType() const;
    const char * GetBirthNameTextOverride() const;
    const char * GetBirthEffectTextOverride() const;
};
}

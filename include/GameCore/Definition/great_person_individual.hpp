#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GreatPersonIndividual : public IProperties {
public:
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

};
}

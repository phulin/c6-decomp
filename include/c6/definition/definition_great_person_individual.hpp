#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividual
    // XP2 declaration 0x2237c20
    GreatPersonIndividual();
    // XP2 declaration 0x227cc60
    // XP2 declaration 0x227cd50
    virtual ~GreatPersonIndividual();  // virtual slot 0
    // No separate body
    GreatPersonIndividual(const GameCore::Definition::GreatPersonIndividual &);
    // No separate body
    GreatPersonIndividual(GameCore::Definition::GreatPersonIndividual &&);
    // No separate body
    GameCore::Definition::GreatPersonIndividual & operator=(const GameCore::Definition::GreatPersonIndividual &);
    // No separate body
    GameCore::Definition::GreatPersonIndividual & operator=(GameCore::Definition::GreatPersonIndividual &&);
    // XP2 declaration 0x228cce0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2237eb0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22d8020
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c730
    const char * GetTypeName() const;
    // XP2 declaration 0x2237ec0
    void SetActionCharges(int32 actionCharges);
    // No separate body
    uint32 GetActionEffectTextOverrideHash() const;
    // XP2 declaration 0x21fc5d0
    void SetActionEffectTextOverride(const char * actionEffectTextOverride);
    // No separate body
    bool IsActionEffectTileHighlighting() const;
    // XP2 declaration 0x2237ed0
    void SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting);
    // No separate body
    uint32 GetActionNameTextOverrideHash() const;
    // XP2 declaration 0x21fc650
    void SetActionNameTextOverride(const char * actionNameTextOverride);
    // XP2 declaration 0x2237ef0
    void SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit);
    // XP2 declaration 0x2237f10
    void SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain);
    // XP2 declaration 0x2237f30
    void SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile);
    // No separate body
    uint32 GetActionRequiresCityGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fc6d0
    void SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType);
    // XP2 declaration 0x2237f50
    void SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory);
    // No separate body
    uint32 GetActionRequiresCompletedDistrictTypeHash() const;
    // XP2 declaration 0x21fc750
    void SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType);
    // XP2 declaration 0x2237f70
    void SetActionRequiresEnemyMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresEnemyMilitaryUnitWithinXTiles);
    // XP2 declaration 0x2237f80
    void SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory);
    // XP2 declaration 0x2237fa0
    void SetActionRequiresGoldCost(const GameCore::Optional<int> & actionRequiresGoldCost);
    // XP2 declaration 0x2237fb0
    void SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject);
    // XP2 declaration 0x2237fd0
    void SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder);
    // XP2 declaration 0x2237ff0
    void SetActionRequiresLandMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresLandMilitaryUnitWithinXTiles);
    // XP2 declaration 0x21fc7d0
    void SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain);
    // No separate body
    uint32 GetActionRequiresMissingBuildingTypeHash() const;
    // XP2 declaration 0x21fc850
    void SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType);
    // XP2 declaration 0x21fc8d0
    void SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA);
    // XP2 declaration 0x21fc940
    void SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB);
    // XP2 declaration 0x2238000
    void SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit);
    // XP2 declaration 0x2238020
    void SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory);
    // No separate body
    uint32 GetActionRequiresOnOrAdjacentFeatureTypeHash() const;
    // XP2 declaration 0x21fc9b0
    void SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType);
    // XP2 declaration 0x2238040
    void SetIsActionRequiresOnOrAdjacentNaturalWonder(bool actionRequiresOnOrAdjacentNaturalWonder);
    // XP2 declaration 0x2238060
    void SetIsActionRequiresOwnedTile(bool actionRequiresOwnedTile);
    // XP2 declaration 0x2238080
    void SetIsActionRequiresPlayerRelicSlot(bool actionRequiresPlayerRelicSlot);
    // XP2 declaration 0x22380a0
    void SetIsActionRequiresSuzerainTerritory(bool actionRequiresSuzerainTerritory);
    // XP2 declaration 0x22380c0
    void SetIsActionRequiresUnitCanGainExperience(bool actionRequiresUnitCanGainExperience);
    // XP2 declaration 0x21fca30
    void SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation);
    // XP2 declaration 0x22380e0
    void SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile);
    // XP2 declaration 0x2238100
    void SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury);
    // XP2 declaration 0x2803540
    GameCore::Optional<int> GetAreaHighlightRadius() const;
    // XP2 declaration 0x2238120
    void SetAreaHighlightRadius(const GameCore::Optional<int> & areaHighlightRadius);
    // XP2 declaration 0x29d40e0
    const char * GetBirthEffectTextOverride() const;
    // No separate body
    uint32 GetBirthEffectTextOverrideHash() const;
    // XP2 declaration 0x21fcab0
    void SetBirthEffectTextOverride(const char * birthEffectTextOverride);
    // XP2 declaration 0x29d40b0
    const char * GetBirthNameTextOverride() const;
    // No separate body
    uint32 GetBirthNameTextOverrideHash() const;
    // XP2 declaration 0x21fcb30
    void SetBirthNameTextOverride(const char * birthNameTextOverride);
    // No separate body
    const char * GetEraType() const;
    // XP2 declaration 0x21fcbb0
    void SetEraType(const char * eraType);
    // No separate body
    const char * GetGender() const;
    // No separate body
    uint32 GetGenderHash() const;
    // XP2 declaration 0x21fcbd0
    void SetGender(const char * gender);
    // XP2 declaration 0x29074b0
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21fcc10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21fcc30
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x21fcc70
    void SetName(const char * name);
    // XP2 declaration 0x2295fa0
    void SetActionRequiresCityGreatWorkObjectTypeReference(const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
    // XP2 declaration 0x2295fd0
    void SetActionRequiresCompletedDistrictReference(const GameCore::Definition::District * actionRequiresCompletedDistrictReference);
    // XP2 declaration 0x2296000
    void SetActionRequiresMissingBuildingTypeReference(const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference);
    // XP2 declaration 0x2296030
    void SetActionRequiresOnOrAdjacentFeatureTypeReference(const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference);
    // XP2 declaration 0x2296060
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x2296090
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x2296380
    void SetGreatWorkCollection(GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
    // XP2 declaration 0x231c700
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_GenderHash;  // offset 0x18
    uint32 m_ActionEffectTextOverrideHash;  // offset 0x20
    uint32 m_ActionNameTextOverrideHash;  // offset 0x24
    uint32 m_ActionRequiresCityGreatWorkObjectTypeHash;  // offset 0x28
    uint32 m_ActionRequiresCompletedDistrictTypeHash;  // offset 0x2c
    uint32 m_ActionRequiresMissingBuildingTypeHash;  // offset 0x34
    uint32 m_ActionRequiresOnOrAdjacentFeatureTypeHash;  // offset 0x38
    uint32 m_BirthEffectTextOverrideHash;  // offset 0x40
    uint32 m_BirthNameTextOverrideHash;  // offset 0x44
    GameCore::Optional<int> m_AreaHighlightRadius;  // offset 0x64
    String::Basic m_EraType;  // offset 0x70
    String::Basic m_Gender;  // offset 0x78
    String::Basic m_GreatPersonClassType;  // offset 0x80
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_BirthEffectTextOverride;  // offset 0x138
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_BirthNameTextOverride;  // offset 0x148
    bool m_ActionEffectTileHighlighting : 1;  // offset 0x158
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCityGreatWorkObjectTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2295f90
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatWorkObjectType * actionRequiresCityGreatWorkObjectTypeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresCompletedDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295fb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295fc0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::District * actionRequiresCompletedDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresMissingBuildingTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295fe0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295ff0
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Building * actionRequiresMissingBuildingTypeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualActionRequiresOnOrAdjacentFeatureTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296010
    static const char * GetPropertySql();
    // XP2 declaration 0x2296020
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Feature * actionRequiresOnOrAdjacentFeatureTypeReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualCollectionBuilder
namespace GameCore::Definition {
class GreatPersonIndividualCollectionBuilder {
public:
    // XP2 declaration 0x21fcc90
    static GameCore::Definition::GreatPersonIndividual * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fd3b0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fd3c0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296040
    static const char * GetPropertySql();
    // XP2 declaration 0x2296050
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::Era * eraReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2296070
    static const char * GetPropertySql();
    // XP2 declaration 0x2296080
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder
namespace GameCore::Definition {
class GreatPersonIndividualGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::GreatPersonIndividualGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork> > {
public:
    // XP2 declaration 0x22960a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2296130
    static void AssignProperty(GameCore::Definition::GreatPersonIndividual * greatPersonIndividual, GameCore::Definition::GreatWorkReferenceCollection && greatWorkCollection);
};
}
#endif // XP2 scaffold

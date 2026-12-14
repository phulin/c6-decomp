#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatPersonIndividual : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fc5d0
    void SetActionEffectTextOverride(const char * actionEffectTextOverride);
    // XP2 declaration 0x21fc650
    void SetActionNameTextOverride(const char * actionNameTextOverride);
    // XP2 declaration 0x21fc6d0
    void SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType);
    // XP2 declaration 0x21fc750
    void SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType);
    // XP2 declaration 0x21fc7d0
    void SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain);
    // XP2 declaration 0x21fc850
    void SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType);
    // XP2 declaration 0x21fc8d0
    void SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA);
    // XP2 declaration 0x21fc940
    void SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB);
    // XP2 declaration 0x21fc9b0
    void SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType);
    // XP2 declaration 0x21fca30
    void SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation);
    // XP2 declaration 0x21fcab0
    void SetBirthEffectTextOverride(const char * birthEffectTextOverride);
    // XP2 declaration 0x21fcb30
    void SetBirthNameTextOverride(const char * birthNameTextOverride);
    // XP2 declaration 0x21fcbb0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x21fcbd0
    void SetGender(const char * gender);
    // XP2 declaration 0x21fcc10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21fcc30
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x21fcc70
    void SetName(const char * name);
    // XP2 declaration 0x2237c20
    GreatPersonIndividual();
    // XP2 declaration 0x2237eb0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2237ec0
    void SetActionCharges(int32_t actionCharges);
    // XP2 declaration 0x2237ed0
    void SetIsActionEffectTileHighlighting(bool actionEffectTileHighlighting);
    // XP2 declaration 0x2237ef0
    void SetIsActionRequiresAdjacentBarbarianUnit(bool actionRequiresAdjacentBarbarianUnit);
    // XP2 declaration 0x2237f10
    void SetIsActionRequiresAdjacentMountain(bool actionRequiresAdjacentMountain);
    // XP2 declaration 0x2237f30
    void SetIsActionRequiresAdjacentOwnedTile(bool actionRequiresAdjacentOwnedTile);
    // XP2 declaration 0x2237f50
    void SetIsActionRequiresCityStateTerritory(bool actionRequiresCityStateTerritory);
    // XP2 declaration 0x2237f70
    // DWARF: void SetActionRequiresEnemyMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresEnemyMilitaryUnitWithinXTiles);
    void SetActionRequiresEnemyMilitaryUnitWithinXTiles(const xp2::Type<"GameCore::Optional<int>"> & actionRequiresEnemyMilitaryUnitWithinXTiles);
    // XP2 declaration 0x2237f80
    void SetIsActionRequiresEnemyTerritory(bool actionRequiresEnemyTerritory);
    // XP2 declaration 0x2237fa0
    // DWARF: void SetActionRequiresGoldCost(const GameCore::Optional<int> & actionRequiresGoldCost);
    void SetActionRequiresGoldCost(const xp2::Type<"GameCore::Optional<int>"> & actionRequiresGoldCost);
    // XP2 declaration 0x2237fb0
    void SetIsActionRequiresIncompleteSpaceRaceProject(bool actionRequiresIncompleteSpaceRaceProject);
    // XP2 declaration 0x2237fd0
    void SetIsActionRequiresIncompleteWonder(bool actionRequiresIncompleteWonder);
    // XP2 declaration 0x2237ff0
    // DWARF: void SetActionRequiresLandMilitaryUnitWithinXTiles(const GameCore::Optional<int> & actionRequiresLandMilitaryUnitWithinXTiles);
    void SetActionRequiresLandMilitaryUnitWithinXTiles(const xp2::Type<"GameCore::Optional<int>"> & actionRequiresLandMilitaryUnitWithinXTiles);
    // XP2 declaration 0x2238000
    void SetIsActionRequiresNoMilitaryUnit(bool actionRequiresNoMilitaryUnit);
    // XP2 declaration 0x2238020
    void SetIsActionRequiresNonHostileTerritory(bool actionRequiresNonHostileTerritory);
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
    // XP2 declaration 0x22380e0
    void SetIsActionRequiresUnownedTile(bool actionRequiresUnownedTile);
    // XP2 declaration 0x2238100
    void SetIsActionRequiresVisibleLuxury(bool actionRequiresVisibleLuxury);
    // XP2 declaration 0x2238120
    // DWARF: void SetAreaHighlightRadius(const GameCore::Optional<int> & areaHighlightRadius);
    void SetAreaHighlightRadius(const xp2::Type<"GameCore::Optional<int>"> & areaHighlightRadius);
    // XP2 declaration 0x227cc60
    // XP2 declaration 0x227cd50
    virtual ~GreatPersonIndividual();
    // XP2 declaration 0x228cce0
    int32_t GetDatabaseRowId() const;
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
    // XP2 declaration 0x22d8020
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c700
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c730
    const char * GetTypeName() const;
    // XP2 declaration 0x2803540
    // DWARF: GameCore::Optional<int> GetAreaHighlightRadius() const;
    xp2::Type<"GameCore::Optional<int>"> GetAreaHighlightRadius() const;
    // XP2 declaration 0x29074b0
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x29d40b0
    const char * GetBirthNameTextOverride() const;
    // XP2 declaration 0x29d40e0
    const char * GetBirthEffectTextOverride() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GenderHash;  // 0x18
    uint32_t m_GreatPersonIndividualTypeHash;  // 0x1c
    uint32_t m_ActionEffectTextOverrideHash;  // 0x20
    uint32_t m_ActionNameTextOverrideHash;  // 0x24
    uint32_t m_ActionRequiresCityGreatWorkObjectTypeHash;  // 0x28
    uint32_t m_ActionRequiresCompletedDistrictTypeHash;  // 0x2c
    uint32_t m_ActionRequiresMilitaryUnitDomainHash;  // 0x30
    uint32_t m_ActionRequiresMissingBuildingTypeHash;  // 0x34
    uint32_t m_ActionRequiresOnOrAdjacentFeatureTypeHash;  // 0x38
    uint32_t m_ActionRequiresUnitMilitaryFormationHash;  // 0x3c
    uint32_t m_BirthEffectTextOverrideHash;  // 0x40
    uint32_t m_BirthNameTextOverrideHash;  // 0x44
    int32_t m_ActionCharges;  // 0x48
    xp2::Type<"GameCore::Optional<int>"> m_ActionRequiresEnemyMilitaryUnitWithinXTiles;  // 0x4c
    xp2::Type<"GameCore::Optional<int>"> m_ActionRequiresGoldCost;  // 0x54
    xp2::Type<"GameCore::Optional<int>"> m_ActionRequiresLandMilitaryUnitWithinXTiles;  // 0x5c
    xp2::Type<"GameCore::Optional<int>"> m_AreaHighlightRadius;  // 0x64
    String::Basic m_EraType;  // 0x70
    String::Basic m_Gender;  // 0x78
    String::Basic m_GreatPersonClassType;  // 0x80
    String::Basic m_GreatPersonIndividualType;  // 0x88
    String::Basic m_Name;  // 0x90
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionEffectTextOverride;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionNameTextOverride;  // 0xa8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresCityGreatWorkObjectType;  // 0xb8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresCompletedDistrictType;  // 0xc8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresMilitaryUnitDomain;  // 0xd8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresMissingBuildingType;  // 0xe8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresNearbyUnitWithTagA;  // 0xf8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresNearbyUnitWithTagB;  // 0x108
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresOnOrAdjacentFeatureType;  // 0x118
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ActionRequiresUnitMilitaryFormation;  // 0x128
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BirthEffectTextOverride;  // 0x138
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_BirthNameTextOverride;  // 0x148
    bool m_ActionEffectTileHighlighting;  // 0x158
    bool m_ActionRequiresAdjacentBarbarianUnit;  // 0x158
    bool m_ActionRequiresAdjacentMountain;  // 0x158
    bool m_ActionRequiresAdjacentOwnedTile;  // 0x158
    bool m_ActionRequiresCityStateTerritory;  // 0x158
    bool m_ActionRequiresEnemyTerritory;  // 0x158
    bool m_ActionRequiresIncompleteSpaceRaceProject;  // 0x158
    bool m_ActionRequiresIncompleteWonder;  // 0x158
    bool m_ActionRequiresNoMilitaryUnit;  // 0x159
    bool m_ActionRequiresNonHostileTerritory;  // 0x159
    bool m_ActionRequiresOnOrAdjacentNaturalWonder;  // 0x159
    bool m_ActionRequiresOwnedTile;  // 0x159
    bool m_ActionRequiresPlayerRelicSlot;  // 0x159
    bool m_ActionRequiresSuzerainTerritory;  // 0x159
    bool m_ActionRequiresUnitCanGainExperience;  // 0x159
    bool m_ActionRequiresUnownedTile;  // 0x159
    bool m_ActionRequiresVisibleLuxury;  // 0x15a
    const GameCore::Definition::GreatWorkObjectType * m_ActionRequiresCityGreatWorkObjectTypeReference;  // 0x160
    const GameCore::Definition::District * m_ActionRequiresCompletedDistrictReference;  // 0x168
    const GameCore::Definition::Building * m_ActionRequiresMissingBuildingTypeReference;  // 0x170
    const GameCore::Definition::Feature * m_ActionRequiresOnOrAdjacentFeatureTypeReference;  // 0x178
    const GameCore::Definition::Era * m_EraReference;  // 0x180
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;  // 0x188
    GameCore::Definition::GreatWorkReferenceCollection m_GreatWorkCollection;  // 0x190
};

} // namespace xp2::GameCore::Definition

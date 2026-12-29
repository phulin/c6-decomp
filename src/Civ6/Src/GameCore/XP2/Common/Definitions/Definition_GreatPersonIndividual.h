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

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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
    // XP2 declaration 0x227cc60
    // XP2 declaration 0x227cd50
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

} // namespace GameCore::Definition

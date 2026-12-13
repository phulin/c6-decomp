#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::BasePromotion
namespace GameCore::Player {
class BasePromotion {
public:
    // XP2 declaration 0x2ba8790
    AutoVariableString toString() const;
    GameCore::UnitTypes m_eUnit;  // offset 0x0
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x4
    int m_iCount;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::ProposedPromotion
namespace GameCore::Player {
class ProposedPromotion {
public:
    // XP2 declaration 0x2ba8730
    AutoVariableString toString() const;
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x0
    GameCore::IDType m_iUnitID;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::RandomPromotionSelection
namespace GameCore::Player {
class RandomPromotionSelection {
public:
    // XP2 declaration 0x2ba86d0
    AutoVariableString toString() const;
    GameCore::UnitPromotionTypes m_ePromotion;  // offset 0x0
    int m_iTimesSelected;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Units
namespace GameCore::Player {
class Units {
private:
    using UnitList = RecycledIDContainer<GameCore::Unit::Instance, 8, 16>;
    using UnitIDArray = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >;
public:
    // XP2 declaration 0x2ba52c0
    GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement);
    // XP2 declaration 0x2ba5720
    int GetNumUnitsOfPromotionClass(const char * promotionClass) const;
    // XP2 declaration 0x2421ea0
    void ChangeFreePass(GameCore::UnitTypes eBuildUnit);
    // XP2 declaration 0x2ba5890
    void RemoveFreePass(GameCore::UnitTypes eUnit);
    // No separate body
    void ChangeResourceDemandPerTurn(GameCore::ResourceTypes, int);
    // XP2 declaration 0x2ba5e90
    void AddEmbarkUnitPass(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5ec0
    void RemoveEmbarkUnitPass(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5fa0
    void SetBannedProductionYield(GameCore::YieldTypes eNewYield);
    // XP2 declaration 0x21d5f00
    int GetExtraBuildCharges(GameCore::UnitTypes eUnit) const;
    // No separate body
    int GetExtraSpreadCharges() const;
    // XP2 declaration 0x24282c0
    void ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange);
    // No separate body
    int GetEnableWallAttackWholeGame() const;
    // XP2 declaration 0x242ce60
    void ChangeEnableWallAttackWholeGame(int iNewValue);
    // No separate body
    bool IsLevied(GameCore::UnitTypes);
    // XP2 declaration 0x2036bb0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x2036bc0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator end() const;
    // XP2 declaration 0x1fe4da0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator begin();
    // XP2 declaration 0x1fe4db0
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator end();
    // No separate body
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator cbegin() const;
    // No separate body
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator cend() const;
    // XP2 declaration 0x2ba84f0
    AutoVariableString toString() const;
protected:
    FAutoArchiveClassContainer<GameCore::Player::Units> m_syncArchive;  // offset 0x0
    GameCore::ParentPtr<GameCore::Player::Instance> m_pkParent;  // offset 0x98
    GameCore::Player::Units::UnitList m_kUnits;  // offset 0xa0
    uint m_uiPeakUnits;  // offset 0xe8
    FAutoVariable<eastl::vector<GameCore::UnitTypes, eastl::allocator>, GameCore::Player::Units> m_kUnlimitedPromotionChoiceUnitTypes;  // offset 0xf0
    FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_unitBuildMap;  // offset 0x120
    FAutoVariable<bool, GameCore::Player::Units> m_bNoSettlingCities;  // offset 0x148
    FAutoVariable<bool, GameCore::Player::Units> m_bNoForeignHeal;  // offset 0x160
    FAutoVariable<bool, GameCore::Player::Units> m_bNoNeutralHeal;  // offset 0x178
    FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_bUnitBuildDisabled;  // offset 0x190
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aCurrentUnitCost;  // offset 0x1b8
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiCurrentUnitResourceCost;  // offset 0x1e0
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_axUnitProductionMultiplier;  // offset 0x208
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiExtraUnitCopy;  // offset 0x230
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiEnableWallAttackWholeGamePromotionClass;  // offset 0x258
    FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aUnitFreePass;  // offset 0x280
    FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aUnitEmbarkationPass;  // offset 0x2a8
    FAutoVariable<eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units> m_aiAddOnDistrictFounding;  // offset 0x2d0
    FAutoVariable<int, GameCore::Player::Units> m_iExtraBuildCharges;  // offset 0x308
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiExtraBuildCharges;  // offset 0x320
    FAutoVariable<int, GameCore::Player::Units> m_iExtraSpreadCharges;  // offset 0x348
    FAutoVariable<int, GameCore::Player::Units> m_iEmbarkedMovementModifier;  // offset 0x360
    FAutoVariable<int, GameCore::Player::Units> m_iUpgradeMilitaryFormationOnCityConquestCount;  // offset 0x378
    FAutoVariable<eastl::vector<GameCore::Player::RandomPromotionSelection, eastl::allocator>, GameCore::Player::Units> m_PromotionSelections;  // offset 0x390
    FAutoVariable<eastl::vector<GameCore::Player::ProposedPromotion, eastl::allocator>, GameCore::Player::Units> m_ProposedPromotions;  // offset 0x3c0
    FAutoVariable<eastl::vector<GameCore::Player::BasePromotion, eastl::allocator>, GameCore::Player::Units> m_BasePromotions;  // offset 0x3f0
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eLandCorpsUnlockCivic;  // offset 0x420
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eLandArmyUnlockCivic;  // offset 0x438
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eNavalCorpsUnlockCivic;  // offset 0x450
    FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eNavalArmyUnlockCivic;  // offset 0x468
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eLandCorpsUnlockTech;  // offset 0x480
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eLandArmyUnlockTech;  // offset 0x498
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eNavalCorpsUnlockTech;  // offset 0x4b0
    FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eNavalArmyUnlockTech;  // offset 0x4c8
    FAutoVariable<int, GameCore::Player::Units> m_iLandCorpsModifiedStrength;  // offset 0x4e0
    FAutoVariable<int, GameCore::Player::Units> m_iLandArmyModifiedStrength;  // offset 0x4f8
    FAutoVariable<int, GameCore::Player::Units> m_iNavalCorpsModifiedStrength;  // offset 0x510
    FAutoVariable<int, GameCore::Player::Units> m_iNavalArmyModifiedStrength;  // offset 0x528
    FAutoVariable<int, GameCore::Player::Units> m_iEnableWallAttackWholeGame;  // offset 0x540
    FAutoVariable<int, GameCore::Player::Units> m_iRockBandAlbumSalesModifier;  // offset 0x558
    FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> m_eBannedProductionYield;  // offset 0x570
    FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> m_eFavoredProductionYield;  // offset 0x588
    FAutoVariable<FixedPointT<8>, GameCore::Player::Units> m_xFavoredProductionModifier;  // offset 0x5a0
    FAutoVariable<FixedPointT<8>, GameCore::Player::Units> m_xUpgradeCostModifier;  // offset 0x5b8
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units> m_aiUnitFuelDemands;  // offset 0x5d0
};
}
#endif // XP2 scaffold

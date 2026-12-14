#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class Units {
public:
    // XP2 declaration 0x1fe4da0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator begin();
    xp2::Type<"RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator"> begin();
    // XP2 declaration 0x1fe4db0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator end();
    xp2::Type<"RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator"> end();
    // XP2 declaration 0x2036bb0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator begin() const;
    xp2::Type<"RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator"> begin() const;
    // XP2 declaration 0x2036bc0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator end() const;
    xp2::Type<"RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator"> end() const;
    // XP2 declaration 0x21d5f00
    int GetExtraBuildCharges(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2421ea0
    void ChangeFreePass(GameCore::UnitTypes eBuildUnit);
    // XP2 declaration 0x24282c0
    void ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange);
    // XP2 declaration 0x242ce60
    void ChangeEnableWallAttackWholeGame(int iNewValue);
    // XP2 declaration 0x2ba52c0
    // DWARF: GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement);
    GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, const xp2::Type<"GameCore::Unit::Placement::Parameters"> & kPlacement);
    // XP2 declaration 0x2ba5720
    int GetNumUnitsOfPromotionClass(const char * promotionClass) const;
    // XP2 declaration 0x2ba5890
    void RemoveFreePass(GameCore::UnitTypes eUnit);
    // XP2 declaration 0x2ba5fa0
    void SetBannedProductionYield(GameCore::YieldTypes eNewYield);
    // XP2 declaration 0x2ba84f0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Player::Units>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::ParentPtr<GameCore::Player::Instance>"> m_pkParent;  // 0x98
    xp2::Type<"GameCore::Player::Units::UnitList"> m_kUnits;  // 0xa0
    unsigned int m_uiPeakUnits;  // 0xe8
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::UnitTypes, eastl::allocator>, GameCore::Player::Units>"> m_kUnlimitedPromotionChoiceUnitTypes;  // 0xf0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_unitBuildMap;  // 0x120
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Units>"> m_bNoSettlingCities;  // 0x148
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Units>"> m_bNoForeignHeal;  // 0x160
    xp2::Type<"FAutoVariable<bool, GameCore::Player::Units>"> m_bNoNeutralHeal;  // 0x178
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_bUnitBuildDisabled;  // 0x190
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aCurrentUnitCost;  // 0x1b8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aiCurrentUnitResourceCost;  // 0x1e0
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_axUnitProductionMultiplier;  // 0x208
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aiExtraUnitCopy;  // 0x230
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aiEnableWallAttackWholeGamePromotionClass;  // 0x258
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aUnitFreePass;  // 0x280
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aUnitEmbarkationPass;  // 0x2a8
    xp2::Type<"FAutoVariable<eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units>"> m_aiAddOnDistrictFounding;  // 0x2d0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iExtraBuildCharges;  // 0x308
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aiExtraBuildCharges;  // 0x320
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iExtraSpreadCharges;  // 0x348
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iEmbarkedMovementModifier;  // 0x360
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iUpgradeMilitaryFormationOnCityConquestCount;  // 0x378
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::RandomPromotionSelection, eastl::allocator>, GameCore::Player::Units>"> m_PromotionSelections;  // 0x390
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::ProposedPromotion, eastl::allocator>, GameCore::Player::Units>"> m_ProposedPromotions;  // 0x3c0
    xp2::Type<"FAutoVariable<eastl::vector<GameCore::Player::BasePromotion, eastl::allocator>, GameCore::Player::Units>"> m_BasePromotions;  // 0x3f0
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units>"> m_eLandCorpsUnlockCivic;  // 0x420
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units>"> m_eLandArmyUnlockCivic;  // 0x438
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units>"> m_eNavalCorpsUnlockCivic;  // 0x450
    xp2::Type<"FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units>"> m_eNavalArmyUnlockCivic;  // 0x468
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::Player::Units>"> m_eLandCorpsUnlockTech;  // 0x480
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::Player::Units>"> m_eLandArmyUnlockTech;  // 0x498
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::Player::Units>"> m_eNavalCorpsUnlockTech;  // 0x4b0
    xp2::Type<"FAutoVariable<GameCore::TechTypes, GameCore::Player::Units>"> m_eNavalArmyUnlockTech;  // 0x4c8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iLandCorpsModifiedStrength;  // 0x4e0
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iLandArmyModifiedStrength;  // 0x4f8
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iNavalCorpsModifiedStrength;  // 0x510
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iNavalArmyModifiedStrength;  // 0x528
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iEnableWallAttackWholeGame;  // 0x540
    xp2::Type<"FAutoVariable<int, GameCore::Player::Units>"> m_iRockBandAlbumSalesModifier;  // 0x558
    xp2::Type<"FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units>"> m_eBannedProductionYield;  // 0x570
    xp2::Type<"FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units>"> m_eFavoredProductionYield;  // 0x588
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Units>"> m_xFavoredProductionModifier;  // 0x5a0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Player::Units>"> m_xUpgradeCostModifier;  // 0x5b8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Player::Units>"> m_aiUnitFuelDemands;  // 0x5d0
};

} // namespace xp2::GameCore::Player

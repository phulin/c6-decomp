#pragma once

#include <EASTL/vector.h>
#include <EASTL/hash_map.h>
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "GameCore/Player/BasePromotion.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/ParentPtr.hpp"
#include "RecycledIDContainer.hpp"
#include "XP2/Types.hpp"
#include <vector>

namespace GameCore::Player {

class Units {
public:
    using UnitList = RecycledIDContainer<GameCore::Unit::Instance, 8, 16>;

    // XP2 declaration 0x1fe4da0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator begin();
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator begin();
    // XP2 declaration 0x1fe4db0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator end();
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator end();
    // XP2 declaration 0x2036bb0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator begin() const;
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator begin() const;
    // XP2 declaration 0x2036bc0
    // DWARF: RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator end() const;
    RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator end() const;
    // XP2 declaration 0x21d5f00
    int GetExtraBuildCharges(GameCore::UnitTypes eUnit) const;
    // XP2 declaration 0x2ba52c0
    // DWARF: GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement);
    GameCore::Unit::Instance * Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement);
    // XP2 declaration 0x2ba84f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    ::FAutoArchiveClassContainer<GameCore::Player::Units> m_syncArchive{*this, "Player::Units"};  // 0x0
    GameCore::ParentPtr<GameCore::Player::Instance> m_pkParent;  // 0x98
    UnitList m_kUnits;  // 0xa0
    unsigned int m_uiPeakUnits;  // 0xe8
    ::FAutoVariable<eastl::vector<GameCore::UnitTypes>, GameCore::Player::Units> m_kUnlimitedPromotionChoiceUnitTypes;  // 0xf0
    FAutoVariable<std::vector<GameCore::UnitTypes>, GameCore::Player::Units> m_unitBuildMap;  // 0x120
    ::FAutoVariable<bool, GameCore::Player::Units> m_bNoSettlingCities;  // 0x148
    ::FAutoVariable<bool, GameCore::Player::Units> m_bNoForeignHeal;  // 0x160
    ::FAutoVariable<bool, GameCore::Player::Units> m_bNoNeutralHeal;  // 0x178
    FAutoVariable<eastl::vector<bool>, GameCore::Player::Units> m_bUnitBuildDisabled;  // 0x190
    FAutoVariable<std::vector<int>, GameCore::Player::Units> m_aCurrentUnitCost;  // 0x1b8
    FAutoVariable<std::vector<int>, GameCore::Player::Units> m_aiCurrentUnitResourceCost;  // 0x1e0
    FAutoVariable<std::vector<FixedPointT<8>>, GameCore::Player::Units> m_axUnitProductionMultiplier;  // 0x208
    FAutoVariable<std::vector<int>, GameCore::Player::Units> m_aiExtraUnitCopy;  // 0x230
    FAutoVariable<std::vector<int>, GameCore::Player::Units> m_aiEnableWallAttackWholeGamePromotionClass;  // 0x258
    FAutoVariable<std::vector<GameCore::UnitTypes>, GameCore::Player::Units> m_aUnitFreePass;  // 0x280
    FAutoVariable<std::vector<GameCore::UnitTypes>, GameCore::Player::Units> m_aUnitEmbarkationPass;  // 0x2a8
    ::FAutoVariable<eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int>>, GameCore::Player::Units> m_aiAddOnDistrictFounding;  // 0x2d0
    ::FAutoVariable<int, GameCore::Player::Units> m_iExtraBuildCharges;  // 0x308
    FAutoVariable<std::vector<int>, GameCore::Player::Units> m_aiExtraBuildCharges;  // 0x320
    ::FAutoVariable<int, GameCore::Player::Units> m_iExtraSpreadCharges;  // 0x348
    ::FAutoVariable<int, GameCore::Player::Units> m_iEmbarkedMovementModifier;  // 0x360
    ::FAutoVariable<int, GameCore::Player::Units> m_iUpgradeMilitaryFormationOnCityConquestCount;  // 0x378
    ::FAutoVariable<eastl::vector<GameCore::Player::RandomPromotionSelection>, GameCore::Player::Units> m_PromotionSelections;  // 0x390
    ::FAutoVariable<eastl::vector<GameCore::Player::ProposedPromotion>, GameCore::Player::Units> m_ProposedPromotions;  // 0x3c0
    ::FAutoVariable<eastl::vector<GameCore::Player::BasePromotion>, GameCore::Player::Units> m_BasePromotions;  // 0x3f0
    ::FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eLandCorpsUnlockCivic;  // 0x420
    ::FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eLandArmyUnlockCivic;  // 0x438
    ::FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eNavalCorpsUnlockCivic;  // 0x450
    ::FAutoVariable<GameCore::CivicTypes, GameCore::Player::Units> m_eNavalArmyUnlockCivic;  // 0x468
    ::FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eLandCorpsUnlockTech;  // 0x480
    ::FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eLandArmyUnlockTech;  // 0x498
    ::FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eNavalCorpsUnlockTech;  // 0x4b0
    ::FAutoVariable<GameCore::TechTypes, GameCore::Player::Units> m_eNavalArmyUnlockTech;  // 0x4c8
    ::FAutoVariable<int, GameCore::Player::Units> m_iLandCorpsModifiedStrength;  // 0x4e0
    ::FAutoVariable<int, GameCore::Player::Units> m_iLandArmyModifiedStrength;  // 0x4f8
    ::FAutoVariable<int, GameCore::Player::Units> m_iNavalCorpsModifiedStrength;  // 0x510
    ::FAutoVariable<int, GameCore::Player::Units> m_iNavalArmyModifiedStrength;  // 0x528
    ::FAutoVariable<int, GameCore::Player::Units> m_iEnableWallAttackWholeGame;  // 0x540
    ::FAutoVariable<int, GameCore::Player::Units> m_iRockBandAlbumSalesModifier;  // 0x558
    ::FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> m_eBannedProductionYield;  // 0x570
    ::FAutoVariable<GameCore::YieldTypes, GameCore::Player::Units> m_eFavoredProductionYield;  // 0x588
    ::FAutoVariable<::FixedPointT<8>, GameCore::Player::Units> m_xFavoredProductionModifier;  // 0x5a0
    ::FAutoVariable<::FixedPointT<8>, GameCore::Player::Units> m_xUpgradeCostModifier;  // 0x5b8
    FAutoVariable<std::vector<int>, GameCore::Player::Units> m_aiUnitFuelDemands;  // 0x5d0
};

} // namespace GameCore::Player

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Unit/CInstance.hpp"

namespace xp2::GameCore::Unit {

class Instance : public GameCore::Unit::CInstance {
public:
    // XP2 declaration 0x1fe4f00
    GameCore::IDType GetAiController() const;
    // XP2 declaration 0x213ca00
    const GameCore::AI::Planning::Instance * GetAiPlanner() const;
    // XP2 declaration 0x24227f0
    void ChangeEraStrengthModifier(int iDelta);
    // XP2 declaration 0x265ae30
    const GameCore::Unit::Hero & GetHero() const;
    // XP2 declaration 0x265ae50
    GameCore::Unit::Hero & EditHero();
    // XP2 declaration 0x265af30
    bool IsHero() const;
    // XP2 declaration 0x26d74f0
    void SetAiGoal(const GameCore::PlotCoord & goal);
    // XP2 declaration 0x26d75c0
    GameCore::PlotCoord GetAiGoal() const;
    // XP2 declaration 0x2805b90
    GameCore::PlayerTypes GetBarbarianTargetPlayer() const;
    // XP2 declaration 0x2c26a70
    virtual ~Instance();
    // XP2 declaration 0x2c26a90
    virtual bool IsKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2c26aa0
    virtual bool IsFinalKindOf(unsigned int uiType) const;
    // XP2 declaration 0x2c27370
    void SetImmobile(bool bValue);
    // XP2 declaration 0x2c283a0
    int GetFormationID() const;
    // XP2 declaration 0x2c28c90
    void ChangeDisasterCharges(int iChange);
    // XP2 declaration 0x2c28d20
    virtual const char * GetName() const;
    // XP2 declaration 0x2c28e00
    int GetNoDefensiveBonusCount() const;
    // XP2 declaration 0x2c29040
    void ChangeUpgradeDiscount(int iDiscount);
    // XP2 declaration 0x2c295b0
    int GetAbilityCount(GameCore::UnitAbilityTypes eAbility) const;
    // XP2 declaration 0x2c29880
    bool RestoreVisualState();
private:
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Unit::Instance>"> m_aiController;  // 0x2f8
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::Unit::Instance>"> m_aiGoal;  // 0x310
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bIsLevied;  // 0x328
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_aiAbilitiesPossessed;  // 0x340
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_abInvalidTerrainTypes;  // 0x368
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_abIgnoreTerrainTypes;  // 0x390
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_abIgnoreFeatureTypes;  // 0x3b8
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_aiBonusPointsPerKill;  // 0x3e0
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_aiBonusPointsPerKillStrength;  // 0x408
    xp2::Type<"FAutoVariable<Types::HashTable<unsigned char, 1, 0>, GameCore::Unit::Instance>"> m_aiBypassWallsPromotionClass;  // 0x430
    xp2::Type<"FAutoVariable<Types::HashTable<unsigned char, 1, 0>, GameCore::Unit::Instance>"> m_aiEnableWallAttackPromotionClass;  // 0x468
    xp2::Type<"FAutoVariable<GameCore::MilitaryFormationTypes, GameCore::Unit::Instance>"> m_eMilitaryFormation;  // 0x4a0
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iDamage;  // 0x4b8
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iFortifyTurns;  // 0x4d0
    xp2::Type<"FAutoVariable<FixedPointT<8>, GameCore::Unit::Instance>"> m_xMovesRemaining;  // 0x4e8
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iAttacksRemaining;  // 0x500
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iOperationTimer;  // 0x518
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iBuildCharges;  // 0x530
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iParkCharges;  // 0x548
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iActionCharges;  // 0x560
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iAirSlotModifier;  // 0x578
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Religion>"> m_bDominantConquer;  // 0x590
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iUpgradeDiscount;  // 0x5a8
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iDisasterCharges;  // 0x5c0
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iEraStrengthModifier;  // 0x5d8
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iBarbarianTribeIndex;  // 0x5f0
    xp2::Type<"FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::Instance>"> m_eBarbarianPlayerTarget;  // 0x608
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bAttackAfterMoving;  // 0x620
    xp2::Type<"FAutoVariable<int, GameCore::Unit::Instance>"> m_iMoveAfterAttacking;  // 0x638
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bIgnoreTerrainCost;  // 0x650
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bIgnoreZOC;  // 0x668
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bExertZOC;  // 0x680
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bCanSeeThroughFeatures;  // 0x698
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bCanSeeThroughTerrain;  // 0x6b0
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bNeedsMovementCompletion;  // 0x6c8
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bEligibleToHeal;  // 0x6e0
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bHasHiddenVisibility;  // 0x6f8
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bHiddenVisibilityForfeited;  // 0x710
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bNeedsAttention;  // 0x728
    xp2::Type<"FAutoVariable<bool, GameCore::Unit::Instance>"> m_bIgnoreResourceMaintenance;  // 0x740
    xp2::Type<"FAutoVariable<GameCore::Unit::HealthModifiers, GameCore::Unit::Instance>"> m_kHealthModifiers;  // 0x758
    xp2::Type<"FAutoVariable<GameCore::Unit::HealthReligionModifiers, GameCore::Unit::Instance>"> m_kHealthReligionModifiers;  // 0x778
    xp2::Type<"FAutoVariable<GameCore::Unit::CombatModifiers, GameCore::Unit::Instance>"> m_kCombatModifers;  // 0x798
    xp2::Type<"FAutoVariable<GameCore::Unit::MovementModifiers, GameCore::Unit::Instance>"> m_kMovementModifiers;  // 0x830
    xp2::Type<"FAutoVariable<GameCore::Unit::SightModifiers, GameCore::Unit::Instance>"> m_kSightModifiers;  // 0x860
    xp2::Type<"FAutoVariable<GameCore::Unit::AttackRangeModifiers, GameCore::Unit::Instance>"> m_kAttackRangeModifiers;  // 0x878
    xp2::Type<"FAutoVariable<GameCore::Unit::Archaeology, GameCore::Unit::Instance>"> m_kArchaeology;  // 0x890
    xp2::Type<"FAutoVariable<GameCore::Unit::Espionage, GameCore::Unit::Instance>"> m_kEspionage;  // 0x8d0
    xp2::Type<"FAutoVariable<GameCore::Unit::Experience, GameCore::Unit::Instance>"> m_kExperience;  // 0x968
    xp2::Type<"FAutoVariable<GameCore::Unit::GreatPerson, GameCore::Unit::Instance>"> m_kGreatPerson;  // 0x9c8
    xp2::Type<"FAutoVariable<GameCore::Unit::Religion, GameCore::Unit::Instance>"> m_kReligion;  // 0x9f0
    xp2::Type<"FAutoVariable<GameCore::Unit::RockBand, GameCore::Unit::Instance>"> m_kRockBand;  // 0xa60
    xp2::Type<"FAutoVariable<GameCore::Unit::Trade, GameCore::Unit::Instance>"> m_kTrade;  // 0xb40
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Unit::Sight::PlotEntry, Types::LinearAlloc::Default<1, 0> >, GameCore::Unit::Instance>"> m_kSightPlots;  // 0xb80
    xp2::Type<"FAutoVariable<unsigned int, GameCore::Unit::Instance>"> m_formationID;  // 0xba8
    GameCore::Formation::Instance * m_pkFormation;  // 0xbc0
    GameCore::AI::Planning::Instance * m_aiPlanner;  // 0xbc8
    xp2::Type<"FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>, &GameCore::Definitions::GetUnitOperationDefinitions, void>, GameCore::Unit::Instance>"> m_kOperationsDisabled;  // 0xbd0
    xp2::Type<"FAutoVariable<GameCore::Unit::Operations::OperationQueue, GameCore::Unit::Instance>"> m_kOperations;  // 0xc00
    xp2::Type<"FAutoVariable<GameCore::Unit::Hero, GameCore::Unit::Instance>"> m_kHero;  // 0xcd8
    GameEffects::ModifierObjectReference m_ModifierObject;  // 0xd00
};

} // namespace xp2::GameCore::Unit

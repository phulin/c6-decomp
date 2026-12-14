#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit::Reflection {

class Variants1 {
public:
    // XP2 declaration 0x27f45f0
    ~Variants1();
    // XP2 declaration 0x27ffdf0
    Variants1();
    // XP2 declaration 0x2800190
    Variants1(GameCore::Unit::Reflection::Variants1 &&);
    // XP2 declaration 0x2800890
    Variants1(const GameCore::Unit::Reflection::Variants1 &);
    // XP2 declaration 0x2805ad0
    GameCore::Unit::Reflection::Variants1 & operator=(const GameCore::Unit::Reflection::Variants1 &);
private:
    GameCore::PlotCoord m_kLocation;  // 0x0
    GameCore::DirectionTypes m_eFacingDirection;  // 0x8
    GameCore::PlayerTypes m_eOwner;  // 0xc
    String::Basic m_szName;  // 0x10
    GameCore::UnitAutomateTypes m_eAutomation;  // 0x18
    GameCore::UnitActivityTypes m_eActivity;  // 0x1c
    GameCore::MilitaryFormationTypes m_eMilitaryFormation;  // 0x20
    GameCore::DomainTypes m_eDomain;  // 0x24
    GameCore::FormationClassTypes m_eFormationClass;  // 0x28
    int m_iDamage;  // 0x2c
    int m_iMaxDamage;  // 0x30
    int m_iCombat;  // 0x34
    int m_iRangedCombat;  // 0x38
    int m_iBombardCombat;  // 0x3c
    int m_iAntiAirCombat;  // 0x40
    int m_iRange;  // 0x44
    int m_iFortifyTurns;  // 0x48
    int m_iMaxMoves;  // 0x4c
    GameCore::FixedPoint m_xMovesRemaining;  // 0x50
    GameCore::FixedPoint m_xMovementMovesRemaining;  // 0x54
    GameCore::FixedPoint m_xFormationMovesRemaining;  // 0x58
    int m_iFormationMaxMoves;  // 0x5c
    int m_iAttacksRemaining;  // 0x60
    int m_iBuildCharges;  // 0x64
    int m_iDisasterCharges;  // 0x68
    int m_iParkCharges;  // 0x6c
    int m_iAirSlotModifier;  // 0x70
    int m_iSpreadCharges;  // 0x74
    int m_iReligiousHealCharges;  // 0x78
    int m_iActionCharges;  // 0x7c
    int m_iReligiousStrength;  // 0x80
    GameCore::ReligionTypes m_eReligionType;  // 0x84
    int m_iUnitsInFormation;  // 0x88
    int m_iUpgradeCost;  // 0x8c
    int m_iUpgradeResourceCost;  // 0x90
    GameCore::ResourceTypes m_eUpgradeResourceType;  // 0x94
    int m_iGreatWorkIndex;  // 0x98
    xp2::Type<"GameCore::Player::ComponentID::IDType"> m_idArchaeologyHomeCity;  // 0x9c
    GameCore::UnitOperationTypes m_eSpyOperation;  // 0xa0
    int m_iSpyOperationEndTurn;  // 0xa4
    int m_iAirSlots;  // 0xa8
    GameCore::PlayerTypes m_eBarbarianTargetPlayer;  // 0xac
    GameCore::HeroClassTypes m_eHeroClass;  // 0xb0
    bool m_bCannotAttack;  // 0xb4
    bool m_bEmbarked;  // 0xb4
    bool m_bDelayedDeath;  // 0xb4
    bool m_bImmobile;  // 0xb4
    bool m_bIsReadyToAutomate;  // 0xb4
    bool m_bIsReadyToSelect;  // 0xb4
    bool m_bIsReadyToMove;  // 0xb4
    bool m_bHasPendingOperations;  // 0xb4
    bool m_bHasMovedIntoZOC;  // 0xb5
    bool m_bHasHiddenVisibility;  // 0xb5
    bool m_bIgnoresZOC;  // 0xb5
};

} // namespace xp2::GameCore::Unit::Reflection

#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::Reflection::Constants1
namespace GameCore::Unit::Reflection {
struct Constants1 {
public:
    uint m_id;  // offset 0x0
    GameCore::UnitTypes m_eTypeIndex;  // offset 0x4
    GameCore::PlayerTypes m_eOriginalOwner;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Reflection::Variants1
namespace GameCore::Unit::Reflection {
struct Variants1 {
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
    GameCore::PlotCoord m_kLocation;  // offset 0x0
    GameCore::DirectionTypes m_eFacingDirection;  // offset 0x8
    GameCore::PlayerTypes m_eOwner;  // offset 0xc
    String::Basic m_szName;  // offset 0x10
    GameCore::UnitAutomateTypes m_eAutomation;  // offset 0x18
    GameCore::UnitActivityTypes m_eActivity;  // offset 0x1c
    GameCore::MilitaryFormationTypes m_eMilitaryFormation;  // offset 0x20
    GameCore::DomainTypes m_eDomain;  // offset 0x24
    GameCore::FormationClassTypes m_eFormationClass;  // offset 0x28
    int m_iDamage;  // offset 0x2c
    int m_iMaxDamage;  // offset 0x30
    int m_iCombat;  // offset 0x34
    int m_iRangedCombat;  // offset 0x38
    int m_iBombardCombat;  // offset 0x3c
    int m_iAntiAirCombat;  // offset 0x40
    int m_iRange;  // offset 0x44
    int m_iFortifyTurns;  // offset 0x48
    int m_iMaxMoves;  // offset 0x4c
    GameCore::FixedPoint m_xMovesRemaining;  // offset 0x50
    GameCore::FixedPoint m_xMovementMovesRemaining;  // offset 0x54
    GameCore::FixedPoint m_xFormationMovesRemaining;  // offset 0x58
    int m_iFormationMaxMoves;  // offset 0x5c
    int m_iAttacksRemaining;  // offset 0x60
    int m_iBuildCharges;  // offset 0x64
    int m_iDisasterCharges;  // offset 0x68
    int m_iParkCharges;  // offset 0x6c
    int m_iAirSlotModifier;  // offset 0x70
    int m_iSpreadCharges;  // offset 0x74
    int m_iReligiousHealCharges;  // offset 0x78
    int m_iActionCharges;  // offset 0x7c
    int m_iReligiousStrength;  // offset 0x80
    GameCore::ReligionTypes m_eReligionType;  // offset 0x84
    int m_iUnitsInFormation;  // offset 0x88
    int m_iUpgradeCost;  // offset 0x8c
    int m_iUpgradeResourceCost;  // offset 0x90
    GameCore::ResourceTypes m_eUpgradeResourceType;  // offset 0x94
    int m_iGreatWorkIndex;  // offset 0x98
    GameCore::Player::ComponentID::IDType m_idArchaeologyHomeCity;  // offset 0x9c
    GameCore::UnitOperationTypes m_eSpyOperation;  // offset 0xa0
    int m_iSpyOperationEndTurn;  // offset 0xa4
    int m_iAirSlots;  // offset 0xa8
    GameCore::PlayerTypes m_eBarbarianTargetPlayer;  // offset 0xac
    GameCore::HeroClassTypes m_eHeroClass;  // offset 0xb0
    bool m_bCannotAttack : 1;  // offset 0xb4
    bool m_bEmbarked : 1;  // offset 0xb4
    bool m_bDelayedDeath : 1;  // offset 0xb4
    bool m_bImmobile : 1;  // offset 0xb4
    bool m_bIsReadyToAutomate : 1;  // offset 0xb4
    bool m_bIsReadyToSelect : 1;  // offset 0xb4
    bool m_bIsReadyToMove : 1;  // offset 0xb4
    bool m_bHasPendingOperations : 1;  // offset 0xb4
    bool m_bHasMovedIntoZOC : 1;  // offset 0xb5
    bool m_bHasHiddenVisibility : 1;  // offset 0xb5
    bool m_bIgnoresZOC : 1;  // offset 0xb5
    // No separate body
    bool operator==(const GameCore::Unit::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold

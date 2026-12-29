#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Unit::Reflection {

struct Constants1 {
    uint m_id;
    GameCore::UnitTypes m_eTypeIndex;
    GameCore::PlayerTypes m_eOriginalOwner;
};

} // namespace GameCore::Unit::Reflection

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Unit::Reflection {

struct Variants1 {
    GameCore::PlotCoord m_kLocation;
    GameCore::DirectionTypes m_eFacingDirection;
    GameCore::PlayerTypes m_eOwner;
    ::String::Basic m_szName;
    GameCore::UnitAutomateTypes m_eAutomation;
    GameCore::UnitActivityTypes m_eActivity;
    GameCore::MilitaryFormationTypes m_eMilitaryFormation;
    GameCore::DomainTypes m_eDomain;
    GameCore::FormationClassTypes m_eFormationClass;
    int m_iDamage;
    int m_iMaxDamage;
    int m_iCombat;
    int m_iRangedCombat;
    int m_iBombardCombat;
    int m_iAntiAirCombat;
    int m_iRange;
    int m_iFortifyTurns;
    int m_iMaxMoves;
    GameCore::FixedPoint m_xMovesRemaining;
    GameCore::FixedPoint m_xMovementMovesRemaining;
    GameCore::FixedPoint m_xFormationMovesRemaining;
    int m_iFormationMaxMoves;
    int m_iAttacksRemaining;
    int m_iBuildCharges;
    int m_iDisasterCharges;
    int m_iParkCharges;
    int m_iAirSlotModifier;
    int m_iSpreadCharges;
    int m_iReligiousHealCharges;
    int m_iActionCharges;
    int m_iReligiousStrength;
    GameCore::ReligionTypes m_eReligionType;
    int m_iUnitsInFormation;
    int m_iUpgradeCost;
    int m_iUpgradeResourceCost;
    GameCore::ResourceTypes m_eUpgradeResourceType;
    int m_iGreatWorkIndex;
    GameCore::Player::ComponentID::IDType m_idArchaeologyHomeCity;
    GameCore::UnitOperationTypes m_eSpyOperation;
    int m_iSpyOperationEndTurn;
    int m_iAirSlots;
    GameCore::PlayerTypes m_eBarbarianTargetPlayer;
    GameCore::HeroClassTypes m_eHeroClass;
    bool m_bCannotAttack : 1;
    bool m_bEmbarked : 1;
    bool m_bDelayedDeath : 1;
    bool m_bImmobile : 1;
    bool m_bIsReadyToAutomate : 1;
    bool m_bIsReadyToSelect : 1;
    bool m_bIsReadyToMove : 1;
    bool m_bHasPendingOperations : 1;
    bool m_bHasMovedIntoZOC : 1;
    bool m_bHasHiddenVisibility : 1;
    bool m_bIgnoresZOC : 1;
    bool operator==(const GameCore::Unit::Reflection::Variants1 &) const;
};

} // namespace GameCore::Unit::Reflection

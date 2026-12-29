#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.parts/PlotEntry.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.hpp"

#include <cassert>

int main() {
    using namespace GameCore::Unit;
    HealthModifiers health;
    health.Reset();
    health.ChangeUniversalHealing(4);
    health.ChangeEnemyTerritoryHeal(-5);
    health.ChangeFriendlyTerritoryHeal(1);
    health.ChangeNeutralTerritoryHeal(2);
    assert(health.GetExtraFriendlyHeal() == 5);
    assert(health.GetExtraEnemyHeal() == -1);
    assert(health.GetExtraNeutralHeal() == 6);
    health.Reset();
    assert(health.GetExtraFriendlyHeal() == 0);
    assert(!health.m_bCanHealAfterAction);

    HealthReligionModifiers religion;
    religion.Reset();
    religion.ChangeUniversalHealingReligion(3);
    religion.ChangeEnemyTerritoryHealReligion(-1);
    religion.ChangeNeutralTerritoryHealReligion(2);
    religion.ChangeFriendlyTerritoryHealReligion(-4);
    assert(religion.GetExtraEnemyHealReligion() == 2);
    assert(religion.GetExtraNeutralHealReligion() == 5);
    assert(religion.GetExtraFriendlyHealReligion() == -1);

    MovementModifiers movement{};
    movement.ChangeExtraMoves(-2);
    movement.ChangeClearTerrainStartMovement(2);
    movement.ChangeFriendlyTerritoryStartMovement(3);
    movement.ChangeEnemyTerritoryStartMovement(4);
    assert(movement.GetExtraMoves() == -2);
    assert(movement.GetClearTerrainStartMovement() == 2);
    assert(movement.GetFriendlyTerritoryStartMovement() == 3);
    assert(movement.GetEnemyTerritoryStartMovement() == 4);
    movement.ChangeClearTerrainStartMovement(-3);
    movement.ChangeFriendlyTerritoryStartMovement(-5);
    movement.ChangeEnemyTerritoryStartMovement(-8);
    assert(!movement.GetClearTerrainStartMovement());
    assert(!movement.GetFriendlyTerritoryStartMovement());
    assert(!movement.GetEnemyTerritoryStartMovement());
    movement.SetJumpRange(-1);
    movement.SetCanParadrop(true);
    assert(movement.CanParadrop() && movement.GetJumpRange() == -1);

    SightModifiers sight;
    sight.SetSightRange(4);
    sight.SetSeeHiddenType(GameCore::HiddenVisibilityTypes::HIDDEN_VISIBILITY_1);
    assert(sight.GetSeeHiddenType() == GameCore::HiddenVisibilityTypes::HIDDEN_VISIBILITY_1);
    assert(Sight::Manager::GetSightPlotBufferSize(sight.GetSightRange()) == 61);
    sight.Reset();
    assert(sight.GetSeeHiddenType() == GameCore::HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY);
    assert(Sight::Manager::GetSightPlotBufferSize(sight.GetSightRange()) == 1);
    Sight::PlotEntry plot(13, 2);
    assert(plot.m_uiIndex == 13 && plot.m_iRing == 2);
    assert(Movement::PlotEntry(7).plotIndex == 7);

    AttackRangeModifiers attack;
    attack.Reset();
    attack.ChangeAttackRange(-2);
    assert(attack.m_iAttackRange == -2);
    CombatModifiers combat;
    combat.Reset();
    assert(combat.m_eCapturedCombatUnitType == GameCore::UnitTypes::NO_UNIT);
    assert(combat.m_iBonusAttacks == 0 && !combat.m_bFightWhileEmbarked);
    combat.ChangeRaidBonus(7);
    combat.ChangeRaidBonus(-3);
    combat.ChangeBombardStrengthModifier(-5);
    assert(combat.GetRaidBonus() == 4);
    assert(combat.GetBombardStrengthModifier() == -5);
    combat.SetBypassWalls(true);
    assert(combat.IsBypassWalls());
    assert(!combat.IsEnableWallAttack());
    combat.SetBypassWalls(false);
    combat.SetEnableWallAttack(true);
    assert(!combat.IsBypassWalls());
    assert(combat.IsEnableWallAttack());
    combat.Reset();
    assert(!combat.IsEnableWallAttack());
    assert(combat.GetRaidBonus() == 0);
    assert(combat.GetBombardStrengthModifier() == 0);
}

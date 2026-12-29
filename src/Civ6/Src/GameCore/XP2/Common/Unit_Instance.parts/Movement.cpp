#include <climits>

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "au/GameCore/Unit/Movement.cpp.h"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c277f0
bool Instance::ChangeMovesRemaining(GameCore::FixedPoint xDelta) {
    GameCore::FixedPoint xNewMovesRemaining = m_xMovesRemaining.get() + xDelta;
    if (xNewMovesRemaining < GameCore::FixedPoint(0)) xNewMovesRemaining = 0;
    if (m_xMovesRemaining != xNewMovesRemaining) {
        m_xMovesRemaining = xNewMovesRemaining;
        Reporting::Event::Send(0xc50d66d6u, GetComponentID(), m_xMovesRemaining.get());
        if (m_xMovesRemaining.get() == GameCore::FixedPoint(0)) {
            Reporting::Event::Send(0xe992f3cdu, GetComponentID());
        }
        if (EditFormation()) EditFormation()->SyncMovesRemaining();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27990
int Instance::GetBaseMoves(GameCore::DomainTypes eMovementDomain) const {
    const GameCore::Definition::Unit* const pkDefinition = GetDefinition();
    if (pkDefinition) {
        const DomainTypes eUnitsBaseDomain = GetDomain();
        if ((eMovementDomain == DomainTypes::DOMAIN_SEA && CanEmbark()) ||
            (eMovementDomain == DomainTypes::NO_DOMAIN && eUnitsBaseDomain != DomainTypes::DOMAIN_AIR && IsEmbarked())) {
            if (GetCombatModifiers().CanFightWhileEmbarked()) return pkDefinition->GetBaseMoves();
            const int iEmbarkedMovement = Context::Globals::GetParameters()->MOVEMENT_WHILE_EMBARKED_BASE();
            const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
            return iEmbarkedMovement + kPlayer.GetUnits().GetEmbarkedMovementModifier();
        }
        if (eMovementDomain == eUnitsBaseDomain || eMovementDomain == DomainTypes::NO_DOMAIN)
            return pkDefinition->GetBaseMoves();
        if (eUnitsBaseDomain == DomainTypes::DOMAIN_HOVER || eUnitsBaseDomain == DomainTypes::DOMAIN_AIR)
            return pkDefinition->GetBaseMoves();
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2c27f20
bool Instance::GetCanAttackAfterMoving() const {
    if (!m_bAttackAfterMoving.get()) {
        const GameCore::Definition::Unit* pUnitDef = GetDefinition();
        if (pUnitDef && GetMaxMoves() > pUnitDef->GetBaseMoves()) return true;
    }
    return m_bAttackAfterMoving.get();
}

// Linux XP2 RVA 0x2c28020
bool Instance::IsReadyToMove() const {
    if (!IsFormationMemberReadyToMove(this)) return false;
    if (GetFormationUnitCount() < 2) return true;
    const GameCore::Formation::Instance* pkFormation = GetFormation();
    const GameCore::Player::Units& pkUnits = Context::Globals::GetPlayer(pkFormation->GetOwner()).GetUnits();
    for (uint i = 0; i < pkFormation->GetUnitCount(); ++i) {
        const uint formationID = pkFormation->GetUnitID(i);
        if (formationID == GetID()) continue;
        GameCore::Unit::Instance* formationUnit = pkUnits.Find(formationID);
        if (formationUnit && !IsFormationMemberReadyToMove(formationUnit)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c28200
bool Instance::HasAdjacentMove() const {
    const GameCore::FixedPoint xMovesRemaining = GetMovesRemaining();
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Instance* map = Context::Globals::GetMap();
        const auto* pkAdjacentPlot = map->GetAdjacentPlot(GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        // Allow attacks, but require the requested plot itself to be valid.
        if (pkAdjacentPlot && pkAdjacentPlot->GetLocation().IsValid() &&
            Placement::IsValidLocation(this, pkAdjacentPlot->GetLocation(), 1u, nullptr, INT_MAX, {}) == 1) {
            if (!HasMoved() || pkAdjacentPlot->GetMovementCost() <= xMovesRemaining.AsInt()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c28a70
void Instance::SetEmbarked(bool bValue) {
    if (bValue == m_bEmbarked.get()) return;
    m_bEmbarked = bValue;
    Reporting::Event::Send(0x84c1fdd6u, GetComponentID(), m_bEmbarked.get());
}

} // namespace GameCore::Unit

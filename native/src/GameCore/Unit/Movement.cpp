#include <climits>

#include "FixedPointT.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/UnitID.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c277f0
bool Instance::ChangeMovesRemaining(GameCore::FixedPoint xDelta) {
    GameCore::FixedPoint xNewMovesRemaining = m_xMovesRemaining.get() + xDelta;
    if (xNewMovesRemaining < GameCore::FixedPoint(0)) xNewMovesRemaining = 0;
    if (m_xMovesRemaining != xNewMovesRemaining) {
        m_xMovesRemaining = xNewMovesRemaining;
        Reporting::Event::Send(Reporting::Event::Type(0xc50d66d6u), GetComponentID(), m_xMovesRemaining.get());
        if (m_xMovesRemaining.get() == GameCore::FixedPoint(0)) {
            Reporting::Event::Send(Reporting::Event::Type(0xe992f3cdu), GetComponentID());
        }
        if (EditFormation()) EditFormation()->SyncMovesRemaining();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c27990
int Instance::GetBaseMoves(GameCore::DomainTypes eMovementDomain) const {
    const GameCore::Definition::Unit* const pkDefinition = GetDefinition();
    if (!pkDefinition) return 0;
    const DomainTypes eUnitsBaseDomain = GetDomain();
    if ((eMovementDomain == DomainTypes::DOMAIN_SEA && CanEmbark()) ||
        (eMovementDomain == DomainTypes::NO_DOMAIN && eUnitsBaseDomain != DomainTypes::DOMAIN_AIR && IsEmbarked())) {
        if (GetCombatModifiers().CanFightWhileEmbarked()) return pkDefinition->GetBaseMoves();
        const int iEmbarkedMovement = Context::Globals::GetParameters()->MOVEMENT_WHILE_EMBARKED_BASE();
        const auto& kPlayer = Context::Globals::GetPlayer(GetOwner());
        return iEmbarkedMovement + kPlayer.GetUnits().GetEmbarkedMovementModifier();
    }
    if (eUnitsBaseDomain == eMovementDomain || eMovementDomain == DomainTypes::NO_DOMAIN)
        return pkDefinition->GetBaseMoves();
    if (eUnitsBaseDomain == DomainTypes::DOMAIN_HOVER || eUnitsBaseDomain == DomainTypes::DOMAIN_AIR)
        return pkDefinition->GetBaseMoves();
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

// Linux XP2 RVA 0x2c28180
bool Instance::IsFormationMemberReadyToMove(const GameCore::Unit::Instance* compUnit) const {
    if (compUnit) {
        if (compUnit->IsDelayedDeath() || !compUnit->CanMove() || compUnit->HasPendingOperations() ||
            compUnit->GetActivityType() != UnitActivityTypes::ACTIVITY_AWAKE ||
            compUnit->GetAutomateType() != UnitAutomateTypes::NO_AUTOMATE || compUnit->IsBusy())
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c28200
bool Instance::HasAdjacentMove() const {
    const GameCore::FixedPoint xMovesRemaining = GetMovesRemaining();
    for (int i = 0; i < 6; ++i) {
        const GameCore::Map::Instance* map = Context::Globals::GetMap();
        const auto* pkAdjacentPlot = map->GetAdjacentPlot(GetLocation(), static_cast<GameCore::DirectionTypes>(i));
        if (pkAdjacentPlot && pkAdjacentPlot->GetLocation().IsValid() &&
            Placement::IsValidLocation(this, pkAdjacentPlot->GetLocation(), Placement::VALIDATE_ALLOW_ATTACK,
                                       nullptr, INT_MAX, {}) == Placement::VALID_LOCATION) {
            if (!HasMoved() || pkAdjacentPlot->GetMovementCost() <= xMovesRemaining.AsInt()) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c28a70
void Instance::SetEmbarked(bool bValue) {
    if (bValue == m_bEmbarked.get()) return;
    m_bEmbarked = bValue;
    Reporting::Event::Send(Reporting::Event::Type(0x84c1fdd6u), GetComponentID(), m_bEmbarked.get());
}

} // namespace GameCore::Unit

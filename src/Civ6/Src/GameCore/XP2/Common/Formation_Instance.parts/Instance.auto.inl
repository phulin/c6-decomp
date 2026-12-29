#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
namespace GameCore::Formation {
inline GameCore::IDType Instance::GetID() const { return m_id.get(); }
}
namespace GameCore::Formation {
inline GameCore::FixedPoint Instance::GetMovesRemaining() const { return m_xMovesRemaining.get(); }
}
namespace GameCore::Formation {
inline int Instance::GetBarbarianTribeIndex() const {
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pCurrentUnit = m_pPlayer->GetUnits().Find(*it);
        if (pCurrentUnit->IsBarbarian()) return pCurrentUnit->GetBarbarianTribeIndex();
    }
    return -1;
}
}
namespace GameCore::Formation {
inline void Instance::SetEvaluatingOperation(bool bState) { m_bEvaluatingOperation = bState; }
}
namespace GameCore::Formation {
inline FAutoArchive & Instance::GetAutoArchive() { return m_syncArchive; }
}
inline const GameCore::PlotCoord & GameCore::Formation::Instance::GetLocation() const { return m_kLocation.get(); }
inline GameCore::PlayerTypes GameCore::Formation::Instance::GetOwner() const { return m_eOwner.get(); }
inline bool GameCore::Formation::Instance::CanEmbark() const { return m_bCanEmbark.get(); }
inline bool GameCore::Formation::Instance::CanCapture() const { return m_bCanCapture.get(); }
inline bool GameCore::Formation::Instance::IsEmbarked() const { return m_bIsEmbarked.get(); }
inline bool GameCore::Formation::Instance::CanAttack() const { return m_bCanAttack.get(); }
inline bool GameCore::Formation::Instance::HasMoved() const { return m_bHasMoved.get(); }
inline bool GameCore::Formation::Instance::HasMovedIntoZOC() const { return m_bHasMovedIntoZOC.get(); }
inline GameCore::DomainTypes GameCore::Formation::Instance::GetDomain() const { return m_eDomain.get(); }
inline bool GameCore::Formation::Instance::IgnoresZOC() const { return m_bIgnoresZOC.get(); }
inline bool GameCore::Formation::Instance::IsEvaluatingOperation() const { return m_bEvaluatingOperation.get(); }
namespace GameCore::Formation {
inline GameCore::Player::ComponentID Instance::GetComponentID() const {
    return Player::ComponentID(m_eOwner.get(), m_id.get(), Player::ComponentID::FORMATION);
}
}
namespace GameCore::Formation {
inline GameCore::IDType Instance::GetUnitID(uint uiIndex) const {
    const auto & kUnitIDList = m_kUnitIDList.get();
    return uiIndex < kUnitIDList.size() ? kUnitIDList[uiIndex] : GameCore::Player::ComponentID::INVALID_ID;
}
}
namespace GameCore::Formation {
inline const GameCore::Unit::Instance * Instance::GetCombatUnit() const {
    const GameCore::Unit::Instance* pkUnit = nullptr;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        pkUnit = kUnits.Find(*it);
        if (pkUnit->IsCombat()) break;
    }
    return pkUnit;
}
}
namespace GameCore::Formation {
inline bool Instance::IncludesReligiousCombatUnits() const {
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        auto * pkUnit = kUnits.Find(*it);
        if (pkUnit && pkUnit->GetReligion().GetReligiousStrength() > 0) return true;
    }
    return false;
}
}
namespace GameCore::Formation {
inline bool Instance::GetIgnoreCost() const {
    bool ignoreCost = true;
    const GameCore::Player::Units & kUnits = m_pPlayer->GetUnits();
    for (auto it = m_kUnitIDList.get().begin(); it != m_kUnitIDList.get().end(); ++it) {
        const auto * pkUnit = kUnits.Find(*it);
        if (!pkUnit) continue;
        if (!pkUnit->GetIgnoreTerrainCost()) ignoreCost = false;
        else if (pkUnit->GetMovementModifiers().HasEscortMobility()) return true;
    }
    return ignoreCost;
}
}
namespace GameCore::Formation {
inline const GameCore::Map::Plot::Instance * Instance::GetPathLastPlot() const {
    if (!m_kLastPath.get().size()) return nullptr;
    const auto & kNode = m_kLastPath.get().front();
    return GameCore::Context::Globals::GetMap()->GetPlotCheckInvalid(kNode.m_iX, kNode.m_iY);
}
}
namespace GameCore::Formation {
inline const GameCore::Formation::PathNode * Instance::GetPathLastNode() const {
    if (!m_kLastPath.get().size()) return nullptr;
    return static_cast<const PathNode *>(&m_kLastPath.get().front());
}
}
inline bool GameCore::Formation::Instance::IncludesRangedCombatUnits() const { return m_bIsRangedCombat.get(); }
inline const GameCore::Pathfinder::ResultNodeArray & GameCore::Formation::Instance::GetPathNodeArray() const { return m_kLastPath.get(); }

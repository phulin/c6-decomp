#pragma once
#include "GameCore/Formation/Instance.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Formation/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/IgnoreRivers.inl"
#include "c6elems.hpp"
#include "FAutoArchivePriority.inl"
#include "FAutoVariableAccess.inl"
#include "FixedPointT.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "Types/Vector.inl"
#include "GameCore/InvalidID.hpp"
#include "FAutoArchive.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Formation/PathNode.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/MovementModifiers.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "GameCore/Unit/FormationAccess.inl"
#include "GameEffects/Validation.hpp"
#include "RecycledIDContainer.hpp"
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

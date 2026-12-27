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
#include "FAutoArchive.hpp"
#include "GameCore/Player/ComponentID.hpp"
namespace GameCore::Formation {
inline GameCore::IDType Instance::GetID() const { return m_id.get(); }
}
namespace GameCore::Formation {
inline GameCore::FixedPoint Instance::GetMovesRemaining() const { return m_xMovesRemaining.get(); }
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

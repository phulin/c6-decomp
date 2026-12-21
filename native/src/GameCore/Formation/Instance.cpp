#include "FAutoVariableAccess.inl"
#include "GameCore/Formation/Instance.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Formation/PathNode.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/Validation.hpp"
#include "RecycledIDContainer.hpp"

namespace GameCore::Formation {

// Linux XP2 RVA 0x26b0d30
FAutoArchive & Instance::GetAutoArchive() { return m_syncArchive; }

} // namespace GameCore::Formation

// Linux XP2 RVA 0x28e1300
const GameCore::PlotCoord & GameCore::Formation::Instance::GetLocation() const { return m_kLocation.get(); }

// Linux XP2 RVA 0x26b0cb0
GameCore::PlayerTypes GameCore::Formation::Instance::GetOwner() const { return m_eOwner.get(); }

// Linux XP2 RVA 0x2beefa0
bool GameCore::Formation::Instance::CanEmbark() const { return m_bCanEmbark.get(); }

// Linux XP2 RVA 0x213d050
bool GameCore::Formation::Instance::CanCapture() const { return m_bCanCapture.get(); }

// Linux XP2 RVA 0x2beefd0
bool GameCore::Formation::Instance::IsEmbarked() const { return m_bIsEmbarked.get(); }

// Linux XP2 RVA 0x294aba0
bool GameCore::Formation::Instance::CanAttack() const { return m_bCanAttack.get(); }

// Linux XP2 RVA 0x293ce70
bool GameCore::Formation::Instance::IncludesRangedCombatUnits() const { return m_bIsRangedCombat.get(); }

// Linux XP2 RVA 0x294abb0
bool GameCore::Formation::Instance::HasMoved() const { return m_bHasMoved.get(); }

// Linux XP2 RVA 0x26b0c10
bool GameCore::Formation::Instance::HasMovedIntoZOC() const { return m_bHasMovedIntoZOC.get(); }

// Linux XP2 RVA 0x2702e40
GameCore::DomainTypes GameCore::Formation::Instance::GetDomain() const { return m_eDomain.get(); }

// Linux XP2 RVA 0x294aed0
bool GameCore::Formation::Instance::IgnoresZOC() const { return m_bIgnoresZOC.get(); }

// Linux XP2 RVA 0x294ac00
bool GameCore::Formation::Instance::IsEvaluatingOperation() const { return m_bEvaluatingOperation.get(); }

// Linux XP2 RVA 0x293da30
const GameCore::Pathfinder::ResultNodeArray & GameCore::Formation::Instance::GetPathNodeArray() const { return m_kLastPath.get(); }

namespace GameCore::Formation {

// Linux XP2 RVA 0x293de70
GameCore::Player::ComponentID Instance::GetComponentID() const {
    return Player::ComponentID(m_eOwner.get(), m_id.get(), Player::ComponentID::FORMATION);
}

} // namespace GameCore::Formation

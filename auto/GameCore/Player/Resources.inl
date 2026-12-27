#pragma once
#include "GameCore/Player/Resources.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Resources.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/City/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
namespace GameCore::Player {
inline bool Resources::IsPreventHarvestResource() const {
    return m_iPreventHarvestResource.get() > 0;
}
}
namespace GameCore::Player {
inline void Resources::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes previousOwner, ImprovementTypes improvement, bool wasPillaged) {
    (void)previousOwner;
    if (plot == nullptr || plot->GetOwner() != GetPlayer().GetID() || wasPillaged) return;
    const ResourceTypes newResource = GetResourceExtractableAt(plot, ImprovementTypes(-1));
    const ResourceTypes oldResource = GetResourceExtractableAt(plot, improvement);
    HandleResourceChangeOnTile(plot, oldResource, newResource);
}
}
namespace GameCore::Player {
inline void Resources::SetFullAccessOneStrategic(bool bNewValue) {
    m_bFullAccessOneStrategic = bNewValue;
}
}
namespace GameCore::Player {
inline void Resources::ChangePreventHarvestResource(int iChange) {
    m_iPreventHarvestResource = m_iPreventHarvestResource.get() + iChange;
}
}
namespace GameCore::Player {
inline const GameCore::Player::CityResourceAllocationArray & Resources::GetCityResourceAllocation() const {
    return m_aLuxuryAllocations.get();
}
}
namespace GameCore::Player {
inline int Resources::IsFullAccessOneStrategic() const {
    return m_bFullAccessOneStrategic.get();
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Resources::GetResourceAccumulationPerTurn(GameCore::ResourceTypes resource) const {
    return m_aAccumulatedResourcePerTurn.get()[static_cast<int>(resource)];
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Resources::GetPowerResourceDemandPerTurn(GameCore::ResourceTypes resource) const {
    return m_aPowerResourceDemandPerTurn.get()[static_cast<int>(resource)];
}
}
namespace GameCore::Player {
inline int Resources::IsNoCapResource(ResourceTypes eResource) const {
    const int index = static_cast<int>(eResource);
    if (index < 0) return 0;
    const auto& resources = m_aiNoCapResources.get();
    return static_cast<uint>(index) < resources.size() ? resources[index] > 0 : 0;
}
}

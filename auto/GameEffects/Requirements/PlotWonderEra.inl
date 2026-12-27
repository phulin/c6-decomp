#pragma once
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameCore/Definition/Era.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
namespace GameEffects::Requirements {
inline PlotWonderEra::~PlotWonderEra() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}
}
namespace GameEffects::Requirements {
inline void PlotWonderEra::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}
}
namespace GameEffects::Requirements {
inline void PlotWonderEra::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}
}
namespace GameEffects::Requirements {
inline void PlotWonderEra::OnBuildingPillageChanged(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}
}

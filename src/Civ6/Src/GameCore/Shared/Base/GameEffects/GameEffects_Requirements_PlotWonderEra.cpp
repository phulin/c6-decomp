#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390840
void PlotWonderEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2390830
const char* PlotWonderEra::GetTypeName() {
    return "REQUIREMENT_PLOT_WONDER_IS_ERA";
}

// Linux XP2 RVA 0x2390850
bool PlotWonderEra::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_EraAtLeastIndex = static_cast<GameCore::EraTypes>(arguments.GetDefinitionIndex(
        "EarliestEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    if (m_EraAtLeastIndex != static_cast<GameCore::EraTypes>(-1)) {
        const auto* era = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned>(m_EraAtLeastIndex));
        if (era) m_EraAtLeastIndex = static_cast<GameCore::EraTypes>(era->GetChronologyIndex());
    }
    m_EraAtMostIndex = static_cast<GameCore::EraTypes>(arguments.GetDefinitionIndex(
        "LatestEra", GameCore::Definitions::GetEraDefinitions(), UINT32_MAX));
    if (m_EraAtMostIndex != static_cast<GameCore::EraTypes>(-1)) {
        const auto* era = GameCore::Definitions::GetEraDefinitions().At(
            static_cast<unsigned>(m_EraAtMostIndex));
        if (era) m_EraAtMostIndex = static_cast<GameCore::EraTypes>(era->GetChronologyIndex());
    }

    const auto onBuildingConstructed =
        // Linux XP2 RVA 0x24079e0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingConstructed(city, building);
        };
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = signals.OnBuildingConstructed.Subscribe(onBuildingConstructed);

    const auto onBuildingDestroyed =
        // Linux XP2 RVA 0x2407ac0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingDestroyed(city, building);
        };
    m_OnBuildingDestroyedHandle = signals.OnBuildingDestroyed.Subscribe(onBuildingDestroyed);

    const auto onBuildingPillaged =
        // Linux XP2 RVA 0x2407ba0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, bool) {
            OnBuildingPillageChanged(city, building);
        };
    m_OnBuildingPillagedHandle = signals.OnBuildingPillageChanged.Subscribe(onBuildingPillaged);
    return true;
}

// Linux XP2 RVA 0x2390be0
GameEffects::RequirementState PlotWonderEra::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (!plot) return GameEffects::RequirementState::NeverMet;

    const auto& attributes = GameCore::City::CManager::GetAttributes(plot);
    if (attributes.GetWonderType() == GameCore::BuildingTypes::NO_BUILDING)
        return GameEffects::RequirementState::NotMet;

    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto* building = buildings.Find(static_cast<unsigned>(attributes.GetWonderType()));
    if (!building) return GameEffects::RequirementState::NotMet;

    GameCore::EraTypes era = static_cast<GameCore::EraTypes>(-1);
    if (building->GetPrereqTechReference() && building->GetPrereqTechReference()->GetEraReference()) {
        era = static_cast<GameCore::EraTypes>(building->GetPrereqTechReference()->GetEraReference()->GetChronologyIndex());
    }
    if (building->GetPrereqCivicReference() && building->GetPrereqCivicReference()->GetEraReference()) {
        era = static_cast<GameCore::EraTypes>(building->GetPrereqCivicReference()->GetEraReference()->GetChronologyIndex());
    }
    if (era == static_cast<GameCore::EraTypes>(-1)) return GameEffects::RequirementState::NotMet;
    if (m_EraAtLeastIndex != static_cast<GameCore::EraTypes>(-1) && era < m_EraAtLeastIndex)
        return GameEffects::RequirementState::NotMet;
    if (m_EraAtMostIndex != static_cast<GameCore::EraTypes>(-1) && era > m_EraAtMostIndex)
        return GameEffects::RequirementState::NotMet;
    return GameEffects::RequirementState::Met;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotWonderEra>> autoregPlotWonderEra;
}

namespace GameEffects::Requirements {

PlotWonderEra::~PlotWonderEra() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

void PlotWonderEra::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

void PlotWonderEra::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

void PlotWonderEra::OnBuildingPillageChanged(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

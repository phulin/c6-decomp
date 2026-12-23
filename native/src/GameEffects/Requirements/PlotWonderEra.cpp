#include "GameCore/Definition/Era.inl"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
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

// Linux XP2 RVA 0x2390840
void PlotWonderEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2390b10
// Linux XP2 RVA 0x2390bc0
PlotWonderEra::~PlotWonderEra() {
    m_OnBuildingConstructedHandle.Unsubscribe();
    m_OnBuildingDestroyedHandle.Unsubscribe();
    m_OnBuildingPillagedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2390830
const char* PlotWonderEra::GetTypeName() {
    return "REQUIREMENT_PLOT_WONDER_IS_ERA";
}

// Linux XP2 RVA 0x2390d00
void PlotWonderEra::OnBuildingConstructed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x2390d80
void PlotWonderEra::OnBuildingDestroyed(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = SimpleRequirement::GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x2390e00
void PlotWonderEra::OnBuildingPillageChanged(
    const GameCore::City::Instance * city,
    const GameCore::BuildingTypes eBuilding) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    if (!buildings.At(static_cast<uint32_t>(eBuilding))->IsIsWonder()) return;
    const auto* view = GetSubject()->QueryInterface<ICityInterface>();
    const auto* subject = view ? view->GetCity() : nullptr;
    if (subject && subject->GetOwner() == city->GetOwner()) Invalidate();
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

    auto& signals = parameters.GameEffects.GetSignals();
    const auto onBuildingConstructed =
        // Linux XP2 RVA 0x24079e0
        [this](const GameCore::City::Instance* city, const GameCore::BuildingTypes& building, int, bool) {
            OnBuildingConstructed(city, building);
        };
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

#include "GameEffects/Requirements/PlotAdjacentDistrictTypeMatches.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlotAdjacentTerrainTypeMatches.hpp"
#include "GameEffects/Requirements/PlotAnyAdjacentResource.hpp"
#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameEffects/Requirements/PlotWonderEra.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "au/GameEffects/Requirements/PlotAdjacentDistrictTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c4770
void PlotAdjacentDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23c4910
// Linux XP2 RVA 0x23c4990
PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    m_DistrictBuiltEventHandle.Unsubscribe();
    m_DistrictDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23c4760
const char* PlotAdjacentDistrictTypeMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23c4780
bool PlotAdjacentDistrictTypeMatches::AdjacentPlotRequirement_OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eDistrictType = static_cast<GameCore::DistrictTypes>(arguments.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), -1));

    auto& signals = parameters.GameEffects.GetSignals();
    const auto onDistrictBuilt = [this](GameCore::District::Instance* const& district, bool) {
        OnDistrictBuiltOrDestroyed(district);
    };
    m_DistrictBuiltEventHandle = signals.OnDistrictConstructed.Subscribe(onDistrictBuilt);
    const auto onDistrictDestroyed = [this](GameCore::District::Instance* const& district) {
        OnDistrictBuiltOrDestroyed(district);
    };
    m_DistrictDestroyedEventHandle = signals.OnDistrictDestroyed.Subscribe(onDistrictDestroyed);
    return true;
}

// Linux XP2 RVA 0x23c49b0
GameEffects::RequirementState PlotAdjacentDistrictTypeMatches::TestAdjacentPlot(
    const GameCore::Map::Plot::Instance*, const GameCore::Map::Plot::Instance* plot) {
    if (GameCore::Rules::Districts::Get().AreSameOrReplacement(
            plot->GetCityAttributes().GetDistrictType(), m_eDistrictType)
        && plot->GetCityAttributes().IsDistrictComplete()
        && !plot->GetCityAttributes().IsDistrictPillaged())
        return GameEffects::RequirementState::Met;
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x23c4a30
void PlotAdjacentDistrictTypeMatches::OnDistrictBuiltOrDestroyed(
    const GameEffects::DistrictReference& district) {
    if (district->GetType() == m_eDistrictType) SetState(true);
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotAdjacentDistrictTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>> autoregPlotAdjacentDistrictTypeMatches;
}

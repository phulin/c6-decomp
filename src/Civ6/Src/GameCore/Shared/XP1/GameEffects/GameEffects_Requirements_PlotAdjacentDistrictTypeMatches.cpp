#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentDistrictTypeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAdjacentTerrainTypeMatches.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlotAnyAdjacentResource.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotImprovementTagMatches.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotWonderEra.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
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

    const auto onDistrictBuilt = [this](GameCore::District::Instance* const& district, bool) {
        OnDistrictBuiltOrDestroyed(district);
    };
    auto& signals = parameters.GameEffects.GetSignals();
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotAdjacentDistrictTypeMatches>> autoregPlotAdjacentDistrictTypeMatches;
}

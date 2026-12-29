#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotNearCapital.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Platform/Windows/Platform_Math.parts/Math.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/PlotNearCapital.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e930
// Linux XP2 RVA 0x238e990
PlotNearCapital::~PlotNearCapital() {
    m_PlayerCapitalChanged.Unsubscribe();
}

// Linux XP2 RVA 0x238e880
const char* PlotNearCapital::GetTypeName() {
    return "REQUIREMENT_PLOT_NEAR_CAPITAL";
}

// Linux XP2 RVA 0x238e890
void PlotNearCapital::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Description("Determine if distance between plot and capital is within a certain hex range.")
        .SubjectInterface<GameEffects::IPlotInterface>()
        .SubjectInterface<GameEffects::IPlayerInterface>();
    info.Argument("MinDistance")
        .ArgumentType("int")
        .DefaultValue("0")
        .IsRequired();
    info.Argument("MaxDistance")
        .ArgumentType("int")
        .DefaultValue("999")
        .IsRequired();
}

// Linux XP2 RVA 0x238e9b0
bool PlotNearCapital::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_iMinDistance = args.GetNumericValue("MinDistance", 0).AsInt();
    m_iMaxDistance = args.GetNumericValue("MaxDistance", 999).AsInt();
    m_iMinDistance = Platform::Max(0, m_iMinDistance);
    m_iMaxDistance = Platform::Min(999, m_iMaxDistance);

    if (!GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()) return false;

    auto& signals = parameters.GameEffects.GetSignals();
    m_PlayerCapitalChanged = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x2407030
        [this](const GameCore::City::Instance* city) {
            OnCapitalCityChanged(city);
        });
    return true;
}

// Linux XP2 RVA 0x238eb90
GameEffects::RequirementState PlotNearCapital::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    const auto* map = GameCore::Context::Globals::GetMap();
    auto* playerInterface = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (plot && map && playerInterface) {
        auto* capital = playerInterface->GetPlayer()->GetCities().GetCapitalCity();
        if (capital) {
            const auto* capitalPlot = capital->GetPlot();
            const int distance = map->GetPlotDistance(plot->GetIndex(), capitalPlot->GetIndex());
            if (distance >= m_iMinDistance && distance <= m_iMaxDistance)
                return GameEffects::RequirementState::Met;
        }
    }
    return GameEffects::RequirementState::NotMet;
}

// Linux XP2 RVA 0x238ec40
void PlotNearCapital::OnCapitalCityChanged(const GameCore::City::Instance* city) {
    const auto* player = GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
    if (player) {
        const auto owner = city->GetOwner();
        if (owner == player->GetPlayerId()) Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearCapital>> autoregPlotNearCapital;
}

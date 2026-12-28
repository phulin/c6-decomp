#include "GameEffects/Requirements/PlotNearCapital.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "Platform/Math.inl"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotNearCapital.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotNearCapital>> autoregPlotNearCapital;
}

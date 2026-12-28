#include "GameEffects/Requirements/PlotIsAppealBetween.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "au/GameEffects/Requirements/PlotIsAppealBetween.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e480
const char * PlotIsAppealBetween::GetTypeName() { return "REQUIREMENT_PLOT_IS_APPEAL_BETWEEN"; }

// Linux XP2 RVA 0x238e490
void PlotIsAppealBetween::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238e4a0
bool PlotIsAppealBetween::PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_iMinAppeal = arguments.GetNumericValue("MinimumAppeal", FixedPointT<8>(-1000)).AsInt();
    m_iMaxAppeal = arguments.GetNumericValue("MaximumAppeal", FixedPointT<8>(1000)).AsInt();
    auto& signals = parameters.GameEffects.GetSignals();
    m_plotAppealEventHandle = signals.OnPlotAppealChanged.Subscribe(
        // Linux XP2 RVA 0x2406f50
        [this](const GameCore::Map::Plot::Instance * plot, int) {
            OnPlotAppealChanged(plot);
        });
    return true;
}

// Linux XP2 RVA 0x238e400
// Linux XP2 RVA 0x238e460
PlotIsAppealBetween::~PlotIsAppealBetween() {
    m_plotAppealEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238e660
void PlotIsAppealBetween::OnPlotAppealChanged(const GameCore::Map::Plot::Instance * plot) {
    const auto* view = GetSubject()->QueryInterface<GameEffects::IPlotInterface>();
    if (view && view->GetPlotIndex() == plot->GetIndex()) Invalidate();
}

// Linux XP2 RVA 0x238e620
RequirementState PlotIsAppealBetween::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (!plot) return RequirementState::NotMet;
    const int appeal = plot->GetAppeal();
    if (appeal >= m_iMinAppeal && appeal <= m_iMaxAppeal) return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlotIsAppealBetween.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsAppealBetween>> autoregPlotIsAppealBetween;
}

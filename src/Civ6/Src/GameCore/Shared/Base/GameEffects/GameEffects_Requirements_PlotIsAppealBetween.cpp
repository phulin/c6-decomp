#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotIsAppealBetween.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlotIsAppealBetween>> autoregPlotIsAppealBetween;
}

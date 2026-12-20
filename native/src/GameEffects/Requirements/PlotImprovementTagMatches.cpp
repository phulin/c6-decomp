#include "GameEffects/Requirements/PlotImprovementTagMatches.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d9f0
void PlotImprovementTagMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238dc30
// Linux XP2 RVA 0x238dcc0
PlotImprovementTagMatches::~PlotImprovementTagMatches() {
    m_ImprovementConstructedEventHandle.Unsubscribe();
    m_ImprovementDestroyedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238d9e0
const char* PlotImprovementTagMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_IMPROVEMENT_TAG_MATCHES";
}

// Linux XP2 RVA 0x238dd60
void PlotImprovementTagMatches::OnImprovementConstructedOrDestroyed(
    const GameCore::Map::Plot::Instance * plot,
    GameCore::ImprovementTypes) {
    const auto* view = GetSubject()->QueryInterface<IPlotInterface>();
    const auto* subject = view ? view->GetPlot() : nullptr;
    if (subject && subject->GetIndex() == plot->GetIndex()) SetState(true);
}

} // namespace GameEffects::Requirements

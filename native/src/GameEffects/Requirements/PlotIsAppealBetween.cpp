#include "GameEffects/Requirements/PlotIsAppealBetween.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238e480
const char * PlotIsAppealBetween::GetTypeName() { return "REQUIREMENT_PLOT_IS_APPEAL_BETWEEN"; }

// Linux XP2 RVA 0x238e490
void PlotIsAppealBetween::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238e400
// Linux XP2 RVA 0x238e460
PlotIsAppealBetween::~PlotIsAppealBetween() {
    m_plotAppealEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238e620
RequirementState PlotIsAppealBetween::TestPlot(const GameCore::Map::Plot::Instance* plot) {
    if (!plot) return RequirementState::NotMet;
    const int appeal = plot->GetAppeal();
    if (appeal >= m_iMinAppeal && appeal <= m_iMaxAppeal) return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameCore/AI/PlotEvaluation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2192370
void PlotEvaluation::Initialize() {
    const auto resources = Definitions::GetResourceDefinitions().GetCount();
    const auto features = Definitions::GetFeatureDefinitions().GetCount();
    NumResourcesInnerRing.assign(resources, 0);
    NumResources.assign(resources, 0);
    NumFeatures.assign(features, 0);
    Reset();
}

} // namespace GameCore::AI

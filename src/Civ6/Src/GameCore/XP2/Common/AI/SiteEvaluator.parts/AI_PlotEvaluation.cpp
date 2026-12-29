#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "au/GameCore/AI/PlotEvaluation.cpp.h"

#include <algorithm>

namespace GameCore { extern int NUM_YIELD_TYPES; }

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

// Linux XP2 RVA 0x2192400
void PlotEvaluation::Reset() {
    Location.SetInvalid();
    Continent = static_cast<ContinentTypes>(-1);
    InnerRingYield.Reset(0);
    FullCityYield.Reset(0);
    NumTerrains.Reset(0);
    NewResourcesInInnerRing = 0;
    MyNearestCity = NearestEnemyCity = Danger = CulturalPressure = 0;
    IsCoastal = HasFreshWater = IsValid = false;
    std::fill(NumResourcesInnerRing.begin(), NumResourcesInnerRing.end(), 0);
    std::fill(NumResources.begin(), NumResources.end(), 0);
    std::fill(NumFeatures.begin(), NumFeatures.end(), 0);
}

// Linux XP2 RVA 0x21920b0
AutoVariableString PlotEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Plot %d, %d, Continent %d, Nearest City %d, enemy %d, danger %d, pressure %d, %s coastal, %s freshwater, %s valid, %d new resources, Score %d, Inner ring yield: ",
        Location.x, Location.y, Continent, MyNearestCity, NearestEnemyCity, Danger,
        CulturalPressure, (IsCoastal ? "Is" : "Not"), (HasFreshWater ? "Is" : "Not"),
        (IsValid ? "Is" : "Not"), PlotScore.AsInt(), NewResourcesInInnerRing);
    for (int yield = 0; yield < NUM_YIELD_TYPES; ++yield) {
        text << InnerRingYield[yield];
        text << FullCityYield[yield];
    }
    for (uint terrain = 0; terrain < NumTerrains.get().size(); ++terrain) text << NumTerrains[terrain];
    text << NumResourcesInnerRing;
    text << NumResources;
    text << NumFeatures;
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2192060
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::PlotEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

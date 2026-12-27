#include "GameCore/AI/CityPlotYieldAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "au/GameCore/AI/CityPlotYieldAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc3b0
void CityPlotYieldAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc3d0
bool CityPlotYieldAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.City) {
        return false;
    }

    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    while (analysis.CollectionIndex.IteratorIndex < numPlots) {
        const auto & plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(
            analysis.City, analysis.CollectionIndex.IteratorIndex++);
        if (plot && plot->GetCityAttributes().GetOwningCity() == analysis.City->GetComponentID()) {
            analysis.Plot = plot;
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bc480
void CityPlotYieldAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Plot = nullptr;
}

} // namespace GameCore::AI

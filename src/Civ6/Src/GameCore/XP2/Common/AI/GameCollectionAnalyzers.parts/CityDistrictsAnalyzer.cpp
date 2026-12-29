#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "au/GameCore/AI/CityDistrictsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc2b0
void CityDistrictsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc2d0
bool CityDistrictsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.City) {
        return false;
    }

    const int numDistricts = analysis.City->GetDistricts().GetNumDistricts(
        false, false, false, false, false);
    while (analysis.CollectionIndex.IteratorIndex < numDistricts) {
        analysis.DistrictInstance = analysis.City->GetDistricts().GetDistrictByIndex(
            analysis.CollectionIndex.IteratorIndex++);
        if (analysis.DistrictInstance) {
            analysis.Plot = analysis.DistrictInstance->GetPlot();
            if (analysis.DistrictInstance) {
                return true;
            }
        } else {
            analysis.Plot = nullptr;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bc390
void CityDistrictsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.DistrictInstance = nullptr;
    analysis.Plot = nullptr;
}

} // namespace GameCore::AI

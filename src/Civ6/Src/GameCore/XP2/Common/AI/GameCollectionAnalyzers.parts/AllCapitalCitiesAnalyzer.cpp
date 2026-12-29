#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/AllCapitalCitiesAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bb640
void AllCapitalCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
    analysis.CollectionIndex.FoundItem = false;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
    }
}

// Linux XP2 RVA 0x20bb670
bool AllCapitalCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) {
        return false;
    }

    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    for (; analysis.CollectionIndex.IteratorIndex <
           static_cast<int>(knowledge.GetKnownCities().size());) {
        const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(
            knowledge.GetKnownCities()[analysis.CollectionIndex.IteratorIndex++].GetId());
        if (city && city->IsCapital()) {
            analysis.City = city;
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bb740
void AllCapitalCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI

#include "GameCore/AI/AllCapitalCitiesAnalyzer.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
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

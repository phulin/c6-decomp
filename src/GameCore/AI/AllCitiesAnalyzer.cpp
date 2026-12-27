#include "GameCore/AI/AllCitiesAnalyzer.hpp"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/AllCitiesAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bb910
void AllCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
    analysis.CollectionIndex.FoundItem = false;
    if (analysis.Player) analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bb940
bool AllCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) {
        return false;
    }

    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    for (; analysis.CollectionIndex.IteratorIndex <
           static_cast<int>(knowledge.GetKnownCities().size());) {
        analysis.City = GameCore::City::CManager::GetCity(
            knowledge.GetKnownCities()[analysis.CollectionIndex.IteratorIndex++].GetId());
        if (analysis.City) {
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bba00
void AllCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI

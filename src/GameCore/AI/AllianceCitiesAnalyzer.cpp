#include "Simulation/FoundCity/Player.hpp"
#include "GameCore/AI/AllianceCitiesAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbe40
void AllianceCitiesAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbe60
bool AllianceCitiesAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return false;
    const auto* cities = analysis.Player->GetCities();
    if (!cities) return false;
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (index <= cities->GetLastIndex()) {
        analysis.City = cities->GetAtIndex(index++);
        if (analysis.City) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bbef0
void AllianceCitiesAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI

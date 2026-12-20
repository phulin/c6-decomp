#include "GameCore/AI/MajorPlayersAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Game/Initialization.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc5f0
void MajorPlayersAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc600
bool MajorPlayersAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player) return false;
    const auto* game = analysis.Player->GetTargets().GetKnowledgeBase().game;
    if (!game) throw std::logic_error("major player analysis needs the player roster");
    const auto& majors = game->GetAliveMajors();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (unsigned(index) < majors.size()) {
        const int id = majors[index];
        if (game->turn_state(id).IsAlive()) {
            analysis.Opponent = PlayerTypes{game->players[id].GetID()};
            ++index;
            return true;
        }
        ++index;
    }
    return false;
}

// Linux XP2 RVA 0x20bc6a0
void MajorPlayersAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Opponent = PlayerTypes{-1};
}

} // namespace GameCore::AI

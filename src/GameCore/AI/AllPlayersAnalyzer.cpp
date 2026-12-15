#include "GameCore/AI/AllPlayersAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbbc0
void AllPlayersAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.CollectionIndex.FoundItem = analysis.Player != nullptr;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbbe0
bool AllPlayersAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    auto& index = analysis.CollectionIndex;
    if (index.FoundItem) {
        index.IteratorIndex = 64;
        index.FoundItem = false;
        return true;
    }
    while (index.IteratorIndex < 64) {
        const int id = index.IteratorIndex++;
        if (analysis.Opponent != PlayerTypes{-1} && analysis.Player && analysis.Player->GetID() != id) continue;
        const auto& game = Context::Globals::GetContext()->GetStream().game;
        const auto* player = game.GetPlayer(id);
        if (!player || !game.turn_state(id).IsAlive()) continue;
        analysis.Player = player;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bbca0
void AllPlayersAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Player = nullptr;
}

} // namespace GameCore::AI

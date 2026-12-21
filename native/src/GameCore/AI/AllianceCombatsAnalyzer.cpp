#include "GameCore/AI/AllianceCombatsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc070
void AllianceCombatsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit1 = UnitTypes{-1};
    analysis.Count = 0;
}

// Linux XP2 RVA 0x20bbf00
void AllianceCombatsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player && analysis.Unit)
        analysis.Player = &Context::Globals::GetPlayer(analysis.Unit->GetOwner());
    analysis.CollectionIndex.IteratorIndex = -1;
}

} // namespace GameCore::AI

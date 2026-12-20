#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bce20
bool UnitCombatAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) return false;
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (++index < int(Definitions::GetUnitDefinitions().GetCount())) {
        const int count = knowledge.GetTotalHostileArmiesOfType(UnitTypes(index));
        if (!count) continue;
        analysis.Unit1 = UnitTypes(index);
        analysis.Count = count;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bcec0
void UnitCombatAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit1 = UnitTypes{-1};
    analysis.Count = 0;
}

} // namespace GameCore::AI

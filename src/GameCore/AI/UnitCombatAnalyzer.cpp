#include "GameCore/AI/UnitCombatAnalyzer.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcde0
void UnitCombatAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    if (!analysis.Player && analysis.Unit) {
        const auto* map = Context::Globals::GetMap();
        if (!map) throw std::logic_error("unit combat analysis needs the active player roster");
        analysis.Player = map->game.GetPlayer(analysis.Unit->GetOwner());
    }
    analysis.CollectionIndex.IteratorIndex = -1;
}

// Linux XP2 RVA 0x20bce20
bool UnitCombatAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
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
void UnitCombatAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Unit1 = UnitTypes{-1};
    analysis.Count = 0;
}

} // namespace GameCore::AI

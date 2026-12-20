#include "GameCore/AI/AllianceCombatsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Simulation/Movement/Relations.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbf00
void AllianceCombatsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    if (!analysis.Player && analysis.Unit)
        analysis.Player = &Context::Globals::GetPlayer(PlayerTypes{analysis.Unit->GetOwner()});
    analysis.CollectionIndex.IteratorIndex = -1;
}

// Linux XP2 RVA 0x20bbf40
bool AllianceCombatsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player) return false;
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (++index < int(Definitions::GetUnitDefinitions().GetCount())) {
        // The cached hostile totals only include majors. This collection uses every living enemy.
        if (!knowledge.game) throw std::logic_error("alliance combat analysis needs the player roster");
        unsigned count = 0;
        for (int other : knowledge.game->GetAliveIDs()) {
            const int owner = analysis.Player->GetID();
            if (other == owner) continue;
            if (!knowledge.relations) throw std::logic_error("alliance combat analysis needs war relations");
            if (knowledge.relations->IsAtWar(owner, other))
                count += knowledge.GetArmyKnowledge(PlayerTypes{other})[index];
        }
        if (!count) continue;
        analysis.Unit1 = UnitTypes{index};
        analysis.Count = int(count);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bc070
void AllianceCombatsAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Unit1 = UnitTypes{-1};
    analysis.Count = 0;
}

} // namespace GameCore::AI

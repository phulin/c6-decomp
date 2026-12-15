#include "GameCore/AI/AllUnitsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbcb0
void AllUnitsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.Unit = nullptr;
    auto& cursor = analysis.CollectionIndex;
    cursor.FoundItem = false;
    if (analysis.Player) cursor.IteratorIndex = cursor.IteratorIndex2 = cursor.IteratorIndex3 = 0;
}

// Linux XP2 RVA 0x20bbcf0
bool AllUnitsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    if (!analysis.Player) return false;
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    auto& [found, player, type, index] = analysis.CollectionIndex;
    for (; player < 64; ++player) {
        const auto& army = knowledge.GetArmyKnowledge(PlayerTypes{player});
        for (; type < int(army.size()); ++type) {
            // XP2 advances before reading and resolves the observed ID in the
            // analyzing player's roster, even for another player's army.
            while (++index < army[type]) {
                const auto& units = analysis.Player->GetUnits()->GetList();
                const auto it = units.find(army.GetUnit(type, index));
                analysis.Unit = it == units.end() ? nullptr : &it->second;
                if (analysis.Unit && !analysis.Unit->operations.IsDelayedDeath()) return true;
            }
            index = 0;
        }
        type = 0;
    }
    return false;
}

// Linux XP2 RVA 0x20bbe30
void AllUnitsAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI

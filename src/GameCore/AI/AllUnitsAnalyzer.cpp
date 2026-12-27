#include "GameCore/AI/AllUnitsAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/AllUnitsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbcb0
void AllUnitsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
    auto& cursor = analysis.CollectionIndex;
    cursor.FoundItem = false;
    if (analysis.Player) {
        cursor.IteratorIndex = 0;
        cursor.IteratorIndex2 = 0;
        cursor.IteratorIndex3 = 0;
    }
}

// Linux XP2 RVA 0x20bbcf0
bool AllUnitsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    auto & collection = analysis.CollectionIndex;
    if (!analysis.Player) return false;

    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    while (collection.IteratorIndex < 64) {
        const GameCore::AI::ArmyKnowledge & army =
            knowledge.GetArmyKnowledge(GameCore::PlayerTypes(collection.IteratorIndex));
        while (collection.IteratorIndex2 < int(army.size())) {
            const uint unitType = uint(collection.IteratorIndex2);
            while (++collection.IteratorIndex3 < army[unitType]) {
                const GameCore::PlayerTypes player = analysis.Player->GetID();
                analysis.Unit = GameCore::Unit::CManager::GetUnit(GameCore::Player::UnitID(
                    player, army.GetUnit(unitType, collection.IteratorIndex3)));
                if (analysis.Unit && !analysis.Unit->IsDelayedDeath()) return true;
            }

            collection.IteratorIndex3 = 0;
            ++collection.IteratorIndex2;
        }

        collection.IteratorIndex2 = 0;
        ++collection.IteratorIndex;
    }
    return false;
}

// Linux XP2 RVA 0x20bbe30
void AllUnitsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit = nullptr;
}

} // namespace GameCore::AI

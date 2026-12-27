#include "GameCore/AI/AllianceCombatsAnalyzer.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/AllianceCombatsAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc070
void AllianceCombatsAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit1 = static_cast<UnitTypes>(-1);
    analysis.Count = 0;
}

// Linux XP2 RVA 0x20bbf00
void AllianceCombatsAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player && analysis.Unit)
        analysis.Player = &Context::Globals::GetPlayer(analysis.Unit->GetOwner());
    analysis.CollectionIndex.IteratorIndex = -1;
}

// Linux XP2 RVA 0x20bbf40
bool AllianceCombatsAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) return false;

    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    int & numUnits = analysis.CollectionIndex.IteratorIndex;
    while (++numUnits < int(GameCore::Definitions::GetUnitDefinitions().GetCount())) {
        int count = 0;
        for (const GameCore::PlayerTypes & playerId : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
            if (playerId != analysis.Player->GetID() && analysis.Player->GetDiplomacy().IsAtWarWith(playerId))
                count += knowledge.GetArmyKnowledge(playerId)[static_cast<unsigned int>(numUnits)];
        }
        if (count) {
            analysis.Unit1 = UnitTypes(numUnits);
            analysis.Count = count;
            return true;
        }
    }
    return false;
}

} // namespace GameCore::AI

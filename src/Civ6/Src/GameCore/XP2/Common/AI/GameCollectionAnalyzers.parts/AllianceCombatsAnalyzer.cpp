#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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

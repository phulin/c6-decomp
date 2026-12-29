#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/AI/UnitCombatAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcde0
void UnitCombatAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player && analysis.Unit) {
        analysis.Player = &GameCore::Context::Globals::GetPlayer(analysis.Unit->GetOwner());
    }
    analysis.CollectionIndex.IteratorIndex = -1;
}

// Linux XP2 RVA 0x20bce20
bool UnitCombatAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player) return false;
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    auto& index = analysis.CollectionIndex.IteratorIndex;
    while (++index < int(Definitions::GetUnitDefinitions().GetCount())) {
        const int count = knowledge.GetTotalHostileArmiesOfType(UnitTypes(index));
        const int currentIndex = index;
        if (count) {
            analysis.Unit1 = UnitTypes(currentIndex);
            analysis.Count = count;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x20bcec0
void UnitCombatAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Unit1 = static_cast<UnitTypes>(-1);
    analysis.Count = 0;
}

} // namespace GameCore::AI

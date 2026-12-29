#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "au/GameCore/AI/CityPlotYieldAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc3b0
void CityPlotYieldAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc3d0
bool CityPlotYieldAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.City) {
        return false;
    }

    const int numPlots = GameCore::City::CityHexspace::GetNumPlots();
    while (analysis.CollectionIndex.IteratorIndex < numPlots) {
        const auto & plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(
            analysis.City, analysis.CollectionIndex.IteratorIndex++);
        if (plot && plot->GetCityAttributes().GetOwningCity() == analysis.City->GetComponentID()) {
            analysis.Plot = plot;
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bc480
void CityPlotYieldAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Plot = nullptr;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/MajorMinorPlayersAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bc4e0
void MajorMinorPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bc4f0
bool MajorMinorPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    const GameCore::AI::CivKnowledge & knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const GameCore::Player::Manager & playerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::List & majorPlayers = playerManager.GetAliveMajors();
    const GameCore::Player::List & minorPlayers = playerManager.GetAliveMinors();

    while (analysis.CollectionIndex.IteratorIndex < majorPlayers.size() + minorPlayers.size()) {
        GameCore::Player::Instance * pkPlayer;
        if (analysis.CollectionIndex.IteratorIndex < majorPlayers.size()) {
            pkPlayer = majorPlayers[analysis.CollectionIndex.IteratorIndex];
        } else {
            pkPlayer = minorPlayers[analysis.CollectionIndex.IteratorIndex - majorPlayers.size()];
        }

        if (pkPlayer->IsAlive()) {
            analysis.Player = pkPlayer;
            return true;
        }

        ++analysis.CollectionIndex.IteratorIndex;
    }

    return false;
}

// Linux XP2 RVA 0x20bc5e0
void MajorMinorPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player = nullptr;
}

} // namespace GameCore::AI

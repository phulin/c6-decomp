#include "Civ6/Src/GameCore/XP2/Common/AI/GameCollectionAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/AI/AllPlayersAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbbc0
void AllPlayersAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = analysis.Player != nullptr;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbbe0
bool AllPlayersAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (analysis.CollectionIndex.FoundItem) {
        analysis.CollectionIndex.IteratorIndex = 64;
        analysis.CollectionIndex.FoundItem = false;
        return true;
    }

    while (analysis.CollectionIndex.IteratorIndex < 64) {
        const GameCore::PlayerTypes ePlayer =
            static_cast<GameCore::PlayerTypes>(analysis.CollectionIndex.IteratorIndex++);
        if (analysis.Opponent != GameCore::PlayerTypes::NO_PLAYER && analysis.Player &&
            analysis.Player->GetID() != ePlayer) {
            continue;
        }

        if (GameCore::Player::Manager::GetInstance().IsValid(ePlayer)) {
            const GameCore::Player::Instance & player =
                GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
            if (player.IsAlive()) {
                analysis.Player = &player;
                return true;
            }
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bbca0
void AllPlayersAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.Player = nullptr;
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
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

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "au/GameCore/AI/AllianceCitiesAnalyzer.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bbe40
void AllianceCitiesAnalyzer::Reset(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.CollectionIndex.FoundItem = false;
    analysis.CollectionIndex.IteratorIndex = 0;
}

// Linux XP2 RVA 0x20bbe60
bool AllianceCitiesAnalyzer::GetNext(GameCore::AI::GameModifierAnalysis & analysis) const {
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) {
        return false;
    }

    const GameCore::Player::Cities & playerCities = analysis.Player->GetCities();
    while (analysis.CollectionIndex.IteratorIndex <= playerCities.GetList().GetLastIndex()) {
        analysis.City = playerCities.GetList().GetAtIndex(analysis.CollectionIndex.IteratorIndex++);
        if (analysis.City) {
            return true;
        }
    }

    return false;
}

// Linux XP2 RVA 0x20bbef0
void AllianceCitiesAnalyzer::ClearCollection(GameCore::AI::GameModifierAnalysis & analysis) const {
    analysis.City = nullptr;
}

} // namespace GameCore::AI

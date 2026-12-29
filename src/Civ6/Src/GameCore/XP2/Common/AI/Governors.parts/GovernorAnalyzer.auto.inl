#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
inline void GameCore::AI::GovernorAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
namespace GameCore::AI {
inline GovernorAnalyzer::GovernorAnalyzer()
    : m_analyses(nullptr), m_canUseGovernors(true), m_isUpdated(false) {}
}
namespace GameCore::AI {
inline void GovernorAnalyzer::Initialize(
    GameCore::IndexList<GameCore::AI::GovernorAnalysis,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>,
        &GameCore::Definitions::GetGovernorDefinitions, void>& analyzers,
    GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>,
        &GameCore::Definitions::GetGovernorPromotionDefinitions, void>& promotionAnalyzers,
    bool canUseGovs) {
    m_analyses = &analyzers;
    m_promotionAnalyses = &promotionAnalyzers;
    m_canUseGovernors = canUseGovs;
}
}

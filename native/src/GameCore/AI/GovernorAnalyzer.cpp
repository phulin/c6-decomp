#include "GameCore/AI/GovernorAnalyzer.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"

// Linux XP2 RVA 0x211dd70
void GameCore::AI::GovernorAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2116ad0
GovernorAnalyzer::GovernorAnalyzer()
    : m_analyses(nullptr), m_promotionAnalyses(nullptr), m_canUseGovernors(true), m_isUpdated(false) {}

// Linux XP2 RVA 0x2116b10
void GovernorAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyses && m_canUseGovernors) {
        for (auto& analysis : m_analyses->edit()) analysis.Evaluate();
        for (auto& promotion : m_promotionAnalyses->edit()) promotion.Evaluate();
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2116b00
void GovernorAnalyzer::Initialize(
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

} // namespace GameCore::AI

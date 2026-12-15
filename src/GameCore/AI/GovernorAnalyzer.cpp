#include "GameCore/AI/GovernorAnalyzer.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2116ad0
GovernorAnalyzer::GovernorAnalyzer()
    : m_analyses(nullptr), m_promotionAnalyses(nullptr), m_canUseGovernors(true), m_isUpdated(false) {}

// Linux XP2 RVA 0x2116b00
void GovernorAnalyzer::Initialize(GameCore::GovernorIndexList<GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs) {
    m_analyses = &analyzers;
    m_promotionAnalyses = &promotionAnalyzers;
    m_canUseGovernors = canUseGovs;
}

// Linux XP2 RVA 0x2116b10
void GovernorAnalyzer::Execute(const uint32_t nThreadID) {
    if (m_analyses && m_canUseGovernors) {
        for (auto& analysis : m_analyses->edit()) analysis.Evaluate();
        for (auto& promotion : m_promotionAnalyses->edit()) promotion.Evaluate();
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2119530
GovernorAnalyzer::~GovernorAnalyzer() = default;

// Linux XP2 RVA 0x211dd70
void GovernorAnalyzer::ResetTurn() {
    m_isUpdated = false;
}

} // namespace GameCore::AI

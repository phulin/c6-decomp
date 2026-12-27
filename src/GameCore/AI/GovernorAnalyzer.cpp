#include "GameCore/AI/GovernorAnalyzer.hpp"
#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "au/GameCore/AI/GovernorAnalyzer.cpp.h"



namespace GameCore::AI {



// Linux XP2 RVA 0x2116b10
void GovernorAnalyzer::Execute(const uint32 nThreadID) {
    if (m_analyses && m_canUseGovernors) {
        for (auto& analysis : m_analyses->edit()) analysis.Evaluate();
        for (auto& promotion : m_promotionAnalyses->edit()) promotion.Evaluate();
    }
    m_isUpdated = true;
}



} // namespace GameCore::AI

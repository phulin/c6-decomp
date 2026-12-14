#pragma once

#include "XP2/Types.hpp"
#include "GameCore/DefinitionIndexLists.hpp"

namespace GameCore::AI {

// Native base: public Platform::Job
class GovernorAnalyzer {
public:
    // XP2 declaration 0x2116ad0
    GovernorAnalyzer();
    // XP2 declaration 0x2116b00
    // DWARF: void Initialize(GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs);
    void Initialize(GameCore::GovernorIndexList<GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs);
    // XP2 declaration 0x2116b10
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2119530
    virtual ~GovernorAnalyzer();
    // XP2 declaration 0x211dd70
    void ResetTurn();
private:
    GameCore::GovernorIndexList<GovernorAnalysis> * m_analyses;  // 0x28
    GameCore::GovernorPromotionIndexList<GovernorPromotionAnalysis> * m_promotionAnalyses;  // 0x30
    bool m_canUseGovernors;  // 0x38
    bool m_isUpdated;  // 0x39
};

} // namespace GameCore::AI

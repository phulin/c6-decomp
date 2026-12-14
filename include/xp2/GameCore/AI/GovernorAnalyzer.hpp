#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class GovernorAnalyzer {
public:
    // XP2 declaration 0x2116ad0
    GovernorAnalyzer();
    // XP2 declaration 0x2116b00
    // DWARF: void Initialize(GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs);
    void Initialize(xp2::Type<"GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis>"> & analyzers, xp2::Type<"GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis>"> & promotionAnalyzers, bool canUseGovs);
    // XP2 declaration 0x2116b10
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x2119530
    virtual ~GovernorAnalyzer();
    // XP2 declaration 0x211dd70
    void ResetTurn();
private:
    xp2::Type<"GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis>"> * m_analyses;  // 0x28
    xp2::Type<"GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis>"> * m_promotionAnalyses;  // 0x30
    bool m_canUseGovernors;  // 0x38
    bool m_isUpdated;  // 0x39
};

} // namespace xp2::GameCore::AI

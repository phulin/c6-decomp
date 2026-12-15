#pragma once
#include "Platform/Job.hpp"

#include "XP2/Types.hpp"
#include "GameCore/DefinitionIndexLists.hpp"

namespace GameCore::AI {

class GovernorAnalyzer : public Platform::Job {
    friend struct GovernorsTest;
public:
    GovernorAnalyzer();
    // DWARF: void Initialize(GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs);
    void Initialize(GameCore::GovernorIndexList<GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs);
    void Execute(uint32_t nThreadID) override;
    ~GovernorAnalyzer() override;
    void ResetTurn();
private:
    GameCore::GovernorIndexList<GovernorAnalysis> * m_analyses;  // 0x28
    GameCore::GovernorPromotionIndexList<GovernorPromotionAnalysis> * m_promotionAnalyses;  // 0x30
    bool m_canUseGovernors;  // 0x38
    bool m_isUpdated;  // 0x39
};

} // namespace GameCore::AI

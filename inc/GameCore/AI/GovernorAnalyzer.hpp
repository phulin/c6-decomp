#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Governor; }
namespace GameCore::Definition { class GovernorPromotion; }

#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/AI/GovernorPromotionAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetGovernorDefinitions.hpp"
#include "GameCore/Definitions/GetGovernorPromotionDefinitions.hpp"
#include "GameCore/IndexList.hpp"
#include "Platform/Job.hpp"
#include "uint32.hpp"

namespace GameCore::AI {

class GovernorAnalyzer : public ::Platform::Job {
    GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> * m_analyses;
    GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> * m_promotionAnalyses;
    bool m_canUseGovernors;
    bool m_isUpdated;
public:
    // XP2 declaration 0x2116ad0
    GovernorAnalyzer();
    // XP2 declaration 0x2116b00
    void Initialize(GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void> & analyzers, GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void> & promotionAnalyzers, bool canUseGovs);
    // XP2 declaration 0x2116b10
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x211dd70
    void ResetTurn();
    bool IsUpdated() const;
};

} // namespace GameCore::AI

#include "GameCore/AI/GameCollectionAnalysis.hpp"
#include "GameCore/AI/GameEffectAnalysis.hpp"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GameRequirementSetAnalyzer.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Utilities/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e7d60
bool GameEffectAnalyzer::InitializeModifierAnalysis(
    const GameEffects::ModifierDefinitionReference& mod,
    GameCore::AI::ModifierAnalyzer& analyzer) {
    auto* game = GameCore::Context::Globals::GetGame();
    auto* gameEffects = game->GetGameEffects();
    GameEffects::CollectionTypeId collectionTypeId{};
    GameEffects::EffectTypeId effectTypeId{};
    if (gameEffects) {
        const auto& modifierSystem = gameEffects->GetModifierSystem();
        if (modifierSystem.GetDynamicModifierDetails(
                mod->GetTypeId(), collectionTypeId, effectTypeId)) {
            const auto& requirementSystem = gameEffects->GetRequirementSystem();
            using EffectAnalyzers = decltype(m_effectAnalyzers);
            auto& effectAnalyzers = static_cast<EffectAnalyzers::_Mybase&>(m_effectAnalyzers);
            const auto effectFcn = effectAnalyzers.find(effectTypeId);
            const auto effectEnd = effectAnalyzers.end();
            analyzer.EffectAnalyzer = effectFcn != effectEnd ? effectFcn->second : nullptr;

            using CollectionAnalyzers = decltype(m_collectionAnalyzers);
            auto& collectionAnalyzers =
                static_cast<CollectionAnalyzers::_Mybase&>(m_collectionAnalyzers);
            const auto collectionFcn = collectionAnalyzers.find(collectionTypeId);
            const auto collectionEnd = collectionAnalyzers.end();
            analyzer.CollectionAnalyzer = collectionFcn != collectionEnd
                ? collectionFcn->second : nullptr;

            auto subjectRequirementSet =
                requirementSystem.GetRequirementSetDefinition(mod->GetSubjectRequirementSetId());
            if (subjectRequirementSet) {
                auto requirementSetHash =
                    GameCore::Utilities::MakeHash(subjectRequirementSet->GetId().c_str());
                analyzer.SubjectRequirementHash = requirementSetHash;
                using RequirementSetAnalyzers = decltype(m_requirementSetAnalyzers);
                auto& requirementSetAnalyzers =
                    static_cast<RequirementSetAnalyzers::_Mybase&>(m_requirementSetAnalyzers);
                const auto reqSetFcn = requirementSetAnalyzers.find(requirementSetHash);
                if (reqSetFcn == requirementSetAnalyzers.end()) {
                    requirementSetAnalyzers.emplace(
                        requirementSetHash,
                        GameCore::AI::GameRequirementSetAnalyzer(
                            subjectRequirementSet, m_requirementAnalyzers));
                }
            }

            analyzer.ModifierId = mod->GetId();
            if (analyzer.EffectAnalyzer && analyzer.CollectionAnalyzer) {
                analyzer.EffectAnalyzerData =
                    analyzer.EffectAnalyzer->InitializeData(mod->GetArguments());
                if (analyzer.EffectAnalyzerData) return true;
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x20e7f70
bool GameEffectAnalyzer::AnalyzeModifier(
    GameCore::AI::GameModifierAnalysis& analysis,
    const GameCore::AI::ModifierAnalyzer& analyzer,
    GameCore::AI::AiMapChanges& changes) {
    if (analysis.AnalysisDepth++ <= 2) {
        bool successfulAnalysis = false;
        if (analyzer.EffectAnalyzer && analyzer.CollectionAnalyzer) {
            analysis.ExpectedBonusValue = 0;
            analysis.ExpectedTurnsToMeet = 0;
            analyzer.CollectionAnalyzer->Reset(analysis);

            using RequirementSetAnalyzers = decltype(m_requirementSetAnalyzers);
            const auto& reqSetAnalyzers = static_cast<const RequirementSetAnalyzers::_Mybase&>(
                GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                    .m_requirementSetAnalyzers);
            int collectionCount = 0;
            const int MAX_SUBJECTS_FOR_EFFECT = 50;
            while (analyzer.CollectionAnalyzer->GetNext(analysis) &&
                   collectionCount++ <= MAX_SUBJECTS_FOR_EFFECT) {
                const auto reqSetAnalyzer = reqSetAnalyzers.find(analyzer.SubjectRequirementHash);
                const bool hasFoundMatch = reqSetAnalyzer != reqSetAnalyzers.end();
                if (!hasFoundMatch || reqSetAnalyzer->second.MeetsRequirements(analysis, changes)) {
                    analyzer.EffectAnalyzer->Analyze(analysis, analyzer.EffectAnalyzerData, changes);
                    successfulAnalysis = true;
                }
            }

            if (!successfulAnalysis) {
                analyzer.EffectAnalyzer->AnalyzeDefault(analysis, analyzer.EffectAnalyzerData);
            }
            analyzer.CollectionAnalyzer->ClearCollection(analysis);
            successfulAnalysis = true;
        }
        --analysis.AnalysisDepth;
        return successfulAnalysis;
    }
    return false;
}

} // namespace GameCore::AI

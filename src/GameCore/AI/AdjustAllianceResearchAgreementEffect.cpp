#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAllianceResearchAgreementEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAllianceResearchAgreementEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbfe0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAllianceResearchAgreementEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    AllianceResearchData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8812, 0x33, 0) AllianceResearchData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20dc0d0
bool AdjustAllianceResearchAgreementEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceResearchData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    const TechTypes stolenTech =
        analysis.Player->GetTechs().FindBestTechtoStealFromPlayer(analysis.Opponent);
    if (stolenTech != static_cast<TechTypes>(-1)) {
        const FixedPoint fullTechValue = ValueManager::Value(
            stolenTech, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn + data->m_Amount, analysis.TimeHorizon,
            *analysis.Player, nullptr);
        analysis.ExpectedBonusValue +=
            (fullTechValue * FixedPoint{0.5f}).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

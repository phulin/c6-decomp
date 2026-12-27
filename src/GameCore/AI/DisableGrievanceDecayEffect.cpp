#include "FixedPointT.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/DisableGrievanceDecayEffect.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/DisableGrievanceDecayEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d17f0
GameCore::AI::GameEffectAnalysis::AnalysisData * DisableGrievanceDecayEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrievanceDecayData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Disable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5870, 0x33, 0) GrievanceDecayData;
    data->m_disable = value;
    return data;
}

// Linux XP2 RVA 0x20d18c0
bool DisableGrievanceDecayEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!analysis.Player) return true;

    int totalGrievancesGenerated = 0;
    for (const auto* major : Player::Manager::GetInstance().GetAliveMajors()) {
        if (major->GetID() == analysis.Player->GetID()) continue;
        totalGrievancesGenerated +=
            major->GetDiplomacy().GetGrievancesFromPlayer(analysis.Player->GetID());
    }

    if (totalGrievancesGenerated > 0 &&
        static_cast<const GrievanceDecayData*>(baseData)->m_disable) {
        FixedPoint value = ValueManager::NormalizePseudoYields(
            FixedPoint{totalGrievancesGenerated}, PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, analysis.Player,
            static_cast<PlayerTypes>(-1));
        value = ValueManager::DiscountFixedAmount(
            value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

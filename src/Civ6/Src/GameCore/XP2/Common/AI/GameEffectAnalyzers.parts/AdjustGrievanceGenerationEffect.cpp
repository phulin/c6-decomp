#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustGrievanceGenerationEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c8330
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustGrievanceGenerationEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrievanceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7021, 0x33, 0) GrievanceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c8420
bool AdjustGrievanceGenerationEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const GrievanceData*>(baseData);
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    if (analysis.Player->GetID() == analysis.Opponent) {
        const auto& diplo = analysis.Player->GetDiplomacy();
        FixedPoint runningGrievances{0};
        if (data->m_amount > 0) {
            for (const auto& majorId : Player::Manager::GetInstance().GetAliveMajorIDs()) {
                runningGrievances += FixedPoint{diplo.GetGrievancesFromPlayer(majorId)};
            }
        }

        if (runningGrievances > FixedPoint{0}) {
            FixedPoint grievances = ValueManager::NormalizePseudoYields(
                runningGrievances.ScaleByPercentage(FixedPoint{data->m_amount}, nullptr),
                PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, analysis.Player,
                static_cast<PlayerTypes>(-1));
            const FixedPoint value = ValueManager::DiscountFixedAmount(
                grievances, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
            grievances = value;
            analysis.ExpectedBonusValue += grievances.AsInt();
        }
    } else {
        const auto& opponent = Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        const auto& diplo = opponent.GetDiplomacy();
        if (data->m_amount < 0) {
            const int grievancesFromPlayer = diplo.GetGrievancesFromPlayer(analysis.Player->GetID());
            const FixedPoint grievances{grievancesFromPlayer};
            FixedPoint normalized = ValueManager::NormalizePseudoYields(
                grievances.ScaleByPercentage(FixedPoint{data->m_amount}, nullptr),
                PSEUDOYIELD_DIPLOMATIC_GRIEVANCE, analysis.Player,
                static_cast<PlayerTypes>(-1));
            const FixedPoint value = ValueManager::DiscountFixedAmount(
                normalized, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
            normalized = value;
            analysis.ExpectedBonusValue += normalized.AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

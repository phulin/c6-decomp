#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustAlliancePlayerStrengthEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustAlliancePlayerStrengthEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbdb0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustAlliancePlayerStrengthEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8773, 0x33, 0) AllianceStrengthData;
    data->m_Amount = amount;
    return data;
}

// Linux XP2 RVA 0x20dbea0
bool AdjustAlliancePlayerStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const AllianceStrengthData*>(baseData);
    if (!analysis.Unit || analysis.Unit1 == UnitTypes::NO_UNIT || analysis.Count <= 0) return true;

    const auto& opposingUnit = Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (opposingUnit->GetCombat() <= 0) return true;

    const float count = static_cast<float>(analysis.Count);
    const float strength = analysis.Unit->GetCombat(false) +
        Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_Amount -
        opposingUnit->GetCombat();
    const float adjustedStrength = 0.0f > strength ? 0.0f :
        analysis.Unit->GetCombat(false) +
            Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_Amount -
            opposingUnit->GetCombat();
    analysis.ExpectedBonusValue += static_cast<int>(adjustedStrength * count);
    return true;
}

} // namespace GameCore::AI

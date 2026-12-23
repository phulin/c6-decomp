#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustGreatPersonBonusEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c86e0
GameEffectAnalysis::AnalysisData* AdjustGreatPersonBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto bonus = processor.GetStringValue("BonusType", nullptr);
    if (!amount || bonus.empty()) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3550, 0x33, 0) GpBonusData;
    data->m_percentageBonus = float(amount) * 0.01f;
    data->m_bonusType = GovernmentBonusTypes(Utilities::MakeHash(bonus.c_str()));
    return data;
}

} // namespace GameCore::AI

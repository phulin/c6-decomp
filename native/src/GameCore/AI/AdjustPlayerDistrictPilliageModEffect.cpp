#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerDistrictPilliageModEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da2a0
GameEffectAnalysis::AnalysisData* AdjustPlayerDistrictPilliageModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8315, 0x33, 0) PillageModData;
    data->m_Amount = amount;
    return data;
}

} // namespace GameCore::AI

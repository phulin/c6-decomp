#include "GameCore/AI/AdjustUnitPropertyEffect.hpp"

#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cfb00
GameEffectAnalysis::AnalysisData* AdjustUnitPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto data = std::make_unique<UnitPropertyData>();
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data.release();
}

// Linux XP2 RVA 0x20cfc60
bool AdjustUnitPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20df380
AdjustUnitPropertyEffect::UnitPropertyData::UnitPropertyData() = default;

// Linux XP2 RVA 0x20e1b80
AdjustUnitPropertyEffect::UnitPropertyData::~UnitPropertyData() = default;

} // namespace GameCore::AI

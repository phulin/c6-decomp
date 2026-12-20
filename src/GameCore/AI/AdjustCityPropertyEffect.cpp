#include "GameCore/AI/AdjustCityPropertyEffect.hpp"

#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1f80
GameEffectAnalysis::AnalysisData* AdjustCityPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto data = std::make_unique<CityPropertyData>();
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data.release();
}

// Linux XP2 RVA 0x20c20e0
bool AdjustCityPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20dde50
AdjustCityPropertyEffect::CityPropertyData::CityPropertyData() = default;

// Linux XP2 RVA 0x20e1110
AdjustCityPropertyEffect::CityPropertyData::~CityPropertyData() = default;

} // namespace GameCore::AI

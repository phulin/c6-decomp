#include "GameCore/AI/AdjustPlayerPropertyEffect.hpp"

#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca530
GameEffectAnalysis::AnalysisData* AdjustPlayerPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!amount || key.empty()) return nullptr;
    auto data = std::make_unique<PlayerPropertyData>();
    data->m_amount = amount;
    data->m_key = Utilities::MakeHash(key.c_str());
    return data.release();
}

// Linux XP2 RVA 0x20ca690
bool AdjustPlayerPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

// Linux XP2 RVA 0x20deb80
AdjustPlayerPropertyEffect::PlayerPropertyData::PlayerPropertyData() = default;

// Linux XP2 RVA 0x20e1750
AdjustPlayerPropertyEffect::PlayerPropertyData::~PlayerPropertyData() = default;

} // namespace GameCore::AI

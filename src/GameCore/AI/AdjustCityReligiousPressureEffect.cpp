#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityReligiousPressureEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/AdjustCityReligiousPressureEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c2280
GameEffectAnalysis::AnalysisData* AdjustCityReligiousPressureEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    CityReligionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4346, 0x33, 0) CityReligionData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20c23c0
bool AdjustCityReligiousPressureEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* const data = static_cast<const CityReligionData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;
    if (analysis.Player->GetReligiousAI().GetFavoredReligion() == GameCore::ReligionTypes(-1))
        return true;
    if (analysis.City->GetReligion().GetMajorityReligion() !=
        analysis.Player->GetReligiousAI().GetFavoredReligion()) return true;

    analysis.ExpectedBonusValue +=
        (data->m_amount * analysis.City->GetReligion().GetPressureFromCity()).AsInt();
    return true;
}

} // namespace GameCore::AI

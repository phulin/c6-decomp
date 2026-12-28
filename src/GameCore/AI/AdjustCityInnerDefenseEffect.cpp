#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityInnerDefenseEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityInnerDefenseEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1590
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityInnerDefenseEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    InnerDefenseData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4299, 0x33, 0) InnerDefenseData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c1680
bool AdjustCityInnerDefenseEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges &) const {
    if (!baseData) return false;
    if (analysis.City && analysis.City->GetDistrict().GetAttackStrength(false) > FixedPointT<8>(0) &&
        analysis.City->GetDistrict().GetDefenseStrength(false).AsInt() > 0) {
        analysis.ExpectedBonusValue += static_cast<const InnerDefenseData *>(baseData)->m_amount;
    }
    return true;
}

} // namespace GameCore::AI

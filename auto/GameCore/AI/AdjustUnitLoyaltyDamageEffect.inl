#pragma once
#include "GameCore/AI/AdjustUnitLoyaltyDamageEffect.hpp"
#include "Platform/Memory.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustUnitLoyaltyDamageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DamageData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4843, 0x33, 0) DamageData;
        data->m_amount = amount;
    }
    return data;
}
}

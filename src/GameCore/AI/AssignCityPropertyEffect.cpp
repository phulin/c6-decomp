#include "String/BasicT.inl"
#include "Platform/Memory.hpp"
#include "GameCore/AI/AssignCityPropertyEffect.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AssignCityPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0a50
GameEffectAnalysis::AnalysisData* AssignCityPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (value.empty() || key.empty()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5671, 0x33, 0) PropertyData;
    data->m_key = Utilities::MakeHash(key.c_str());
    data->m_value = value.c_str();

    const auto removeValue = processor.GetStringValue("RemoveValue", nullptr);
    data->m_removeValue = removeValue.c_str();
    return data;
}

// Linux XP2 RVA 0x20d0c80
bool AssignCityPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

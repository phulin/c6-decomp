#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AssignCityPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0a50
GameEffectAnalysis::AnalysisData* AssignCityPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5671, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d0c80
bool AssignCityPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AssignDistrictPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0c90
GameEffectAnalysis::AnalysisData* AssignDistrictPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5701, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();
        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d0ec0
bool AssignDistrictPropertyEffect::Analyze(
    GameModifierAnalysis&, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AssignGamePropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0ed0
GameEffectAnalysis::AnalysisData* AssignGamePropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5791, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d1100
bool AssignGamePropertyEffect::Analyze(
    GameModifierAnalysis&, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AssignPlayerPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1110
GameEffectAnalysis::AnalysisData* AssignPlayerPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5761, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d1340
bool AssignPlayerPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AssignUnitPropertyEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d1350
GameEffectAnalysis::AnalysisData* AssignUnitPropertyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto value = processor.GetStringValue("Value", nullptr);
    const auto key = processor.GetStringValue("Key", nullptr);
    if (!value.empty() && !key.empty()) {
        auto* data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5791, 0x33, 0) PropertyData;
        data->m_key = Utilities::MakeHash(key.c_str());
        data->m_value = value.c_str();

        data->m_removeValue = processor.GetStringValue("RemoveValue", nullptr).c_str();
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d1580
bool AssignUnitPropertyEffect::Analyze(
    GameModifierAnalysis&, const AnalysisData* baseData, AiMapChanges&) const {
    return baseData != nullptr;
}

} // namespace GameCore::AI

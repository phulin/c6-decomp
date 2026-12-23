#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityIgnoreStrategicsEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1300
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityIgnoreStrategicsEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    IgnoreData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool amount = processor.GetBooleanValue("Ignore", false);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1441, 0x33, 0) IgnoreData;
    data->m_shouldIgnore = amount;
    return data;
}

} // namespace GameCore::AI

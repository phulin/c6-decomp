#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerReligiousTourismEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerReligiousTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Enable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3854, 0x33, 0) TourismData;
    data->m_enable = value;
    return data;
}

} // namespace GameCore::AI

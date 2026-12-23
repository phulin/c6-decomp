#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustSeeThroughEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce8f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustSeeThroughEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5084, 0x33, 0) AnalysisData;
}

} // namespace GameCore::AI

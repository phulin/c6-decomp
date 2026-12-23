#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitTerrainEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ce260
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitTerrainEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    // Linux XP2 RVA 0x20df110
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4992, 0x33, 0) GameEffectAnalysis::AnalysisData;
}

} // namespace GameCore::AI

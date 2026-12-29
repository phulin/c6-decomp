#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "au/GameCore/AI/AdjustParadropEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cec00
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustParadropEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5144, 0x33, 0) ParadropData;
    data->m_paradrop = processor.GetBooleanValue("CanDrop", false);
    return data;
}

// Linux XP2 RVA 0x20cecc0
bool AdjustParadropEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ParadropData*>(baseData);
    if (!data) return false;

    if (analysis.Unit1 != UnitTypes::NO_UNIT && analysis.Player && data->m_paradrop && analysis.Unit) {
        const int baseMovement = 9 - Definitions::GetUnitDefinitions()
            .At(static_cast<unsigned int>(analysis.Unit1))->GetBaseMoves();
        const float movementFactor = static_cast<float>(baseMovement) * 0.33f;
        const FixedPoint cost =
            static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * movementFactor;
        analysis.ExpectedBonusValue += ValueManager::NormalizePseudoYields(
            cost, GameCore::PSEUDOYIELD_UNIT_COMBAT, nullptr, static_cast<PlayerTypes>(-1)).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

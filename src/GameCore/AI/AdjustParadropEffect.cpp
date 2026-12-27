#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustParadropEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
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

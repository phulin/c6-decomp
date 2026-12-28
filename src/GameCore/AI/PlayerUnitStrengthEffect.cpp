#include "Platform/Memory.hpp"
#include "GameCore/AI/PlayerUnitStrengthEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/PlayerUnitStrengthEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca9d0
GameEffectAnalysis::AnalysisData* PlayerUnitStrengthEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    UnitCombatStrengthData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4045, 0x33, 0) UnitCombatStrengthData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20caac0
bool PlayerUnitStrengthEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const auto* data = static_cast<const UnitCombatStrengthData*>(baseData);
    if (!analysis.Unit) return true;
    if (analysis.Unit1 == static_cast<UnitTypes>(-1)) return true;
    if (analysis.Count <= 0) return true;

    const auto& opposingUnit =
        Definitions::GetUnitDefinitions().At(unsigned(analysis.Unit1));
    if (opposingUnit->GetCombat() <= 0) return true;

    const float adjustedStrength =
        0.0f > (analysis.Unit->GetCombat(false) +
                Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_amount -
                opposingUnit->GetCombat())
            ? 0.0f
            : analysis.Unit->GetCombat(false) +
                  Context::Globals::GetParameters()->COMBAT_POWER_SCALING() * data->m_amount -
                  opposingUnit->GetCombat();
    const int currentBonus = static_cast<int>(adjustedStrength * static_cast<float>(analysis.Count));
    const int cappedBonus = currentBonus < 11 ? currentBonus : 10;
    analysis.ExpectedBonusValue = analysis.ExpectedBonusValue >= cappedBonus
        ? analysis.ExpectedBonusValue
        : cappedBonus;
    return true;
}

} // namespace GameCore::AI

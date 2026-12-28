#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustSpyBonusEffect.hpp"
#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/AdjustSpyBonusEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d8f90
GameEffectAnalysis::AnalysisData* AdjustSpyBonusEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    SpyBonusData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool offense = processor.GetBooleanValue("Offense", true);
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            7989, 0x33, 0) SpyBonusData;
        data->m_Offense = offense;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d90c0
bool AdjustSpyBonusEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const SpyBonusData*>(baseData);
    if (!data) return false;
    if (analysis.Player) {
        const auto* spyID = Definitions::GetUnitDefinitions().Find(
            Utilities::MakeHash("UNIT_SPY"));
        if (!spyID) return false;

        const int numSpies = analysis.Player->GetUnits().GetNumUnitsOfType(
            static_cast<UnitTypes>(spyID->GetCollectionIndex()));
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                FixedPoint{float(numSpies * data->m_Amount) * 0.05f},
                GameCore::PSEUDOYIELD_UNIT_SPY, analysis.Player,
                static_cast<GameCore::PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI

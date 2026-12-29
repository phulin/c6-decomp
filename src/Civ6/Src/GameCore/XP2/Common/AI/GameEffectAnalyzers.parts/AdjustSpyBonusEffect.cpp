#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitMaintenanceDiscount.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitMaintenanceDiscount.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cedd0
GameEffectAnalysis::AnalysisData* AdjustUnitMaintenanceDiscount::InitializeData(const GameEffects::ArgumentList& arguments) const {
    MaintenanceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5178, 0x33, 0) MaintenanceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ceec0
bool AdjustUnitMaintenanceDiscount::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const MaintenanceData*>(baseData);
    if (!data) return false;
    if (analysis.Player) {
        const auto& unitDefs = GameCore::Definitions::GetUnitDefinitions();
        FixedPoint amountSaved(0);
        for (const GameCore::Unit::Instance& unit : analysis.Player->GetUnits().GetList()) {
            amountSaved += FixedPoint{data->m_amount <
                    unitDefs.At(static_cast<unsigned int>(unit.GetType()))->GetMaintenance()
                ? data->m_amount
                : unitDefs.At(static_cast<unsigned int>(unit.GetType()))->GetMaintenance()};
        }
        amountSaved = ValueManager::NormalizeYields(amountSaved, GameCore::YIELD_GOLD, nullptr);
        const FixedPoint value =
            ValueManager::DiscountIncomeStream(
                amountSaved, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
            ValueManager::DiscountIncomeStream(
                amountSaved, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

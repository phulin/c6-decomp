#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "GameCore/AI/AdjustUnitMaintenanceDiscount.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/Definition/Unit.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cedd0
GameEffectAnalysis::AnalysisData* AdjustUnitMaintenanceDiscount::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<MaintenanceData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20ceec0
bool AdjustUnitMaintenanceDiscount::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const MaintenanceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto& units = Definitions::GetUnitDefinitions();
    FixedPoint savings{0};
    for (const auto& [id, unit] : analysis.Player->GetUnits()->GetList()) {
        const int cost = units.At(unit.GetType())->GetMaintenance();
        savings += FixedPoint{std::min(cost, data->m_amount)};
    }
    const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
    Simulation::YieldAnalysis::AddStream(analysis, savings, gold);
    return true;
}

// Linux XP2 RVA 0x20df1e0
AdjustUnitMaintenanceDiscount::MaintenanceData::MaintenanceData() = default;

// Linux XP2 RVA 0x20e1ae0
AdjustUnitMaintenanceDiscount::MaintenanceData::~MaintenanceData() = default;

} // namespace GameCore::AI

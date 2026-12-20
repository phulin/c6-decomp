#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitSpyOperationTimeEffect.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20db050
GameEffectAnalysis::AnalysisData* AdjustUnitSpyOperationTimeEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto operation = processor.GetDefinitionIndex("OperationType",
        Definitions::GetUnitOperationDefinitions(), UINT32_MAX);
    if (!amount || operation == UINT32_MAX) return nullptr;
    auto data = std::make_unique<OperationData>();
    data->m_Amount = amount;
    data->opType = UnitOperationTypes(operation);
    return data.release();
}

// Linux XP2 RVA 0x20db180
bool AdjustUnitSpyOperationTimeEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const OperationData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || int(data->opType) == -1) return true;
    const auto operation = Simulation::TeleportOperations::GetOperation(analysis.Unit->GetEspionage());
    const float weight = operation == int(data->opType) ? 1.0f : 0.5f;
    const FixedPoint amount{float(data->m_Amount) * weight * 0.01f};
    const auto type = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_UNIT_SPY");
    const auto* owner = Context::Globals::GetMap()->game.GetPlayer(analysis.Unit->GetOwner());
    const auto normalized = ValueManager::NormalizePseudoYields(amount, PseudoYieldTypes(type), owner, PlayerTypes{-1});
    const auto value = ValueManager::DiscountFixedAmount(normalized, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0aa0
AdjustUnitSpyOperationTimeEffect::OperationData::OperationData() = default;

// Linux XP2 RVA 0x20e2a70
AdjustUnitSpyOperationTimeEffect::OperationData::~OperationData() = default;

} // namespace GameCore::AI

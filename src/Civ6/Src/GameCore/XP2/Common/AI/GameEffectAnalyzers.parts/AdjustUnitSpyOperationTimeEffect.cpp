#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitSpyOperationTimeEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SPY;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20db050
GameEffectAnalysis::AnalysisData* AdjustUnitSpyOperationTimeEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    OperationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto operation = processor.GetDefinitionIndex("OperationType",
        Definitions::GetUnitOperationDefinitions(), UINT32_MAX);
    if (!amount || operation == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8555, 0x33, 0) OperationData;
    data->m_Amount = amount;
    data->opType = UnitOperationTypes(operation);
    return data;
}

// Linux XP2 RVA 0x20db180
bool AdjustUnitSpyOperationTimeEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const OperationData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && data->opType != static_cast<GameCore::UnitOperationTypes>(-1)) {
        const bool isOperation = analysis.Unit->GetEspionage().GetOperation() == data->opType;
        const FixedPoint expectedValue = ValueManager::NormalizePseudoYields(
            FixedPoint{float(data->m_Amount) * (isOperation ? 1.0f : 0.5f) * 0.01f},
            GameCore::PSEUDOYIELD_UNIT_SPY,
            &GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Unit->GetOwner()),
            static_cast<GameCore::PlayerTypes>(-1));
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

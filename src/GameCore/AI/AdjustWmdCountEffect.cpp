#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustWmdCountEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/WMD.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustWmdCountEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0450
GameEffectAnalysis::AnalysisData* AdjustWmdCountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    WmdData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("Type", Definitions::GetWMDDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5546, 0x33, 0) WmdData;
    data->m_amount = amount;
    data->m_bombType = WMDTypes(type);
    return data;
}

// Linux XP2 RVA 0x20d0580
bool AdjustWmdCountEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const WmdData* data = static_cast<const WmdData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Player->GetWMDs().GetAllWMDCounts() > 2) return true;

    const int blastRadius = Definitions::GetWMDDefinitions()
        .At(static_cast<unsigned int>(data->m_bombType))->GetBlastRadius();
    FixedPoint bombValue = ValueManager::NormalizePseudoYields(
        FixedPoint{blastRadius * blastRadius}, GameCore::PSEUDOYIELD_NUCLEAR_WEAPON,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const int numWmds = analysis.Player->GetWMDs().GetAllWMDCounts();
    bombValue /= FixedPoint{(numWmds + 1) * (numWmds + 1)};

    analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
        bombValue * FixedPoint{data->m_amount}, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon).AsInt();
    return true;
}

} // namespace GameCore::AI

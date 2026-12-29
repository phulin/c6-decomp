#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_WMD.parts/WMD.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

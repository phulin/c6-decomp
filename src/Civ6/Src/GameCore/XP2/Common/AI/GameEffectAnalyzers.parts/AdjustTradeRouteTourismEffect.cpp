#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustTradeRouteTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9670
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustTradeRouteTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6072, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d9760
bool AdjustTradeRouteTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    for (GameCore::Player::Instance* majorCiv :
         GameCore::Context::Globals::GetGame()->GetPlayerManager().GetAliveMajors()) {
        if (!GameCore::Trade::Manager::Get().HasAnyRoute(
                analysis.Player->GetID(), majorCiv->GetID())) continue;

        const FixedPoint tourismAmount = analysis.Player->GetCulture().ComputeTourismOn(majorCiv->GetID());
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizePseudoYields(
                tourismAmount * FixedPoint{data->m_amount} * FixedPoint{0.01f},
                GameCore::PSEUDOYIELD_TOURISM, analysis.Player, static_cast<GameCore::PlayerTypes>(-1)),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

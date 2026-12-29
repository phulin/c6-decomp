#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "au/GameCore/AI/AdjustPlayerReligiousTourismEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9ed0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerReligiousTourismEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TourismData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const bool value = processor.GetBooleanValue("Enable", false);
    if (!value) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3854, 0x33, 0) TourismData;
    data->m_enable = value;
    return data;
}

// Linux XP2 RVA 0x20c9fa0
bool AdjustPlayerReligiousTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    int religiousTourism = 0;
    for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
        religiousTourism += city.GetCulture().GetReligiousTourism();
    }

    const FixedPoint income = ValueManager::NormalizePseudoYields(
        FixedPoint{float(religiousTourism) * 0.5f}, GameCore::PSEUDOYIELD_TOURISM,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerTradeRouteFavorEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca0f0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerTradeRouteFavorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8455, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca1e0
bool AdjustPlayerTradeRouteFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;

    if (analysis.Player && analysis.Opponent != static_cast<PlayerTypes>(-1) &&
        analysis.Player->GetID() != analysis.Opponent) {
        const auto& tradeManager = GameCore::Trade::Manager::Get();
        const int routesToOpponent = tradeManager.CountOutgoingRoutesTo(
            analysis.Player->GetID(), analysis.Opponent);
        const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
            ValueManager::NormalizePseudoYields(
                FixedPoint{routesToOpponent}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
                analysis.Player, static_cast<PlayerTypes>(-1)) * FixedPoint{data->m_amount},
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += discounted.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerTradeRoutePlunderFavorEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca300
GameEffectAnalysis::AnalysisData* AdjustPlayerTradeRoutePlunderFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    TradeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3928, 0x33, 0) TradeData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca3f0
bool AdjustPlayerTradeRoutePlunderFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;
    if (analysis.Player->GetID() == analysis.Opponent) return true;

    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizePseudoYields(
            FixedPoint{Player::Manager::GetInstance()
                .GetPlayer(analysis.Opponent).GetTrade().CountOutgoingRoutes()},
            GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR, analysis.Player, static_cast<PlayerTypes>(-1)) *
            FixedPoint{data->m_amount} / FixedPoint{2},
        FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

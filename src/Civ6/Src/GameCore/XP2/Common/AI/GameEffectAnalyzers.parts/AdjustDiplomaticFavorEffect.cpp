#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomaticFavorEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c74b0
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3245, 0x33, 0) PlayerFavorData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c75a0
bool AdjustDiplomaticFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const PlayerFavorData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const FixedPoint value = ValueManager::NormalizePseudoYields(
        FixedPoint{data->m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto discounted = ValueManager::DiscountTimedIncomeStream(
        value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomaticFavorPerTurnEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7670
GameEffectAnalysis::AnalysisData* AdjustDiplomaticFavorPerTurnEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3272, 0x33, 0) FavorPerTurnData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c7760
bool AdjustDiplomaticFavorPerTurnEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;

    const auto& data = *static_cast<const FavorPerTurnData*>(baseData);
    const auto income = ValueManager::NormalizePseudoYields(
        FixedPoint{data.m_amount}, GameCore::PSEUDOYIELD_DIPLOMATIC_FAVOR,
        analysis.Player, static_cast<PlayerTypes>(-1));
    const auto value = ValueManager::DiscountIncomeStream(
                           income, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
                       ValueManager::DiscountIncomeStream(
                           income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDiplomaticPointsEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7870
GameEffectAnalysis::AnalysisData* AdjustDiplomaticPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6402, 0x33, 0) DiploPointsData;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = processor.GetNumericValue("Amount", 0).AsInt();
    return data;
}

// Linux XP2 RVA 0x20c7960
bool AdjustDiplomaticPointsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DiploPointsData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == static_cast<PlayerTypes>(-1)) return true;

    const int required = Context::Globals::GetGame()->GetParameters().DIPLOMATIC_VICTORY_POINTS_REQUIRED();
    const FixedPointT<8> baseValue = ValueManager::NormalizePseudoYields(
        FixedPoint{1}, GameCore::PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT,
        analysis.Player, static_cast<PlayerTypes>(-1));

    if (analysis.Player->GetID() == analysis.Opponent) {
        if (data->m_amount > 0) {

            analysis.ExpectedBonusValue +=
                ((baseValue * FixedPoint{2}) * FixedPoint{data->m_amount}).AsInt();

            int delta = static_cast<int>(static_cast<unsigned>(required) -
                static_cast<unsigned>(analysis.Player->GetStats().GetDiplomaticVictoryPoints().Value().AsInt()) -
                static_cast<unsigned>(data->m_amount));
            delta = std::max(delta, 1);
            analysis.ExpectedBonusValue += (baseValue * FixedPoint{required} /
                FixedPoint{static_cast<int>(static_cast<unsigned>(delta) * static_cast<unsigned>(delta))}).AsInt();
        }
    } else if (data->m_amount < 0) {

        const auto& opponent = Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        const int opponentPoints = opponent.GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
        analysis.ExpectedBonusValue -= (baseValue * FixedPoint{data->m_amount}).AsInt();
        int delta = static_cast<int>(static_cast<unsigned>(required) -
            static_cast<unsigned>(opponentPoints) + static_cast<unsigned>(data->m_amount));
        delta = std::max(delta, 1);

        ::Types::Vector<const Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> activeEmergencies;
        Emergency::Manager::Get().GetCurrentEmergencies(activeEmergencies);
        for (const Emergency::Instance* curEmergency : activeEmergencies) {
            if (curEmergency->IsPlayerInTopScoreBracket(analysis.Opponent)) {
                delta = static_cast<int>(static_cast<unsigned>(delta) - 1u);
                delta = std::max(delta, 1);
            }
        }

        analysis.ExpectedBonusValue += (baseValue * FixedPoint{required} /
            FixedPoint{static_cast<int>(static_cast<unsigned>(delta) * static_cast<unsigned>(delta))}).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

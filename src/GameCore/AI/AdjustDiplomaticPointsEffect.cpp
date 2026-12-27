#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDiplomaticPointsEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "TrackedValue.inl"
#include "Types/Vector.inl"
#include "GameEffects/ArgumentProcessor.inl"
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
        3300, 0x33, 0) DiploPointsData;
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
            delta = std::max(1, delta);
            analysis.ExpectedBonusValue += (baseValue * FixedPoint{required} /
                FixedPoint{static_cast<int>(static_cast<unsigned>(delta) * static_cast<unsigned>(delta))}).AsInt();
        }
    } else if (data->m_amount < 0) {

        const auto& opponent = Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        const int opponentPoints = opponent.GetStats().GetDiplomaticVictoryPoints().Value().AsInt();
        analysis.ExpectedBonusValue -= (baseValue * FixedPoint{data->m_amount}).AsInt();
        int delta = static_cast<int>(static_cast<unsigned>(required) -
            static_cast<unsigned>(opponentPoints) + static_cast<unsigned>(data->m_amount));
        delta = std::max(1, delta);

        ::Types::Vector<const Emergency::Instance*, ::Types::LinearAlloc::Default<1, 0>> activeEmergencies;
        Emergency::Manager::Get().GetCurrentEmergencies(activeEmergencies);
        for (const Emergency::Instance* curEmergency : activeEmergencies) {
            if (curEmergency->IsPlayerInTopScoreBracket(analysis.Opponent)) {
                delta = static_cast<int>(static_cast<unsigned>(delta) - 1u);
                delta = std::max(1, delta);
            }
        }

        analysis.ExpectedBonusValue += (baseValue * FixedPoint{required} /
            FixedPoint{static_cast<int>(static_cast<unsigned>(delta) * static_cast<unsigned>(delta))}).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

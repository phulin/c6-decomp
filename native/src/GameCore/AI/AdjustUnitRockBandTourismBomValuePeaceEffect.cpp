#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustUnitRockBandTourismBomValuePeaceEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Tourism.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cfc70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitRockBandTourismBomValuePeaceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5411, 0x33, 0) RockBandPeaceData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20cfd60
bool AdjustUnitRockBandTourismBomValuePeaceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const RockBandPeaceData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;

    const uint unitHash = Utilities::MakeHash("UNIT_ROCK_BAND");
    const auto* const pUnitInfo = Definitions::GetUnitDefinitions().Find(unitHash);
    if (!pUnitInfo) return true;

    const FixedPoint xNumRockBands{analysis.Player->GetStats().GetNumUnitsOfType(
        static_cast<UnitTypes>(pUnitInfo->GetCollectionIndex()), MilitaryFormationTypes(0), false, false)};
    const TeamTypes ePlayerTeam = analysis.Player->GetTeam();
    int iTargets = 0;
    for (Player::Instance* const& majorCiv : Player::Manager::GetInstance().GetAliveMajors()) {
        const PlayerTypes eLoopPlayerId = majorCiv->GetID();
        const TeamTypes eLoopPlayerTeam = majorCiv->GetTeam();
        if (ePlayerTeam == eLoopPlayerTeam) continue;
        if (!analysis.Player->GetDiplomacy().HasMet(eLoopPlayerId)) continue;
        if (analysis.Player->GetCulture().IsDominantOver(eLoopPlayerId)) continue;
        if (majorCiv->GetDiplomacy().IsAtWarWithAnyMajorCiv()) continue;
        ++iTargets;
    }

    const FixedPoint xTargets{iTargets};
    const FixedPoint xMultiplier = xNumRockBands < xTargets ? xNumRockBands : xTargets;
    const FixedPoint xTourismWonders =
        FixedPoint{Rules::Tourism::GetTourismBombValueWonders()} * xMultiplier;
    const FixedPoint normalized = ValueManager::NormalizePseudoYields(
        FixedPoint{(xTourismWonders * FixedPoint{data->m_amount} / FixedPoint{100}).Ceil()},
        GameCore::PSEUDOYIELD_TOURISM, analysis.Player, PlayerTypes{-1});
    const FixedPoint discounted = ValueManager::DiscountTimedIncomeStream(
        normalized, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += discounted.AsInt();
    return true;
}

} // namespace GameCore::AI

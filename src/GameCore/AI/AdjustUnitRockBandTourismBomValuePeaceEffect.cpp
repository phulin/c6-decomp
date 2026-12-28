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
#include "au/GameCore/AI/AdjustUnitRockBandTourismBomValuePeaceEffect.cpp.h"

#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cfc70
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustUnitRockBandTourismBomValuePeaceEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    RockBandPeaceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3360, 0x33, 0) RockBandPeaceData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cfd60
bool AdjustUnitRockBandTourismBomValuePeaceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const RockBandPeaceData*>(baseData);

    if (analysis.Unit && analysis.Player) {
        uint unitHash = Utilities::MakeHash("UNIT_ROCK_BAND");
        const auto* const pUnitInfo = Definitions::GetUnitDefinitions().Find(unitHash);
        if (pUnitInfo) {
            FixedPoint xNumRockBands = analysis.Player->GetStats().GetNumUnitsOfType(
                static_cast<UnitTypes>(pUnitInfo->GetCollectionIndex()),
                MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false, false);
            int iTargets = 0;
            const TeamTypes ePlayerTeam = analysis.Player->GetTeam();

            for (const auto& majorCiv : Player::Manager::GetInstance().GetAliveMajors()) {
                const PlayerTypes eLoopPlayerId = majorCiv->GetID();
                const TeamTypes eLoopPlayerTeam = majorCiv->GetTeam();
                if (ePlayerTeam != eLoopPlayerTeam && analysis.Player->GetDiplomacy().HasMet(eLoopPlayerId)) {
                    if (!analysis.Player->GetCulture().IsDominantOver(eLoopPlayerId) &&
                        !majorCiv->GetDiplomacy().IsAtWarWithAnyMajorCiv()) {
                        ++iTargets;
                    }
                }
            }

            FixedPoint xMultiplier = std::min(FixedPoint{iTargets}, xNumRockBands);
            FixedPoint xTourismWonders = Rules::Tourism::GetTourismBombValueWonders();
            const int iScore = (xTourismWonders * xMultiplier * FixedPoint{data->m_amount} / FixedPoint{100}).Ceil();
            FixedPoint value = ValueManager::NormalizePseudoYields(
                iScore, GameCore::PSEUDOYIELD_TOURISM, analysis.Player, PlayerTypes::NO_PLAYER);
            analysis.ExpectedBonusValue += ValueManager::DiscountTimedIncomeStream(
                value, analysis.DiscountRate, analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

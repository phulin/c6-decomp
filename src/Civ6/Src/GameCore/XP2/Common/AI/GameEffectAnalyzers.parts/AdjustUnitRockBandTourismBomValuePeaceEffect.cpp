#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitSeaMovesEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0020
GameEffectAnalysis::AnalysisData* AdjustUnitSeaMovesEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    MoveData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5474, 0x33, 0) MoveData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d0110
bool AdjustUnitSeaMovesEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const MoveData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player && analysis.Unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
        float bonus = 0.0f;
        if (analysis.Unit->GetMaxMoves() > 0) {
            bonus = (static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.5f) * static_cast<float>(data->m_amount);
            bonus /= static_cast<float>(analysis.Unit->GetMaxMoves());
        }
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustUnitSightEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0250
GameEffectAnalysis::AnalysisData* AdjustUnitSightEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    SightData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5511, 0x33, 0) SightData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20d0340
bool AdjustUnitSightEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const SightData*>(baseData);
    if (!data) return false;

    if (analysis.Unit && analysis.Player) {
        const float bonus = static_cast<float>(analysis.Player->GetUnits().GetCost(analysis.Unit->GetType())) * 0.25f *
            static_cast<float>(data->m_amount) / static_cast<float>(analysis.Unit->GetSightRange());
        analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(FixedPoint{bonus}, YIELD_PRODUCTION, analysis.Player),
            FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    }

    return true;
}

} // namespace GameCore::AI

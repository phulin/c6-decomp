#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/AI/AdjustBlockUnitEntryEffect.cpp.h"
#include <algorithm>

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20c3d80
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustBlockUnitEntryEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BlockUnitEntryData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex("UnitType", Definitions::GetUnitDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3483, 0x33, 0) BlockUnitEntryData;
        data->m_unit = UnitTypes(type);
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20c3e50
bool AdjustBlockUnitEntryEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const BlockUnitEntryData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (data->m_unit == static_cast<UnitTypes>(-1)) return true;

    uint unitHash = Utilities::MakeHash("UNIT_ROCK_BAND");
    const auto* const pUnitInfo = Definitions::GetUnitDefinitions().Find(unitHash);
    if (!pUnitInfo) return true;
    if (static_cast<uint>(data->m_unit) != pUnitInfo->GetCollectionIndex()) return true;

    if (!analysis.Player->IsMajor()) return true;

    int iScore = 0;
    int iDominant = 0;
    const int iStaycationers = analysis.Player->GetCulture().GetStaycationers();
    const PlayerTypes ePlayerId = analysis.Player->GetID();
    const TeamTypes ePlayerTeam = analysis.Player->GetTeam();
    for (const auto& majorCiv : Player::Manager::GetInstance().GetAliveMajors()) {
        const PlayerTypes eLoopPlayerId = majorCiv->GetID();
        const TeamTypes eLoopPlayerTeam = majorCiv->GetTeam();
        int iDominantLoop = 0;
        if (ePlayerTeam != eLoopPlayerTeam && analysis.Player->GetDiplomacy().HasMet(eLoopPlayerId)) {
            int iTourists = majorCiv->GetCulture().GetTouristsTo();
            int iRockBands = majorCiv->GetStats().GetNumUnitsOfType(
                data->m_unit, MilitaryFormationTypes(0), false, false);
            if (iTourists <= iStaycationers && iRockBands > 0 && iTourists + 1000 > iStaycationers) {
                FixedPoint xRatio =
                    (FixedPoint{1000} + FixedPoint{iTourists} - FixedPoint{iStaycationers}) /
                    FixedPoint{100};
                iScore += xRatio.Ceil() * iRockBands;
                for (const auto& majorCiv2 : Player::Manager::GetInstance().GetAliveMajors()) {
                    const PlayerTypes eLoopPlayerId2 = majorCiv2->GetID();
                    const TeamTypes eLoopPlayerTeam2 = majorCiv2->GetTeam();
                    if (eLoopPlayerTeam2 != eLoopPlayerTeam &&
                        majorCiv->GetDiplomacy().HasMet(eLoopPlayerId2)) {
                        if (majorCiv->GetCulture().IsDominantOver(eLoopPlayerId2)) ++iDominantLoop;
                    }
                }
            }
        }
        if (iDominantLoop > iDominant) iDominant = iDominantLoop;
    }

    if (iScore > 0) {
        FixedPoint xAliveMajors = FixedPoint{Player::Manager::GetInstance().GetAliveMajorsCount()} - FixedPoint{1};
        if (xAliveMajors > FixedPoint{0}) {
            iScore *=
                (FixedPoint{iDominant} * FixedPoint{100} / xAliveMajors).Floor();
            auto baseValue = ValueManager::NormalizePseudoYields(
                FixedPoint{1}, GameCore::PSEUDOYIELD_TOURISM, analysis.Player,
                static_cast<PlayerTypes>(-1));
            analysis.ExpectedBonusValue +=
                (baseValue * FixedPoint{iScore}).AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI

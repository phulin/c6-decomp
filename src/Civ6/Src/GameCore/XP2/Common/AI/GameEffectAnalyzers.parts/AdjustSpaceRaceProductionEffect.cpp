#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustSpaceRaceProductionEffect.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_SPACE_RACE;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cc220
GameEffectAnalysis::AnalysisData* AdjustSpaceRaceProductionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustSpaceRaceData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4448, 0x33, 0) AdjustSpaceRaceData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cc360
bool AdjustSpaceRaceProductionEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AdjustSpaceRaceData*>(baseData);

    if (analysis.City) {
        const auto& cityOwner = Player::Manager::GetInstance().GetPlayer(analysis.City->GetOwner());
        const FixedPoint spaceRaceProjectValue = ValueManager::NormalizePseudoYields(
            1, GameCore::PSEUDOYIELD_SPACE_RACE, &cityOwner, PlayerTypes::NO_PLAYER);
        const auto& buildQueue = analysis.City->GetBuildQueue();
        for (const auto& projectDef : Definitions::GetProjectDefinitions()) {
            const auto project = ProjectTypes(projectDef->GetCollectionIndex());
            if (projectDef->IsSpaceRace()) {
                if (cityOwner.GetStats().GetNumProjectsAdvanced(project) == 0) {
                    const int numTurnsToComplete = buildQueue.GetTurnsLeft(project, 0);
                    const int numTurnsToCompleteWithMod = buildQueue.GetTurnsLeft(project, data->m_amount);
                    if (numTurnsToCompleteWithMod < analysis.TimeHorizon) {
                        analysis.ExpectedBonusValue +=
                            (ValueManager::DiscountFixedAmount(spaceRaceProjectValue, analysis.DiscountRate,
                                                               numTurnsToCompleteWithMod) -
                             ValueManager::DiscountFixedAmount(spaceRaceProjectValue, analysis.DiscountRate,
                                                               numTurnsToComplete)).AsInt();
                    }
                } else {
                    analysis.ExpectedBonusValue += spaceRaceProjectValue.AsInt();
                }
            }
        }
    }
    return true;
}

} // namespace GameCore::AI

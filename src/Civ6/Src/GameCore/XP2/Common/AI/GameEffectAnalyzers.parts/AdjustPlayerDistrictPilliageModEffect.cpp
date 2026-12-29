#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerDistrictPilliageModEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20da2a0
GameEffectAnalysis::AnalysisData* AdjustPlayerDistrictPilliageModEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    PillageModData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8315, 0x33, 0) PillageModData;
        data->m_Amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20da390
bool AdjustPlayerDistrictPilliageModEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    const auto* data = static_cast<const PillageModData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    int plunderValue = 0;
    const auto& playerKnowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    for (const auto& knownCity : playerKnowledge.GetKnownCities()) {
        if (analysis.Player->GetDiplomacy().IsAtWarWith(knownCity.GetOwner())) {
            const GameCore::City::Instance* const enemyCity =
                GameCore::City::CManager::GetCity(knownCity.GetId());
            if (enemyCity) {
                for (const unsigned int& districtID : enemyCity->GetDistricts()) {
                    const GameCore::District::Instance* enemyDistrict =
                        enemyCity->GetDistricts().GetDistrictByID(districtID);
                    plunderValue += GameCore::Definitions::GetDistrictDefinitions()
                        .At(static_cast<unsigned int>(enemyDistrict->GetType()))->GetPlunderAmount();
                }
            }
        }
    }

    FixedPoint expectedValue{float(plunderValue) * 0.2f * data->m_Amount * 0.01f};
    expectedValue = ValueManager::NormalizeYields(expectedValue, GameCore::YIELD_GOLD, analysis.Player);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        expectedValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}

} // namespace GameCore::AI

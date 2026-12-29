#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityAmenetiesEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf900
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAmenetiesEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAmenetiesData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            970, 0x33, 0) CityAmenetiesData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bf9f0
bool AdjustCityAmenetiesEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.DistrictInstance) return false;
    const auto* player = analysis.Player;
    if (!player) player = &Player::Manager::GetInstance().GetPlayer(analysis.DistrictInstance->GetOwner());
    const auto* city = analysis.DistrictInstance->GetCity();
    const auto value = ValueManager::AmenityValue(*player, *city, 1, FixedPoint{analysis.DiscountRate},
                                                  analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityAmenetiesGovEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bfab0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAmenetiesGovEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAmenetiesData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            1004, 0x33, 0) CityAmenetiesData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bfba0
bool AdjustCityAmenetiesGovEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.DistrictInstance) return false;
    const auto* player = analysis.Player;
    if (!player) player = &Player::Manager::GetInstance().GetPlayer(analysis.DistrictInstance->GetOwner());
    const auto* city = analysis.DistrictInstance->GetCity();
    const auto value = ValueManager::AmenityValue(*player, *city, 1, FixedPoint{analysis.DiscountRate},
                                                  analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustCityAttacksEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bfc60
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityAttacksEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    CityAttacksData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            8371, 0x33, 0) CityAttacksData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20bfd50
bool AdjustCityAttacksEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return false;
    if (!analysis.City) return true;

    const auto* cityKnowledge = analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(
        analysis.City->GetComponentID());
    if (!cityKnowledge) return true;

    auto value = ValueManager::CityValue(*cityKnowledge, analysis.Player) * FixedPoint{0.01f};
    if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
        value *= FixedPoint{20};
    } else {
        int nearestEnemyCityDistance = -1;
        const auto& playerDiplomacy = analysis.Player->GetDiplomacy();
        const auto* map = GameCore::Context::Globals::GetMap();
        for (const auto& enemyCityKnowledge :
             analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (!playerDiplomacy.IsAtWarWith(enemyCityKnowledge.GetOwner())) continue;
            const int distance = map->GetPlotDistance(
                analysis.City->GetLocation(), enemyCityKnowledge.GetLocation());
            if (nearestEnemyCityDistance < 0 || distance < nearestEnemyCityDistance)
                nearestEnemyCityDistance = distance;
        }
        if (nearestEnemyCityDistance > 0 && nearestEnemyCityDistance < 20)
            value *= FixedPoint{20 - nearestEnemyCityDistance};
    }
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

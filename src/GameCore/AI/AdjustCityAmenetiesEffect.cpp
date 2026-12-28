#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityAmenetiesEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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

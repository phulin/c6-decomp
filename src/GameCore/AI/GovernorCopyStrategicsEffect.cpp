#include "FixedPointT.inl"
#include "GameCore/AI/GovernorCopyStrategicsEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "au/GameCore/AI/GovernorCopyStrategicsEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d24b0
GameCore::AI::GameEffectAnalysis::AnalysisData * GovernorCopyStrategicsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d24c0
bool GovernorCopyStrategicsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;

    const auto& cityPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(
        analysis.City->GetOwner());
    const auto& playerResources = cityPlayer.GetResources();
    for (auto* const& resource : GameCore::Definitions::GetResourceDefinitions()) {
        if (resource->GetResourceTypeHash() != 0xc163880au) continue;
        if (playerResources.GetResourceAmount(
                static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()),
                GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <= 0)
            continue;

        const auto value = ValueManager::GainResourceValue(
            *analysis.Player,
            static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), 1,
            FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    }
    return true;
}

} // namespace GameCore::AI

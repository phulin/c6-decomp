#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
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

        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player,
            static_cast<GameCore::ResourceTypes>(resource->GetCollectionIndex()), 1,
            FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI

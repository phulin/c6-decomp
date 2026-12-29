#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameCore/AI/PlotFeatureRequirement.cpp.h"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0550
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto featureIt = arguments.find("FeatureType");
    if (featureIt == arguments.end()) return nullptr;

    const auto& featureDefinitions = Definitions::GetFeatureDefinitions();
    const auto featureType = std::find_if(featureDefinitions.begin(), featureDefinitions.end(),
        // Linux XP2 RVA 0x20f2f70
        [featureIt](const Definition::Feature* const& feature) {
            return featureIt->second == feature->GetFeatureType();
        });
    if (featureType == featureDefinitions.end()) return nullptr;

    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1236, 0x33, 0) FeatureData;
    data->m_feature = FeatureTypes((*featureType)->GetCollectionIndex());
    return data;
}

// Linux XP2 RVA 0x20f06d0
GameRequirementAnalysis::DataPtr PlotFeatureRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1255, 0x33, 0) FeatureData;
    copy->m_feature = static_cast<const FeatureData*>(data)->m_feature;
    return copy;
}

// Linux XP2 RVA 0x20f0690
bool PlotFeatureRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Plot != nullptr && data != nullptr) {
        const FeatureTypes& neededFeature = static_cast<const FeatureData*>(data)->m_feature;
        return analysis.Plot->GetFeature().GetType() == neededFeature;
    }
    return false;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "au/GameCore/AI/PlayerGaveInfluenceRequirement.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0720
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    InfluenceTypeData* data = nullptr;
    const auto tokensIt = arguments.find("MinimumTokens");
    if (tokensIt != arguments.end()) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
            1267, 0x33, 0) InfluenceTypeData;
        GameEffects::LexicalConversion::Convert(tokensIt->second, data->m_requiredAmount);
    }
    return data;
}

// Linux XP2 RVA 0x20f07f0
bool PlayerGaveInfluenceRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Opponent != GameCore::PlayerTypes::NO_PLAYER && analysis.Player != nullptr && data != nullptr) {
        const int& influenceNeeded = static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
        const GameCore::Player::Instance& opponent =
            GameCore::Player::Manager::GetInstance().GetPlayer(analysis.Opponent);
        return influenceNeeded <=
            opponent.GetInfluence().GetTokensReceived(analysis.Player->GetID()) + analysis.Count;
    }
    return false;
}

// Linux XP2 RVA 0x20f0860
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::clone(DataPtr data) const {
    auto* copy = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameRequirementAnalyzers.cpp",
        1286, 0x33, 0) InfluenceTypeData;
    copy->m_requiredAmount = static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
    return copy;
}

} // namespace GameCore::AI

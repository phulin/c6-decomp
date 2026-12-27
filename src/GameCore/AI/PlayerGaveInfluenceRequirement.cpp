#include "Platform/Memory.hpp"
#include "GameCore/AI/PlayerGaveInfluenceRequirement.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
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

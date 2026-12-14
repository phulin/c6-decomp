#include "GameCore/AI/PlayerGaveInfluenceRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f0720
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto found = arguments.find("MinimumTokens");
    if (found == arguments.end()) return nullptr;
    auto data = std::make_unique<InfluenceTypeData>();
    GameEffects::LexicalConversion::Convert(found->second, data->m_requiredAmount);
    return data.release();
}

// Linux XP2 RVA 0x20f07f0
bool PlayerGaveInfluenceRequirement::MeetsRequirement(GameModifierAnalysis& analysis, DataPtr data, AiMapChanges&) const {
    if (analysis.Opponent == PlayerTypes{-1} || !data || !analysis.Player) return false;
    const auto* envoys = analysis.Player->game->GetSignals().envoys;
    const int recipient = int(analysis.Opponent);
    if (!envoys || !envoys->players.contains(recipient)) return false;
    const int received = envoys->GetTokensReceived(recipient, analysis.Player->GetID());
    return int(unsigned(received) + analysis.Count) >= static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
}

// Linux XP2 RVA 0x20f0860
GameRequirementAnalysis::DataPtr PlayerGaveInfluenceRequirement::clone(DataPtr data) const {
    if (!data) return nullptr;
    auto* copy = new InfluenceTypeData;
    copy->m_requiredAmount = static_cast<const InfluenceTypeData*>(data)->m_requiredAmount;
    return copy;
}

// Linux XP2 RVA 0x20f34f0
PlayerGaveInfluenceRequirement::InfluenceTypeData::InfluenceTypeData() = default;

// Linux XP2 RVA 0x20f3bc0
PlayerGaveInfluenceRequirement::InfluenceTypeData::~InfluenceTypeData() = default;

} // namespace GameCore::AI

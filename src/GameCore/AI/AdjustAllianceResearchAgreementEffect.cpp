#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustAllianceResearchAgreementEffect.hpp"

#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dbfe0
GameEffectAnalysis::AnalysisData* AdjustAllianceResearchAgreementEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &AllianceResearchData::m_Amount);
}

// Linux XP2 RVA 0x20dc0d0
bool AdjustAllianceResearchAgreementEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceResearchData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto* game = analysis.Player->game;
    const auto* relations = game ? DiplomaticRelationsFor(*analysis.Player) : nullptr;
    if (!relations) return false;
    const int tech = relations->FindBestTechtoStealFromPlayer(analysis.Player->GetID(), int(analysis.Opponent));
    if (tech == -1) return true;
    const int start = int(unsigned(analysis.StartTurn) + unsigned(data->m_Amount));
    const auto value = ValueManager::Value(TechTypes{tech}, FixedPoint{analysis.DiscountRate}, start,
                                           analysis.TimeHorizon, *analysis.Player, nullptr);
    Simulation::YieldAnalysis::Accumulate(analysis, (value * FixedPoint{0.5f}).AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0b60
AdjustAllianceResearchAgreementEffect::AllianceResearchData::AllianceResearchData() = default;

// Linux XP2 RVA 0x20e2b30
AdjustAllianceResearchAgreementEffect::AllianceResearchData::~AllianceResearchData() = default;

} // namespace GameCore::AI

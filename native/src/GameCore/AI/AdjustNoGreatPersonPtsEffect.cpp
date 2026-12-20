#include "GameCore/AI/AdjustNoGreatPersonPtsEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Diplomacy.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9cf0
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustNoGreatPersonPtsEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

} // namespace GameCore::AI

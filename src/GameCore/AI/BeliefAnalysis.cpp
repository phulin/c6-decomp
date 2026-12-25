#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/DatabaseUtility.hpp"
#include "GameEffects/Instance.hpp"

// Linux XP2 RVA 0x2179f10
bool GameCore::AI::BeliefAnalysis::IsTaken() const {
    return m_isTaken;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2171790
void BeliefAnalysis::Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player) {
    m_belief = belief;
    m_player = player;

    const GameCore::Definition::Belief * const & beliefDef =
        Definitions::GetBeliefDefinitions().At(static_cast<uint>(m_belief));
    if (!beliefDef) return;

    m_beliefClass = static_cast<GameCore::BeliefClassTypes>(
        beliefDef->GetBeliefClassTypeReference()->GetCollectionIndex());

    if (m_modAnalyzers.size() != 0) return;

    GameEffects::DatabaseUtility & databaseUtility =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const char * modQuery = GameEffects::DatabaseUtility::GetBeliefModifiersSql();
    auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, beliefDef->GetBeliefType());
    m_modAnalyzers.reserve(static_cast<uint>(modifiers.size()));
    for (auto & mod : modifiers) {
        m_modAnalyzers.push_back();
        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
            .InitializeModifierAnalysis(mod, m_modAnalyzers.back());
    }
}

// Linux XP2 RVA 0x2172130
BeliefAnalysis::BeliefAnalysis()
    : m_player(nullptr), m_belief{-1}, m_beliefClass{-1}, m_isTaken(false), m_expectedBonusValue{-1} {}

// Linux XP2 RVA 0x2172170
BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs)
    : m_player(nullptr), m_belief{-1}, m_beliefClass{-1}, m_isTaken(false), m_expectedBonusValue{-1} {
    std::swap(m_player, rhs.m_player);
    std::swap(m_belief, rhs.m_belief);
    std::swap(m_beliefClass, rhs.m_beliefClass);
    std::swap(m_isTaken, rhs.m_isTaken);
    std::swap(m_expectedBonusValue, rhs.m_expectedBonusValue);
    std::swap(m_modAnalyzers, rhs.m_modAnalyzers);
}

// Linux XP2 RVA 0x2179f00
GameCore::BeliefTypes BeliefAnalysis::GetBelief() const { return m_belief; }

// Linux XP2 RVA 0x2179f20
GameCore::FixedPoint BeliefAnalysis::GetBonus() const {
    return m_expectedBonusValue;
}

// Linux XP2 RVA 0x217a5b0
GameCore::BeliefClassTypes BeliefAnalysis::GetBeliefClass() const {
    return m_beliefClass;
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x217a9e0
GameCore::AI::BeliefAnalysis & BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) = default;

// Linux XP2 RVA 0x2171f70
AutoVariableString BeliefAnalysis::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Belief %d, Player %d, Taken: %d, Value %3.1f",
        m_belief, m_player, m_isTaken, m_expectedBonusValue.AsFloat());
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2171f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BeliefAnalysis & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/BeliefAnalysis.hpp"
#include "GameCore/AI/BeliefAnalysisJob.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/GameEffectAnalyzer.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ModifierAnalyzer.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Definition/BeliefCollection.hpp"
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
    : m_player(nullptr), m_belief(static_cast<decltype(m_belief)>(-1)), m_beliefClass(static_cast<decltype(m_beliefClass)>(-1)), m_isTaken(false), m_expectedBonusValue(static_cast<decltype(m_expectedBonusValue)>(-1)) {}

// Linux XP2 RVA 0x2172170
BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs)
    : m_player(nullptr), m_belief(static_cast<decltype(m_belief)>(-1)), m_beliefClass(static_cast<decltype(m_beliefClass)>(-1)), m_isTaken(false), m_expectedBonusValue(static_cast<decltype(m_expectedBonusValue)>(-1)) {
    std::swap(m_player, rhs.m_player);
    std::swap(m_belief, rhs.m_belief);
    std::swap(m_beliefClass, rhs.m_beliefClass);
    std::swap(m_isTaken, rhs.m_isTaken);
    std::swap(m_expectedBonusValue, rhs.m_expectedBonusValue);
    std::swap(m_modAnalyzers, rhs.m_modAnalyzers);
}

// Linux XP2 RVA 0x2172270
void BeliefAnalysis::Execute(const uint32 threadId) {
    if (!m_player || m_belief == BeliefTypes::NO_BELIEF) return;

    const auto& religion = Game::Religion::Get();
    m_isTaken = false;
    if (religion.IsInSomePantheon(m_belief) || religion.IsInSomeReligion(m_belief)) {
        m_isTaken = true;
        m_expectedBonusValue = -1;
        return;
    }

    const auto* myReligion = religion.GetReligionCreatedByPlayer(m_player->GetID());
    if (myReligion) {
        for (const auto& belief : myReligion->m_Beliefs) {
            const auto* beliefDef = Definitions::GetBeliefDefinitions().At(uint(belief));
            if (beliefDef && BeliefClassTypes(beliefDef->GetBeliefClassTypeReference()->GetCollectionIndex()) == m_beliefClass) {
                m_isTaken = true;
                m_expectedBonusValue = -1;
                return;
            }
        }
    }

    m_expectedBonusValue = 0;
    const FixedPoint discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    m_expectedBonusValue = ValueManager::Value(m_belief, discount, 0,
        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::LONG), *m_player, &m_modAnalyzers);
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

// Linux XP2 RVA 0x21813e0
void GameCore::AI::BeliefAnalysisJob::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2172420
void BeliefAnalysisJob::Execute(const uint32 threadId) {
    if (m_evaluations) {
        for (auto& evaluation : *m_evaluations) evaluation.Execute(threadId);
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x2172410
void BeliefAnalysisJob::Initialize(::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > & evaluations) { m_evaluations = &evaluations; }

// Linux XP2 RVA 0x21723e0
BeliefAnalysisJob::BeliefAnalysisJob() : m_evaluations(nullptr), m_isUpdated(false) {}

} // namespace GameCore::AI
